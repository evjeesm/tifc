#ifndef _EVENT_QUEUE_H_
#define _EVENT_QUEUE_H_

#include "event_type.h"
#include "arena.h"
#include "pq.h"


PQ_DECLARE(event_id_t)
typedef PQ(event_id_t) pq_t;
typedef PQ_NODE(event_id_t) pq_node_t;

typedef struct eq
{
    pq_t *pq;
}
eq_t;

void eq_init(eq_t *const eq, arena_t *const arena);
void eq_deinit(eq_t *const eq);


#endif/* _EVENT_QUEUE_H_ */
