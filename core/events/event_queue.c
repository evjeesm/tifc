#include "event_queue.h"


static int eq_is_prior(pq_node_t a, pq_node_t b);

#define pq_create   PQ_FN(create, event_id_t)
#define pq_push     PQ_FN(push, event_id_t)
#define pq_pop      PQ_FN(pop, event_id_t)
#define pq_is_empty PQ_FN(is_empty, event_id_t)
#define pq_is_full  PQ_FN(is_full, event_id_t)

#define EQ_CAPACITY 512

PQ_IMPLEMENT(event_id_t, eq_is_prior)

static int eq_is_prior(pq_node_t a, pq_node_t b)
{
    return b.priority - a.priority;
}

void eq_init(eq_t *const eq, arena_t *const arena)
{
    eq->pq = pq_create(arena, EQ_CAPACITY);
}

void eq_deinit(eq_t *const eq)
{
    
}

