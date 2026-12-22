#ifndef _EVENT_TYPE_H_
#define _EVENT_TYPE_H_

#include "stddef.h"
#include "sparse.h"
#include "arena.h"

typedef size_t event_id_t;
typedef struct event_type event_type_t;

typedef enum
{
    EVENT_DONE = 0,
    EVENT_PENDING,
    EVENT_PROCESSING,
    EVENT_TIMEOUT,
    EVENT_STATUS_NUM
}
event_status_t;

typedef struct event_handler
{
    event_id_t     type;    // back reference to a type of the event
    event_status_t status;  // trackable status
    size_t         ttl;     // time to live (ticks)
    void *data;             // user passed data
}
event_handler_t;

typedef struct
{
    void (*subscribe) (void *const subscriber, struct event_type *const event_type);
    void (*unsubscribe) (void *const subscriber, struct event_type *const event_type);
    void (*send) (struct event_type *const event_type, event_handler_t *const event_handler);
    int (*tick) (struct event_type *const event_type, event_handler_t *const event_hander);

    void (*close) (struct event_type *const event_type);
    size_t (*subscriber_count) (struct event_type *const event_type);
}
event_publisher_interface_t;

typedef struct
{
    event_id_t event_type_id;
    event_publisher_interface_t impl;
    void *data;
}
event_type_opts_t;

struct event_type
{
    event_publisher_interface_t impl;
    void *data;
};

typedef struct
{
    void (*on_event) (void *const subscriber_data, event_type_t *const event_type, void *const event_data, const event_id_t handler);
    void (*on_publisher_close) (void *const subscriber_data, void *const event_type_data);
}
event_subscriber_interface_t;

typedef struct
{
    event_id_t event_type_id;
    event_subscriber_interface_t impl;
    void *subscriber_data;
}
event_subscriber_opts_t;

#endif/*_EVENT_TYPE_H_*/
