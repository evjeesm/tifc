#ifndef _EVENT_SYSTEM_H_
#define _EVENT_SYSTEM_H_

#include "hashmap.h"
#include "event_type.h"
// #include "event_queue.h" /* eq_t */


typedef struct
{
    hashmap_t *event_types;             // <event_type_t> a.k.a publisher
    hashmap_t *event_handlers;          // <event_handler_t>
    // eq_t       event_handler_queue;     // <event_handler_t*>
    event_id_t next_event_type_id;      // incremental id counter for registering new publishers
    event_id_t next_event_handler_id;   // this is used to store fired event status
    // arena_t arena;                      // TODO: remove if not needed?
}
event_system_t;

typedef enum
{
    ES_OK = 0,
    ES_EVENT_ALREADY_EXISTS,
    ES_STATUS_NUM
}
es_status_t;

/*
* Initializer of the event system
*/
void es_init(event_system_t *const es);

/*
* Deinitializer.
*/
void es_deinit(event_system_t *const es);

/*
* Register a new event type in a system.
* Event type is described by an id.
**/
es_status_t es_create_publisher(event_system_t *const es, const event_type_opts_t *const event_type_opts);

/*
* Stop publishing
**/
void es_delete_publisher(event_system_t *const es, const event_id_t event_type_id);

/*
* Publisher interface for sending events.
**/
event_id_t es_send_event(event_system_t *const es, event_id_t event_type_id, void *const event_data);

/*
* Subscribe to specific event to receive it.
**/
void es_subscribe(event_system_t *const es, const event_subscriber_opts_t *subscriber_opts);

/*
*  Unsubscribe from the given publisher
**/
void es_unsubscribe(event_system_t *const es, const event_subscriber_opts_t *subscriber_opts);

/*
*  Each tick event system iterates through all events ensuring that they've got dispatched
**/
void es_tick(event_system_t *const es);

#endif /*_EVENT_SYSTEM_H_*/
