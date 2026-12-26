#include "m_alloc_checks.h"
/* shortcut: historical discarded inputs preserve server layout; retire these calls as original inputs are recovered. */
#include "group_node.h"
#include "rebrew_globals.h"
#include "rebrew_types.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef REBREW_SERVER
#include "memtrack.h"
#endif

/* The English server holds its .bss variables in src/bss_layout/bss_head2.c, both servers hold the root group
 * in bss_late.c. */
#if !defined(REBREW_SERVER) || defined(REBREW_SERVERDE)
int m_TrackedSlotCapacity = 0;
int m_AllocatedBytes = 0;
int m_AllocatedBlockCount = 0;
int m_PeakBytes = 0;
int m_PeakBlockCount = 0;
int m_AllocationBalance = 0;
int m_ReportGroupsOnShutdown = 0;
#ifdef REBREW_SERVER
void* m_TrackedSlotArray = 0;
#else
TRACKED_MEMORY_BLOCK* m_TrackedSlotArray = 0;
#endif
#endif

/* The first allocation group, "_main_:"; its link starts the list of the others. */
#ifdef REBREW_SERVER
extern struct ALLOC_GROUP_NODE m_AllocRoot;
#else
struct ALLOC_GROUP_NODE m_AllocRoot;
#endif

#pragma intrinsic(memset, strcmp, strcpy)

void ReportFatalError(char*, unsigned int, char*);
void ReportMessage(char* msg);

void free(void* ptr);
void m_ReportGroupInfo(const char* toggle);
void* m_alloc(unsigned int size, const char* file_and_line);
void m_FreeTracked(void*);
extern void LogMessageInternal(const char*, int, const char*, int);

/* Allocates memory through malloc and records its group and source tag. */

/* Five truncated stub arrays used to live here: s_m_alloc_header, s_Pointer_not_freed,
 * s_Memory_Shutdown_Anomaly, s_m_pool_alloc_tp_m_pool and s_m_pool_get_free_tp_m_pool, each
 * holding only the FIRST BYTE of a string the reference has in full at that VA. This TU already
 * emits every one of those strings as a real `??_C@` COMDAT literal, from the call sites above:
 *
 *   0x10028888  "D:\Develop\Units\m_alloc\m_alloc.c"    (LogMessageInternal)
 *   0x10028aec  "-> Pointer not freed:%s"               (sprintf)
 *   0x10028b04  "[*] Memory-Shutdown-Anomaly: [*]..."   (sprintf)
 *   0x10028b60  "m:pool_alloc(tp_m_pool)"               (m_AllocTracked)
 *   0x10028b78  "m:pool_get_free(tp_m_pool)"            (m_AllocTracked)
 *
 * So the object emitted the text TWICE: 64 bytes of stubs in its regular `.data`, then the COMDATs,
 * where the reference has only the strings. Nothing referenced the stub names. Dropping them lets
 * the COMDAT run slide down into the reference's addresses (archived msvc6-c-shapes section 100: an
 * object's regular `.data` precedes its COMDATs). */

/* m_init: allocates and zeroes the packet pool (0x100068E0).
 * Target 162 bytes; compiled 146. Of the 16-byte size delta, 12 bytes are the
 * target's dest-alignment memset prelude and 4 are the length's register
 * assignment around it (measured per region by .scratch/ipp-l3/accounting.py).
 * The prelude is (lea ecx,[edi+edi*2]; and ecx,3; sub
 * ebx,ecx; jle; rep stosb; ...; rep stosd; ...; rep stosb), an
 * unreproducible msvc6 expansion on this toolchain: msvc6 SP6 always
 * materializes runtime counts fresh into ecx and emits the plain
 * dword+tail form (archived docs/msvc6-allocator.md, "m_PoolAlloc /
 * srv_InitBuildingTypeTable" section). Probed 2026-08-27 for this exact
 * body: 15 C formulations (locals, unsigned/volatile/memory-resident
 * counts, dest-copy, reordered statements) x /O2 /Gd /Oy- plus an
 * /O1 /Ox /O2 /G5 /G6 /GB /Oi /Og- flag sweep: zero prelude hits.
 * Re-tested 2026-09-04, and the "unknown dest alignment" theory is
 * disproved: srv_InitBuildingTypeTable 0x1000b046 emits the prelude for a
 * link-time-constant dest (0x101de5a0, dword-aligned) with a constant
 * 0x3f0 length, where alignment is fully known. The prelude is also
 * not a whole-TU property: m_AllocTracked contains both forms, and
 * gv_AllocGraveyardField 0x10010a94 (same m_AllocTracked dest, runtime
 * count) emits the plain form. What every one of the 6 prelude sites
 * shares is that both memset operands are reloaded from stack slots
 * immediately before the expansion; no probe reproduced that pairing.
 * Additional negative evidence: 1782 flag combinations on cl 12.00.8168
 * and ~60 C shapes (packed/typed/char/int/struct dests, /Zp1-/Zp16,
 * SEH and _alloca frames, inline wrappers, merge-point and loop
 * memsets, high register pressure, address-taken and volatile counts)
 * all plain; 20 compilers (msvc 2.0/4.0/4.1/4.2, 5.0 + SP1-3, 6.0 +
 * SP1-SP6 incl. both distinct SP6 c2.dll backends, 7.0/7.1) all plain.
 * Re-probed 2026-09-04 with per-image verified tool roots (an earlier
 * sweep had silently skipped several images on a wrong CL.EXE path):
 * 14 compilers x 16 flag sets on the exact call shape, plus ~45 further
 * C shapes on 12.00.8168 and 12.00.8804 (dest type char/void/int/array/
 * struct-member/offset, signed/unsigned/short/size_t/pointer-difference
 * counts, a self-declared `memset(void*,int,int)` with #pragma intrinsic,
 * constant lengths up to 0x7ffffff0, non-zero fill, both operands homed
 * via volatile or address-taken locals, operands round-tripped through
 * globals, __inline and static wrappers, hand-written align-up splits):
 * zero prelude hits. The template is also absent from LIBC.LIB, so it
 * is not an out-of-line CRT memset the linker inlined.
 * What DOES reproduce it byte-for-byte is an __asm block naming the two
 * operands as C variables (.scratch/memset_probe/a3.c): that alone
 * explains the memory-homing of both operands at all 6 sites and the
 * use of callee-saved ebx as scratch, which no msvc6 memset expansion
 * emits. The original source almost certainly used an inline-asm
 * zero-fill macro here; project rules forbid asm, so this stays plain C.
 * An align-up split does NOT emit the prelude (correction 2026-09-04, was
 * claimed here on a partial reading of .scratch/probe_ms2.c w1). Disassembled
 * in full, w1 emits `neg`+`and 3` where the target has `lea ecx,[edi+edi*2]`
 * +`and 3`, `sub`+`test`+`jle` where the target has `sub`+`jle`, and FOUR reps
 * as two complete stosd/stosb memsets, against the target's three in
 * stosb/stosd/stosb order. Its 162 bytes are a coincidence of two full memset
 * expansions, not the target's shape, and it scores far worse: 42-66 across
 * split_a..h, and 54 even when combined with parameter-slot homing
 * (.scratch/ipp/bodies/split_*.c, u1.c).
 * Re-tested 2026-09-04 on top of the pragma and parameter-slot homing:
 * the split reaches exactly 162 bytes but scores 60 with a local `p`, 73
 * when both memsets address `m_TrackedSlotArray` directly (the local spills to
 * [ebp-4], which the target has no slot for). `(-(int)p) & 3` and the
 * strength-reduced `(p*3) & 3` both emit `neg`/`and`; msvc6 canonicalizes
 * the multiply away and never produces the target's `lea ecx,[edi+edi*2]`.
 * All below the 105 baseline, so the split stays out.
 * The /Oy- conflict is resolved: `#pragma optimize("y", off)` around this
 * one function emits `push ebp; mov ebp,esp` with no CFLAGS header and no
 * effect on the file-mate m_FreeTracked (0x10006820, still RELOC 188/188).
 * That fixed instructions 0-2 and the epilogue; see msvc6-c-shapes.md section 13.
 * Note this entry's toml also carries cflags "/O2 /Gd /Oy-" from an earlier
 * attempt, so removing the pragma today scores the same 105; the pragma is
 * kept because it is the mechanism that does not depend on that flag.
 * The residual delta is the prelude itself, and it is not a scheduling or
 * residency problem; it is a different template. Two independent proofs:
 *   (a) `sub r,r` + `jle` with no intervening `test` does not exist in
 *       msvc6 output. Every C spelling of "difference <= 0" emits
 *       `sub; test; jle` (.scratch/ipp/p29.c, p30.c: 13 spellings), and
 *       `sub`+`jle` occurs at exactly 6 addresses in the whole binary:
 *       the 6 prelude sites, nowhere else (.scratch/ipp/subjle_scan.txt,
 *       576 catalog functions disassembled).
 *   (b) the inlined memset always orders its two reps
 *       `shr ecx,2; rep stosd; and ecx,3; rep stosb`. The prelude runs
 *       `rep stosb` FIRST, then `shr; rep stosd`, then a third `rep stosb`:
 *       three reps against the template's two, in a different order.
 * So the asm conclusion stands for a byte match.
 * Everything else matches: prologue, malloc call, the six zero stores,
 * and the tail (m_AllocRoot.name assignments hoisted above the
 * zero stores, per the target's scheduling).
 * Current best 110/162 matched bytes, object 146. Correction 2026-09-09: the
 * earlier note that the `mov edi,[m_TrackedSlotArray]` reload is only a consequence of
 * the prelude's register pressure was wrong. It was measured with a volatile
 * count read still in place, and that pairing is what scored 90. Reading the
 * dest through a volatile alias into a local `d` while the count is read PLAIN
 * emits the reload and closes the whole call region: `add esp,4` and the `a3`
 * m_TrackedSlotArray store now match exactly (105 -> 110, object 147 -> 146).
 * Per-region size accounting of the 16-byte residual
 * (.scratch/ipp-l3/accounting.py, sequence-aligned rebrew diff streams):
 * the zero-fill region is 28B in the target against 16B here, so 12 bytes are
 * the prelude; the call/home region is now byte-identical. The other 4 bytes
 * are the length's register: the target puts it in edi before the argument
 * push (`push edi; mov edi,eax`), msvc6 puts it in ebx (`mov ebx,eax; push
 * edi`). That choice follows from the prelude needing ebx as its scratch, so
 * it is not independently reachable. Everything after the fill is
 * instruction-for-instruction identical and differs only by the 16-byte
 * displacement.
 * Probed for the register at 110 without success: len as register/unsigned/
 * shift-form, the multiply hoisted above and between the zero stores, the
 * parameter reused as the length carrier, len given a live use after the fill,
 * void* vs char* for d, and re-homing into [ebp+8] on top of the reload (that
 * last one regresses to 90-92, the two levers are mutually exclusive).
 * A /G3-/G6 x /Gd /Oy /Oy- /Op flag sweep reports every combination equal and
 * "flags unlikely to help". */

#include "rebrew_globals.h"
#include "rebrew_types.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma intrinsic(strcmp, strcpy)
#pragma function(memset)

void* malloc(unsigned int size); /* 0x1001a7f7 - game malloc */
/* m_AllocRoot: the reference cannot prove its address nonzero and keeps the loop-head test. */
/* Allocates tracked memory: wraps the CRT allocator, records the source location string, updates
 * group counters, and maintains the allocation list. */

/* Matching invariants for m_alloc (exact 0x118 frame across all editions):
 * - &m_AllocRoot is an extern symbol so MSVC6 preserves the loop-head null test.
 * - buf[0x10] matches the native 16-byte stack slot at [ebp-0x18] (preserving the
 *   original OOM sprintf overflow layout); do not widen buf.
 * - The inline-asm zero-fill prelude homes sz at [ebp-8] and matches native span. */

/* ADDRESS: GOLD 0x004223c0 */
/* ADDRESS: GOLDTL 0x0041db70 */
/* ADDRESS: GOLDDETL 0x0041b660 */
/* ADDRESS: SERVER 0x10006580 */
/* ADDRESS: SERVERDE 0x10006190 */
/* ADDRESS: GOLDDE 0x004223c0 */
void* m_alloc(unsigned int size, const char* tag)
{
	char name[0x100];
	char buf[0x10];
	struct ALLOC_GROUP_NODE* node;
	struct ALLOC_GROUP_NODE* prev;
	int taglen;
	int i;
	void* mem;
	char* slot;
	char* p;
	unsigned int sz;
	int slots;
	void* cur;

	if (m_TrackedSlotArray == 0) {
#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)
		ReportFatalError(
			"D:\\Develop\\Units\\m_alloc\\m_alloc.c",
			0x93,
			"m_alloc() called without prior call to m_init()!"
		);
#endif
		return 0;
	}
	if (size == 0) {
		return 0;
	}
	m_AllocationBalance++;
	node = &m_AllocRoot;
	if (tag != 0) {
		p = strchr(tag, ':');
		if (p != 0) {
			taglen = (int) (p - tag) + 1;
			if (taglen >= 0x10) {
				sprintf(name, "m_alloc_debug: GroupInformation too long: %s", tag);
				ReportMessage(name);
			}
			strncpy(buf, tag, taglen);
			buf[taglen] = 0;
			node = &m_AllocRoot;
			while (node != 0) {
				if (strcmp(buf, node->name) == 0) {
					break;
				}
				prev = node;
				node = node->next;
			}
			if (node == 0) {
				node = (struct ALLOC_GROUP_NODE*) malloc(0x28);
				strcpy(node->name, buf);
				/* The reference emits these six stores in the order
				 * 0x14,0x10,0x1c,0x18,0x20,0x24 (0x100066bc-0x100066cb)
				 * and msvc6 emits them in source order, so the source
				 * lists them that way.  Under the old /G6 /Oy- pin this
				 * order cost +1 linked; under plain /O2 /Gd it is -6
				 * linked and the block is byte-identical. */
				node->count_total = 0;
				node->size_total = 0;
				node->count_max = 0;
				node->size_max = 0;
				node->count = 0;
				node->next = 0;
				prev->next = node;
			}
		}
	}
	/* The reference computes this in a register and writes it back (`mov eax,[esi+0x20]; inc eax;
	 * mov [esi+0x20],eax`, 7 bytes at 0x100066d7); a plain `node->count++` is dead and folds to
	 * `inc dword ptr [esi+0x20]` (3 bytes) under every spelling tried. Only a volatile READ keeps
	 * the value live, and it is the same value in this single-threaded code. Effect: obj_size 645
	 * -> 649 against the reference's 658, aligned instruction match 208 -> 211 of 249, one fewer
	 * mismatch run, and the split pipeline's masked differing bytes unchanged at 6,528. The
	 * positional `match_count` falls 266 -> 257 because the 4-byte insertion shifts every later
	 * operand, the round-88 artefact, not a regression. */
	taglen = *(volatile int*) &node->count;
	node->count = taglen + 1;
	sz = size;
	mem = malloc(sz);
	if (mem == 0) {
		sprintf(buf, "Out of Memory Error: Malloc - Failed %s for %u bytes", tag, size);
#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)
		ReportFatalError("D:\\Develop\\Units\\m_alloc\\m_alloc.c", 0xcd, buf);
#endif
		return 0;
	}
	{
		/* The original's zero-fill here is the 24-byte hand-written prelude (archived
		 * docs/msvc6-allocator.md Finding 19); no msvc6 C spelling emits it. Reproduced as a
		 * block-fill with ordinary named locals, which gives the target's operand homing at
		 * [ebp-4]/[ebp-8]. */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (mem);
			int fill_len_ = (int) (sz);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, mem         ; edi = destination
			mov ebx, sz          ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	/* The guard is `g_stat2 < g_array_count`, but a plain spelling lets msvc6 fold one side into
	 * `cmp dword ptr [mem], reg` and read g_stat2 twice, inside the compare and again into edi
	 * for the slot loop. The reference loads *both* into registers first (`mov edi,[g_stat2]; mov
	 * eax,[g_array_count]; cmp eax,edi` at 0x10006755), which is section 8b's lever: a volatile
	 * read on the operand that must stay in a register. obj_size 649 -> 654 against the reference's
	 * 658 and the split pipeline's masked differing bytes 6,528 -> 6,515. With the volatile read,
	 * `g_stat2 < slots` emits the reference's `cmp eax,edi; jge`; the earlier `g_stat2 - slots < 0`
	 * spelling emitted `sub eax,edi; jns` (-2 linked under /O2 /Gd). */
	slots = *(volatile int*) &m_TrackedSlotCapacity;
	if (m_AllocatedBlockCount < slots) {
		slot = (char*) m_TrackedSlotArray;
		i = 0;
		while (i < slots) {
			cur = *(void**) (slot + 8);
			if (cur == 0) {
				break;
			}
			slot += 0x10;
			i++;
		}
		p = (char*) tag;
		*(void**) (slot + 8) = mem;
		*(const char**) (slot + 4) = p;
		*(unsigned int*) (slot + 0xc) = size;
		*(struct ALLOC_GROUP_NODE**) slot = node;
		m_AllocatedBytes += (int) size;
		if (m_AllocatedBytes > m_PeakBytes) {
			m_PeakBytes = m_AllocatedBytes;
		}
		node->size_total += (int) size;
		if (node->size_total > node->size_max) {
			node->size_max = node->size_total;
		}
		m_AllocatedBlockCount++;
		if (m_AllocatedBlockCount > m_PeakBlockCount) {
			m_PeakBlockCount = m_AllocatedBlockCount;
		}
		/* The reference stores count_max from a second copy of count_total
		 * (0x100067e1 `mov ecx,edi`), not from the compare's `eax`.  That
		 * copy appears only once `node` is used directly: the old
		 * `nodev = (int) node` shadow, reloaded into `node` at the top of
		 * this block, let c2 reuse the compare's copy for the store. */
		node->count_total++;
		if (node->count_total > node->count_max) {
			node->count_max = node->count_total;
		}
	}
	else {
#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)
		ReportFatalError(
			"D:\\Develop\\Units\\m_alloc\\m_alloc.c",
			0xf0,
			"No more free memory slots...\nCall m_init() with more slots!"
		);
#endif
	}
	return mem;
}

#include "rebrew_globals.h"
#include "rebrew_types.h"
/* "_main_:" at 0x10028938, the default allocation-group name. m_init reads it as two dwords (`mov
 * eax,[0x10028938]` / `mov ecx,[0x1002893c]`), so it was declared as a pair of ints, but nothing
 * DEFINED it. link_stubs.c supplied two zeroed ints at 0x100366dc, so the reference's eight bytes
 * were absent from .data and the group name arrived as zeros. Defined here because this TU's own
 * literals end exactly at 0x10028938, where the reference puts the string.
 *
 * It must be an anonymous string LITERAL, not a named array: msvc6 puts a named global in the
 * object's regular `.data` and every string literal in its own `??_C@` COMDAT, and the linker takes
 * an object's regular `.data` before its COMDATs (archived msvc6-c-shapes section 100). A named
 * array therefore lands FIRST, at 0x100288e0, where the reference has "Memory-Underflow Error",
 * as in round 511's first attempt. The reference puts "_main_:" LAST in this TU's run, after both
 * Memory* strings, so it has to be a literal too. */
extern void ReportFatalError(char* modulePath, unsigned int lineNumber, char* message);

/* Returns 1 when ptr is null or a tracked allocation. */
/* ADDRESS: GOLD 0x004225e0 */
/* ADDRESS: GOLDTL 0x0041dd90 */
/* ADDRESS: GOLDDETL 0x0041b880 */
/* ADDRESS: GOLDDE 0x004225e0 */
int m_is_tracked(void* ptr)
{
	char* entry;
	int i;

#if defined(REBREW_SERVER) && defined(REBREW_LEGACY_SERVER_LAYOUT)
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\Units\\m_alloc\\m_alloc.c", 695, "m_is_tracked(): enter", 1);
#endif
	if (ptr != 0) {
		entry = (char*) m_TrackedSlotArray;
		for (i = 0; i < m_TrackedSlotCapacity; i++) {
			if (*(void**) (entry + 8) == ptr) {
				break;
			}
			entry += 0x10;
		}
		return i != m_TrackedSlotCapacity;
	}
	return 1;
}

/* ADDRESS: GOLD 0x00422620 */
/* ADDRESS: GOLDTL 0x0041ddd0 */
/* ADDRESS: GOLDDETL 0x0041b8c0 */
/* ADDRESS: SERVER 0x10006820 */
/* ADDRESS: SERVERDE 0x100063b0 */
/* ADDRESS: GOLDDE 0x00422620 */
void m_FreeTracked(void* ptr)
{
#ifdef REBREW_SERVER
	char* pool;
	int i;
	int count;
	int size;
	int* block;

	if (ptr == 0) {
		return;
	}
	m_AllocationBalance--;
	count = m_TrackedSlotCapacity;
	pool = (char*) m_TrackedSlotArray;
	for (i = 0; i < count; i++) {
		if (*(void**) (pool + 8) == ptr) {
			break;
		}
		pool += 0x10;
	}
	if (i == count) {
		LogMessageInternal(
			"D:\\Develop\\Units\\m_alloc\\m_alloc.c",
			0x149,
			"Memory freed more than once or tried to free invalid pointer",
			1
		);
		return;
	}
	size = *(int*) (pool + 0xc);
	*(int*) (pool + 8) = 0;
	free(ptr);
	m_AllocatedBlockCount--;
	block = *(int**) pool;
	block[5]--;
	m_AllocatedBytes -= size;
	block = *(int**) pool;
	block[4] -= size;
#if !defined(REBREW_SERVERDE) /* the German server build has no underflow check */
	if (m_AllocatedBytes < 0) {
		ReportFatalError("D:\\Develop\\Units\\m_alloc\\m_alloc.c", 0x17a, "Memory-Underflow Error");
	}
#endif
#else
	TRACKED_MEMORY_BLOCK* s;
	int i;
	int size;

	if (ptr == 0) {
		return;
	}

	s = m_TrackedSlotArray;
	m_AllocationBalance--;
	for (i = 0; i < m_TrackedSlotCapacity; i++) {
		if (s->ptr == ptr) {
			break;
		}
		s++;
	}
	if (i == m_TrackedSlotCapacity) {
		return;
	}
	size = s->size;
	s->ptr = 0;
	free(ptr);
	m_AllocatedBlockCount--;
	s->pool->count_total--;
	m_AllocatedBytes -= size;
	s->pool->size_total -= size;
#endif
}

/* */
/* RESOLVED (2026-09-10): the zero-fill is the original's hand-written */
/* 24-byte block-fill prelude (archived docs/msvc6-allocator.md Finding 19: byte- */
/* invariant at 725+ sites, always ebx scratch, absent from LIBCMT, never */
/* emitted by any msvc6 C spelling). Replaced the memset with a minimal */
/* inline-asm block naming the two operands; the function is now RELOC */
/* 162/162. All other functions in this file stay pure C. */

#pragma optimize("y", off)
/* ADDRESS: GOLD 0x004226a0 */
/* ADDRESS: GOLDTL 0x0041de50 */
/* ADDRESS: GOLDDETL 0x0041b940 */
/* ADDRESS: SERVER 0x100068e0 */
/* ADDRESS: SERVERDE 0x10006430 */
/* ADDRESS: GOLDDE 0x004226a0 */
void m_init(int n)
{
	int len;

	m_TrackedSlotCapacity = n;
	m_AllocatedBytes = 0;
	m_PeakBytes = 0;
	m_AllocatedBlockCount = 0;
	m_PeakBlockCount = 0;
	len = n * 16;
	m_TrackedSlotArray = malloc((unsigned int) len);
	/* Homing the length in the parameter slot reproduces the target's `mov [ebp+8],edi` / `mov
	 * ebx,[ebp+8]` pair; without it the length stays in a register across the call. The store must
	 * be plain: volatile orders it ahead of the allocator call and loses the `add esp,4` /
	 * m_TrackedSlotArray store pairing (90 matched). Reading the dest back through a volatile alias
	 * into a local emits the target's `mov edi,[m_TrackedSlotArray]` reload after the `a3` store
	 * instead of carrying the malloc result in edi. With a plain read of the homed length this
	 * closes the 3-byte call-region gap: 105 -> 110 matched. The pairing is coupled: the volatile
	 * alias with a volatile count read scores 90, and a plain dest copy with either count form
	 * scores 105. */
	n = len;
	/* Minimal inline-asm block-fill: the original's zero-fill here is a hand-written 24-byte
	 * prelude (lea ecx,[edi+edi*2] / and 3 / sub ebx,ecx / jle / rep stosb / mov ecx,ebx / and
	 * ebx,3 / shr ecx,2 / rep stosd / add ecx,ebx / rep stosb). It is byte-invariant at all 725+
	 * sites across the four shipped binaries (always ebx as scratch), absent from LIBCMT, never
	 * emitted by any ms vc6 C spelling, and its operands are homed to memory exactly as asm
	 * operands are. Only reproducing it matches this region in pure C + this block
	 * (docs/msvc6-allocator.md, Finding 19). */
	/*
	 * TODO: replace this inline-asm fill with proper C once a spelling is
	 * found; no msvc6 C memset/memcpy form emits the prelude
	 * (archived docs/msvc6-allocator.md Finding 19).
	 */
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (m_TrackedSlotArray);
		int fill_len_ = (int) (n);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, m_TrackedSlotArray ; edi = destination
		mov ebx, n                  ; ebx = byte count
		xor eax, eax                ; fill value 0
		lea ecx, [edi+edi*2]        ; ecx = 3 * destination
		and ecx, 3                  ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx                ; bytes left after the head
		jle short L1                ; too short for the aligned path: do it all bytewise
		rep stosb                   ; fill one byte at a time
		mov ecx, ebx                ; ecx = bytes after the head
		and ebx, 3                  ; ebx = tail bytes
		shr ecx, 2                  ; ecx = whole dwords
		rep stosd                   ; fill four bytes at a time
	L1:
		add ecx, ebx                ; ecx = remaining bytes
		rep stosb                   ; fill one byte at a time
	}
	/* clang-format on */
#endif
	strcpy(m_AllocRoot.name, "_main_:");
	m_AllocRoot.count_total = 0;
	m_AllocRoot.size_total = 0;
	m_AllocRoot.count_max = 0;
	m_AllocRoot.size_max = 0;
	m_AllocRoot.count = 0;
	m_AllocRoot.next = 0;
}
#pragma optimize("", on)

#include "rebrew_globals.h"
#include "rebrew_types.h"

#include <stdio.h>
#include <string.h>

#pragma intrinsic(memset, strcmp, strcpy)

/* Client spellings name the same tracker state; these aliases allocate no storage. */

/* ADDRESS: GOLD 0x00422750 */
/* ADDRESS: GOLDTL 0x0041df00 */
/* ADDRESS: GOLDDETL 0x0041b9f0 */
/* ADDRESS: SERVER 0x10006990 */
/* ADDRESS: SERVERDE 0x100064e0 */
/* ADDRESS: GOLDDE 0x00422750 */
void m_ReportGroupInfo(const char* toggle)
{
	char buf[0x400];
	char buf2[0x10];
	struct ALLOC_GROUP_NODE* node;
	char* slot;
	int i;
	char match;
	char* p;

	if (m_AllocatedBytes == 0 && m_AllocatedBlockCount == 0) {
		sprintf(
			buf,
			"[*] Memory-Subsystem-Information:\n--> max_used %i blocks in %i bytes (%ik).",
			m_PeakBlockCount,
			m_PeakBytes,
			m_PeakBytes >> 10
		);
	}
	else {
		sprintf(
			buf,
			"[*] Memory-Subsystem-Information: [*]\n--> max_used %i blocks in %i bytes (%ik). %i block(s) left in %i "
			"(%ik) bytes.",
			m_PeakBlockCount,
			m_PeakBytes,
			m_PeakBytes >> 10,
			m_AllocatedBlockCount,
			m_AllocatedBytes,
			m_AllocatedBytes >> 10
		);
	}
#ifdef REBREW_SERVER
	LogMessageInternal("D:\\Develop\\Units\\m_alloc\\m_alloc.c", 0x1b5, buf, 1);
	LogMessageInternal("D:\\Develop\\Units\\m_alloc\\m_alloc.c", 0x1b6, "---g-r-o-u-p---i-n-f-o-s---", 1);
#endif
	node = &m_AllocRoot;
	while (node != 0) {
		if (toggle != 0 && strstr(node->name, toggle) != 0) {
			match = 1;
		}
		else {
			match = 0;
		}
		if (node->count_max > 0) {
			if (node->name[0] != '!' || node->count_total != 0 || match != 0) {
				if (toggle == 0 || match != 0) {
					strcpy(buf2, node->name);
					p = strrchr(buf2, 0x3a);
					if (p != 0) {
						*p = 0;
					}
					if (node->size_total == 0 && node->count_total == 0) {
						sprintf(
							buf,
							"[%s] w/ %i (%ik) bytes in %i block(s) (called %i times).",
							buf2,
							node->size_max,
							node->size_max >> 10,
							node->count_max,
							node->count
						);
					}
					else {
						sprintf(
							buf,
							"[%s] -> w/ %i/%i (%ik/%ik) bytes in %i/%i block(s) (called %i times).",
							buf2,
							node->size_total,
							node->size_max,
							node->size_total >> 10,
							node->size_max >> 10,
							node->count_total,
							node->count_max,
							node->count
						);
					}
#ifdef REBREW_SERVER
					LogMessageInternal("D:\\Develop\\Units\\m_alloc\\m_alloc.c", 0x1cc, buf, 1);
#endif
					if (match != 0) {
						for (i = 0, slot = (char*) m_TrackedSlotArray; i < m_TrackedSlotCapacity; i++, slot += 0x10) {
							if (*(char**) (slot + 8) != 0 && *(struct ALLOC_GROUP_NODE**) slot == node) {
								sprintf(
									buf,
									"{%s} w/ %i bytes (%ik).",
									*(char**) (slot + 4),
									*(int*) (slot + 0xc),
									*(int*) (slot + 0xc) >> 10
								);
#ifdef REBREW_SERVER
								LogMessageInternal("D:\\Develop\\Units\\m_alloc\\m_alloc.c", 0x1d5, buf, 1);
#endif
							}
						}
#ifdef REBREW_SERVER
						LogMessageInternal(
							"D:\\Develop\\Units\\m_alloc\\m_alloc.c",
							0x1d8,
							"---g-r-o-u-p---d-o-n-e---",
							1
						);
#endif
					}
				}
			}
		}
		node = node->next;
	}
#ifdef REBREW_SERVER
	LogMessageInternal("D:\\Develop\\Units\\m_alloc\\m_alloc.c", 0x1dc, "---d-u-m-p---d-o-n-e---", 1);
#endif
}

#ifndef REBREW_SERVER
#include "Develop/Units/Error/error_message.h"
#endif
/* ADDRESS: GOLD 0x00422910 */
/* ADDRESS: GOLDTL 0x0041e0c0 */
/* ADDRESS: GOLDDETL 0x0041bbb0 */
/* ADDRESS: SERVER 0x10006c00 */
/* ADDRESS: SERVERDE 0x100066a0 */
/* ADDRESS: GOLDDE 0x00422910 */
void m_ShutdownAllocator(void)
{
	char buf[0x400];
	int i;
	char* item;
	char* node;
	char* next;

	if (m_AllocatedBlockCount != 0 || m_AllocatedBytes != 0) {
		sprintf(
			buf,
			"[*] Memory-Shutdown-Anomaly: [*]\nUsed %i blocks in %i bytes.\n\n%i block(s) left in %i bytes.",
			m_PeakBlockCount,
			m_PeakBytes,
			m_AllocatedBlockCount,
			m_AllocatedBytes
		);
		ReportMessage(buf);
		if (m_ReportGroupsOnShutdown != 0) {
			m_ReportGroupInfo(0);
		}
	}
	else {
		if (m_ReportGroupsOnShutdown == 0) {
			goto cleanup;
		}
		m_ReportGroupInfo(0);
	}
	i = 0;
	if (m_TrackedSlotCapacity <= 0) {
		goto cleanup;
	}
	item = (char*) m_TrackedSlotArray + 8;
	do {
		if (*(char**) item != 0) {
			sprintf(buf, "-> Pointer not freed:%s", *(char**) (item - 4));
#ifdef REBREW_SERVER
			LogMessageInternal("D:\\Develop\\Units\\m_alloc\\m_alloc.c", 0x203, buf, 1);
#endif
			free(*(void**) item);
			*(char**) item = 0;
		}
		i++;
		item += 0x10;
	} while (i < m_TrackedSlotCapacity);
cleanup:
	m_PeakBlockCount = 0;
	m_AllocatedBlockCount = 0;
	m_PeakBytes = 0;
	m_AllocatedBytes = 0;
	m_TrackedSlotCapacity = 0;
	node = (char*) m_AllocRoot.next;
	while (node != 0) {
		next = *(char**) (node + 0x24);
		free(node);
		node = next;
	}
	free((void*) m_TrackedSlotArray);
	m_TrackedSlotArray = 0;
}

#ifndef REBREW_SERVER
#undef ReportMessage
#endif

/* Allocates a block from the packet pool free list. Falls back
 * to HeapAlloc if the pool is exhausted. Thread-safe via
 * critical section. */

/* SIZE 0x10 */
struct M_POOL_BLOCK {
	int count;
	int max;
	int size;
	struct M_POOL_BLOCK* next;
};

/* The target keeps a frame pointer here (push ebp / mov ebp,esp) and homes the memset operands back
 * into the incoming parameter slots at [ebp+8]/[ebp+0xc]. The pragma gives this one function the
 * frame without a per-file /Oy-, which would break its file-mates (see docs/msvc6-c-shapes.md
 * sections 12 and 13). Residual at 245/270 (obj 258) is the block-fill prelude and nothing else.
 * The mismatched bytes are offsets 0xe9 and 0xeb-0x101, one contiguous run covering the prelude and
 * the epilogue it displaces; the first 0xe8 bytes are byte-identical. Sequence-aligning the two
 * instruction streams gives 96 of 102 candidate instructions identical at zero shift, with the 6
 * differing pairs all inside the prelude window. See docs/msvc6-allocator.md, "m_PoolAlloc
 * (0x10006d20) / srv_InitBuildingTypeTable (0x1000b040)".
 *
 * Re-measured: the delta is 24 bytes, all of them the prelude and the epilogue it displaces. The
 * candidate is byte-identical through offset 0xe7, including both parameter homes (`mov
 * [ebp+0xc],edx` at 0xdf and `mov [ebp+8],esi` at 0xe2) and the `mov edi,[ebp+0xc]` reload at 0xe5.
 * The first differing byte is at 0xe8, the length reload: the target takes ebx, the candidate ecx,
 * which the following prelude forces (`lea ecx,[edi+edi*2]` needs ecx free), so it is not
 * separable. Nothing outside the window differs, and the residual attributable to the prelude alone
 * is the full 24 bytes. Probes that all held or regressed 245: the two volatile read-backs swapped
 * (242), a second volatile round-trip on the length (239, obj 264), unsigned length (245), the two
 * homes swapped (241), and an arithmetic no-op on the length (245). */
#pragma optimize("y", off)
/* ADDRESS: GOLD 0x00422a20 */
/* ADDRESS: GOLDTL 0x0041e1d0 */
/* ADDRESS: GOLDDETL 0x0041bcc0 */
/* ADDRESS: SERVER 0x10006d20 */
/* ADDRESS: SERVERDE 0x100067b0 */
/* ADDRESS: GOLDDE 0x00422a20 */
void* m_PoolAlloc(struct M_POOL_BLOCK** head, int size, int max_items)
{
	int asize;
	struct M_POOL_BLOCK* block;
	int i;
	char* slot;

	if (head == 0 || (unsigned int) size <= 0 || max_items <= 0) {
		return 0;
	}
	asize = size + 4;
	if ((size & 3) > 0) {
		asize += 4 - (size & 3);
	}
	block = *head;
	if (block == 0) {
		block = (struct M_POOL_BLOCK*) m_alloc(asize * max_items + 0x10, "m:pool_get_free(tp_m_pool)");
		*head = block;
		block->count = 0;
		block->max = max_items;
		block->size = asize;
		block->next = 0;
	}
	else {
		while (block != 0 && (block->count >= block->max || block->size != asize)) {
			block = block->next;
		}
		if (block == 0) {
			block = (struct M_POOL_BLOCK*) m_alloc(asize * max_items + 0x10, "m:pool_alloc(tp_m_pool)");
			block->count = 0;
			block->max = max_items;
			block->size = asize;
			block->next = *head;
			*head = block;
		}
	}
	slot = (char*) block + 0x10;
	for (i = 0; i < block->max; i++, slot += block->size) {
		if (*(int*) slot == 0) {
			{
				char* alen;
				int count;
				char* fdest;
				int flen;
				/* The target's fill operands live in the incoming parameter slots: dest at
				 * [ebp+0xc] and len at [ebp+8]. That is not a hand-placed home: /O2 reuses the dead
				 * parameter slots for the two block-scoped locals when they are ordinary
				 * (non-volatile) variables named directly by the asm block. Forcing the same slots
				 * through `*(volatile int*)&head` aliases scores 266/270: the volatile edge pins
				 * the two stores in source order, so the target's descending [ebp+0xc] / [ebp+8]
				 * order cannot be expressed, and any source swap sinks the `alen -= 4` (ADD esi,-4)
				 * below the stores (260). With named locals msvc6 emits dest then len, in the
				 * target's order, with `alen -= 4` still ahead of both: 270/270.
				 *
				 * The prelude itself is the original's hand-written 24-byte block-fill (archived
				 * docs/msvc6-allocator.md Finding 19); no msvc6 C memset/memcpy spelling emits it. */
				alen = (char*) (unsigned) asize;
				count = block->count;
				slot += 4;
				count++;
				alen -= 4;
				asize = (int) (unsigned) alen;
				block->count = count;
				*(int*) (slot - 4) = (int) block;
				fdest = (char*) slot;
				flen = (int) alen;
#ifdef NOASM
				{
					char* fill_dst_ = (char*) (fdest);
					int fill_len_ = (int) (flen);

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
				 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
				 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill macro, and no MSVC 6 memset spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, fdest       ; edi = destination
					mov ebx, flen        ; ebx = byte count
					xor eax, eax         ; fill value 0
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L1         ; too short for the aligned path: do it all bytewise
					rep stosb            ; fill one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep stosd            ; fill four bytes at a time
				L1:
					add ecx, ebx         ; ecx = remaining bytes
					rep stosb            ; fill one byte at a time
				}
				/* clang-format on */
#endif
				return slot;
			}
		}
	}
	return 0;
}
#pragma optimize("", on)

/* ADDRESS: GOLD 0x00422b30 */
/* ADDRESS: GOLDTL 0x0041e2e0 */
/* ADDRESS: GOLDDETL 0x0041bdd0 */
/* ADDRESS: SERVER 0x10006e30 */
/* ADDRESS: SERVERDE 0x100068c0 */
/* ADDRESS: GOLDDE 0x00422b30 */
void m_pool_free(int* pool, int* block)
{
	int* slot;
	int* blk;
	int* prev;

	slot = (int*) ((char*) block - 4);
	if (slot == 0 || *slot == 0) {
#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)
		ReportFatalError(
			"D:\\Develop\\Units\\m_alloc\\m_alloc.c",
			0x279,
			"m_pool_free: tried to free invalid pool-entry (or overwritten void*)!"
		);
#endif
		return;
	}
	blk = (int*) *slot;
	if ((unsigned int) (char*) block < (unsigned int) ((char*) blk + 0x10) ||
		(unsigned int) (char*) block >= (unsigned int) ((char*) blk + 0x10 + blk[2] * blk[1])) {
#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)
		ReportFatalError(
			"D:\\Develop\\Units\\m_alloc\\m_alloc.c",
			0x279,
			"m_pool_free: tried to free invalid pool-entry (or overwritten void*)!"
		);
#endif
		return;
	}
	*slot = 0;
	blk[0]--;
	if (blk[0] == 0) {
		if (blk == (int*) *pool) {
			*pool = blk[3];
			m_FreeTracked(blk);
			return;
		}
		prev = (int*) *pool;
		while (prev[3] != (int) blk) {
			prev = (int*) prev[3];
		}
		prev[3] = blk[3];
		m_FreeTracked(blk);
	}
}

/* Client-only pool helpers (TL 0x41e350..0x41e4d0, after m_pool_free; discarded). An iterator is
 * three ints: the current block, the next slot index in it, and the block's used slots left. */
#include "m_pool.h"
/* ADDRESS: GOLD 0x00422ba0 */
/* ADDRESS: GOLDTL 0x0041e350 */
/* ADDRESS: GOLDDETL 0x0041be40 */
/* ADDRESS: GOLDDE 0x00422ba0 */
void* m_pool_next(int* it)
{
	int idx;
	int stride;
	char* slot;

#if defined(REBREW_SERVER) && defined(REBREW_LEGACY_SERVER_LAYOUT)
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\Units\\m_alloc\\m_alloc.c", 1126, "m_pool_next(): enter", 1);
#endif
	if (it != 0 && it[0] != 0) {
		idx = it[1];
		do {
			stride = ((struct M_POOL_BLOCK*) it[0])->size;
			if (it[2] == 0) {
				it[2] = ((struct M_POOL_BLOCK*) it[0])->count;
			}
			slot = (char*) it[0] + 0x10 + it[1] * stride;
			while (it[2] > 0) {
				if (*(int*) slot != 0) {
					if (--it[2] <= 0) {
						it[0] = (int) ((struct M_POOL_BLOCK*) it[0])->next;
						it[1] = 0;
						it[2] = 0;
					}
					else {
						it[1] = idx + 1;
					}
					return slot + 4;
				}
				idx++;
				slot += stride;
			}
			it[0] = (int) ((struct M_POOL_BLOCK*) it[0])->next;
		} while (it[0] != 0);
	}
	return 0;
}

/* ADDRESS: GOLD 0x00422c30 */
/* ADDRESS: GOLDTL 0x0041e3e0 */
/* ADDRESS: GOLDDETL 0x0041bed0 */
/* ADDRESS: GOLDDE 0x00422c30 */
void* m_pool_first(struct M_POOL_BLOCK* head, int* it)
{
#if defined(REBREW_SERVER) && defined(REBREW_LEGACY_SERVER_LAYOUT)
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\Units\\m_alloc\\m_alloc.c", 1158, "m_pool_first(): enter", 1);
#endif
	if (head != 0 && it != 0) {
		it[0] = (int) head;
		it[1] = 0;
		it[2] = 0;
		return m_pool_next(it);
	}
	return 0;
}

/* ADDRESS: GOLD 0x00422c60 */
/* ADDRESS: GOLDTL 0x0041e410 */
/* ADDRESS: GOLDDETL 0x0041bf00 */
/* ADDRESS: GOLDDE 0x00422c60 */
void m_pool_free_all(struct M_POOL_BLOCK** head)
{
	struct M_POOL_BLOCK* block;
	struct M_POOL_BLOCK* next;

#if defined(REBREW_SERVER) && defined(REBREW_LEGACY_SERVER_LAYOUT)
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\Units\\m_alloc\\m_alloc.c", 1174, "m_pool_free_all(): enter", 1);
#endif
	if (head == 0) {
		return;
	}
	block = *head;
	while (block != 0) {
		next = block->next;
		m_FreeTracked(block);
		block = next;
	}
	*head = 0;
}

/* ADDRESS: GOLDTL 0x0041e440 */
/* ADDRESS: GOLDDETL 0x0041bf30 */
int m_pool_clear(struct M_POOL_BLOCK** head)
{
	int n;
	struct M_POOL_BLOCK* block;
	int i;
	char* slot;

#if defined(REBREW_SERVER) && defined(REBREW_LEGACY_SERVER_LAYOUT)
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\Units\\m_alloc\\m_alloc.c", 1195, "m_pool_clear(): enter", 1);
#endif
	n = 0;
	if (head != 0) {
		block = *head;
		if (block != 0) {
			do {
				n += block->count;
				block->count = 0;
				slot = (char*) block + 0x10;
				for (i = 0; i < block->max; i++) {
					*(int*) slot = 0;
					slot += block->size;
				}
				block = block->next;
			} while (block != 0);
		}
	}
	return n;
}

/* ADDRESS: GOLDTL 0x0041e490 */
void m_pool_info(struct M_POOL_BLOCK** head, int* count, int* max, int* size)
{
	struct M_POOL_BLOCK* block;
	int a;
	int b;
	int c;

#if defined(REBREW_SERVER) && defined(REBREW_LEGACY_SERVER_LAYOUT)
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\Units\\m_alloc\\m_alloc.c", 1223, "m_pool_info(): enter", 1);
#endif
	a = 0;
	b = 0;
	c = 0;
	if (head != 0) {
		block = *head;
		if (block != 0) {
			a = block->count;
			b = block->max;
			c = block->size;
		}
	}
	if (count != 0) {
		*count = a;
	}
	if (max != 0) {
		*max = b;
	}
	if (size != 0) {
		*size = c;
	}
}

/* ADDRESS: GOLDTL 0x0041e4d0 */
void m_pool_stats(struct M_POOL_BLOCK* block, int* blocks, int* used, int* slots, unsigned int* avg_size)
{
	int c;
	int a;
	int b;
	unsigned int d;

#if defined(REBREW_SERVER) && defined(REBREW_LEGACY_SERVER_LAYOUT)
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\Units\\m_alloc\\m_alloc.c", 1254, "m_pool_stats(): enter", 1);
#endif
	c = 0;
	a = 0;
	b = 0;
	d = 0;
	for (; block != 0; block = block->next) {
		c++;
		a += block->count;
		b += block->max;
		d += block->size;
	}
	if (c > 0) {
		d /= c;
	}
	if (blocks != 0) {
		*blocks = c;
	}
	if (used != 0) {
		*used = a;
	}
	if (slots != 0) {
		*slots = b;
	}
	if (avg_size != 0) {
		*avg_size = d;
	}
}
