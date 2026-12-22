#include "event_queue.h"


typedef PQ_NODE(event_id_t) pq_node_t;

static int is_prior(pq_node_t a, pq_node_t b);

#define pq_create   PQ_FN(create, size_t)
#define pq_push     PQ_FN(push, size_t)
#define pq_pop      PQ_FN(pop, size_t)
#define pq_is_empty PQ_FN(is_empty, size_t)
#define pq_is_full  PQ_FN(is_full, size_t)

PQ_IMPLEMENT(event_id_t, is_prior)

static int is_prior(pq_node_t a, pq_node_t b)
{
    return b.priority - a.priority;
}

