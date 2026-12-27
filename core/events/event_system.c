#include "event_system.h"
#include "assert.h"
#include "utils.h"

#define ARENA_IMPLEMENTATION
#include "arena.h"

void es_init(event_system_t *const es)
{
    assert(es);

    *es = (event_system_t){0};

    es->event_types = hm_create(.key_size = sizeof(event_id_t),
                                .value_size = sizeof(event_type_t),
                                .hashfunc = hash_longlong);
    assert((es->event_types) && "Failed to allocate hashmap!");

    es->event_handlers = hm_create(.key_size = sizeof(event_id_t),
                                   .value_size = sizeof(event_handler_t),
                                   .hashfunc = hash_longlong);
    assert((es->event_handlers) && "Failed to allocate hashmap!");

    eq_init(&es->event_handler_queue, &g_default_arena);
}

void es_deinit(event_system_t *const es)
{
    assert(es);
    assert(es->event_types);

    // do we care about ongoing events?
    eq_deinit(&es->event_handler_queue);
    hm_destroy(es->event_types);
}

es_status_t es_create_publisher(event_system_t *const es, const event_type_opts_t *const event_type_opts)
{
    assert(es);
    assert(event_type_opts);

    event_type_t *event=0;
    hm_status_t status = hm_reserve(&es->event_types,
                                    &event_type_opts->event_type_id,
                                    (void**const)&event);

    // Detecting if publisher of the event already registered in a system,
    // valid state and is a detectable runtime error
    if (HM_ALREADY_EXISTS == status) return ES_EVENT_ALREADY_EXISTS;

    *event = (event_type_t)
    {
        .impl = event_type_opts->impl,
        .data = event_type_opts->data,
    };

    return ES_OK;
}

event_id_t es_send_event(event_system_t *const es, event_id_t event_type_id, void *const event_data)
{
    assert(es);
    assert(event_type_id < es->next_event_type_id && "Incorrect event_type_id");

    // Access relevant event type by id
    event_type_t *type = hm_get(es->event_types, &event_type_id);

    // Trying to access event that is not stored in a system is an undefined condition!
    assert(type && "Event type doesn't exist!");

    // Handler id
    event_id_t event_id = es->next_event_handler_id++;

    // Allocate a handler for the event
    event_handler_t *handler;
    hm_status_t status = hm_reserve(&es->event_handlers, &event_id, (void**)&handler);
    assert(status && "Failed to hm_reserve handler");

    // Set up initial handler state
    handler->data = event_data;
    handler->status = EVENT_PENDING;

    // Implementation of the event might store an instance to that event during send procedure
    type->impl.send(type, handler);

    return event_id;
}

void es_subscribe(event_system_t *const es, const event_subscriber_opts_t *subscriber_opts)
{
    assert(es);
    assert(subscriber_opts);

    // Access relevant event type by id
    event_type_t *type = hm_get(es->event_types, &subscriber_opts->event_type_id);

    // Trying to access event that is not stored in a system is an undefined condition!
    assert(type && "Event type doesn't exist!");

    // Subscribing
    type->impl.subscribe(subscriber_opts->subscriber_data, type);
}

void es_unsubscribe(event_system_t *const es, const event_subscriber_opts_t *subscriber_opts)
{
    assert(es);
    assert(subscriber_opts);

    // Access relevant event type by id
    event_type_t *type = hm_get(es->event_types, &subscriber_opts->event_type_id);

    // Trying to access event that is not stored in a system is an undefined condition!
    assert(type && "Event type doesn't exist!");

    // Unsubscribing
    type->impl.unsubscribe(subscriber_opts->subscriber_data, type);
}

static int event_type_tick(const void *const key, void *const value, void *const param)
{
    UNUSED(key);

    hashmap_t *event_types = param;
    event_handler_t *handler = value;

    // Get event type from handler
    event_type_t *event_type = hm_get(event_types, &handler->type);
    assert(event_type);

    // propagating implementation status code back,
    // if status code differs from zero, iteration will stop half way through!
    return event_type->impl.tick(event_type, handler);
}

void es_tick(event_system_t *const es)
{
    assert(es);

    // Iterating over each and every event type and triggering implementation defined tick
    int status = hm_transform(es->event_handlers, event_type_tick, es->event_types);

    // Critical error occured during iteration
    // asserting for now, may be changed in the future
    assert(status == 0 && "Critical error");
}

