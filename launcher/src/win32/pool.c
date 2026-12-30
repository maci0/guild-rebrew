#include "pool.h"

#include "../gfx.h"
#include "../scene.h"

static struct {
	HANDLE go;   /* a permit for each worker that should wake up */
	HANDLE done; /* the last job of a pass has ended */
	int workers;
	void (*meanwhile)(void);
	/* The present pass. */
	Job job;
	void* data;
	int count;
	LONG available; /* jobs that nobody has claimed */
	LONG remaining; /* jobs that have not ended, and one for the window thread */
	LONG awake;     /* workers that run or have a permit */
} pool;

/* Only a successful claim lets a worker read the current pass. A late
 * wakeup can take work from the next pass or go straight back to sleep. */
static int work(void)
{
	int finished = 0;

	for (;;) {
		LONG left = InterlockedDecrement(&pool.available);

		if (left < 0) {
			return finished;
		}
		pool.job(pool.data, pool.count - 1 - (int) left);
		finished++;
	}
}

static DWORD WINAPI worker(void* unused)
{
	(void) unused;
	for (;;) {
		int finished;

		WaitForSingleObject(pool.go, INFINITE);
		finished = work();
		InterlockedDecrement(&pool.awake);
		if (finished && InterlockedExchangeAdd(&pool.remaining, -finished) == finished) {
			SetEvent(pool.done);
		}
	}
}

static void dispatch(Job job, void* data, int count, int first)
{
	int jobs = first ? count : count - 1;
	int n = jobs < pool.workers ? jobs : pool.workers;
	int finished;

	if (n < 1) {
		if (count == 1) {
			job(data, 0);
		}
		return;
	}
	pool.job = job;
	pool.data = data;
	pool.count = count;
	/* The window thread holds one extra count until it is ready to wait.
	 * Publish the jobs only after the pass and its counter are set up. */
	pool.remaining = count + 1;
	InterlockedExchange(&pool.available, count);
	/* The window thread alone adds permits. Count outstanding wakeups
	 * as well as workers already running to bound the semaphore. */
	n -= InterlockedExchangeAdd(&pool.awake, 0);
	if (n > 0) {
		InterlockedExchangeAdd(&pool.awake, n);
		ReleaseSemaphore(pool.go, n, 0);
	}
	if (first) {
		pool.meanwhile();
	}
	finished = work() + 1;
	if (InterlockedExchangeAdd(&pool.remaining, -finished) != finished) {
		WaitForSingleObject(pool.done, INFINITE);
	}
}

static void share(Job job, void* data, int count)
{
	dispatch(job, data, count, 0);
}

static void share_first(Job job, void* data, int count)
{
	dispatch(job, data, count, 1);
}

void pool_open(int limit, void (*meanwhile)(void))
{
	SYSTEM_INFO info;
	DWORD id;
	int i;

	pool.meanwhile = meanwhile;
	GetSystemInfo(&info);
	pool.go = CreateSemaphoreA(0, 0, WORKERS_MAX, 0);
	pool.done = CreateEventA(0, FALSE, FALSE, 0);
	if (!pool.go || !pool.done) {
		return;
	}
	for (i = 1; i < (int) info.dwNumberOfProcessors && i <= limit; i++) {
		HANDLE thread = CreateThread(0, 0, worker, 0, 0, &id);

		if (!thread) {
			break;
		}
		CloseHandle(thread);
		pool.workers++;
	}
	if (pool.workers) {
		gfx_pool = share;
		scene_first_pass = share_first;
	}
}

int pool_workers(void)
{
	return pool.workers;
}
