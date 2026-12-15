#ifndef M_POOL_H
#define M_POOL_H

struct M_POOL_BLOCK;
/* Pool-head storage is one pointer (data rows: char[4] pool heads).
 * m_PoolAlloc/m_pool_free/m_pool_free_all are declared in m_alloc.h. */
extern void* m_pool_next(int* it);
extern void* m_pool_first(struct M_POOL_BLOCK* head, int* it);

#endif /* M_POOL_H */
