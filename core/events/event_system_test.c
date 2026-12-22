#include "event_system.h"
#include "utils.h"
#include "testing.h"

#include <stdio.h>
#include <stdbool.h>
#include <stdio.h>

// USER DEFINED EVENTS IMPLEMENTATION
typedef enum
{
    MY_EVENT_KEYBOARD = 0,
    MY_EVENT_MOUSE
}
my_event_type;

typedef struct
{
    void *binding_stub;
}
keyboard_event_type_data_t;

typedef struct
{
    void *spidex_stub;
}
mouse_event_type_data_t;

typedef struct
{
    void *stub;
}
subscriber_data_t;

void keyboard_subscribe(void *const subscriber, event_type_t *const event_type)
{
    printf("SUBSCRIBE for keyboard; subscriber: (%p) -> event_type: (%p)\n", subscriber, event_type);
}

void keyboard_unsubscribe(void *const subscriber, event_type_t *const event_type)
{
    printf("UNSUB from keyboard; subscriber: (%p) -> event_type_data: (%p)\n", subscriber, event_type);
}

void keyboard_send(event_type_t *const event_type, event_handler_t *const handler)
{
    UNUSED(handler);
    printf("SEND keyboard; event_data: (%p) -> event_type: (%p)\n", handler->data, event_type);
}

void keyboard_receive(void *const subscriber_data, event_type_t *const event_type, void *const event_data, const event_id_t handler)
{
    printf("RECEIVE kb; subscriber_data: (%p), event_type: (%p), handler_id: (%zu)\n", subscriber_data, event_type, handler);
}

int keyboard_tick(event_type_t *const event_type, event_handler_t *const handler)
{
    UNUSED(event_type, handler);
    printf("TICK keyboard\n");
    return 0;
}

void keyboard_close(event_type_t *const event_type)
{
    printf("CLOSE keyboard event: (%p) \n", event_type);
}

void keyboard_on_publisher_close(void *const subscriber_data, void *const event_type_data)
{
    printf("On CLOSE keyboard event\n");
}

static event_publisher_interface_t get_my_kb_event_pub_impl(void)
{
    return (event_publisher_interface_t){
        .subscribe = keyboard_subscribe,
        .unsubscribe = keyboard_unsubscribe,
        .send = keyboard_send,
        .tick = keyboard_tick,
        .close = keyboard_close,
    };
}

static event_subscriber_interface_t get_my_kb_event_sub_impl(void)
{
    return (event_subscriber_interface_t){
        .on_event = keyboard_receive,
        .on_publisher_close = keyboard_on_publisher_close,
    };
}

void mouse_subscribe(void *const subscriber, event_type_t *const event_type)
{
    printf("SUBSCRIBE for mouse; subscriber: (%p) -> event_type: (%p)\n", subscriber, event_type);
}

void mouse_unsubscribe(void *const subscriber, event_type_t *const event_type)
{
    printf("UNSUB from mouse; subscriber: (%p) -> event_type_data: (%p)\n", subscriber, event_type);
}

void mouse_send(event_type_t *const event_type, event_handler_t *const handler)
{
    printf("DISPATCH mouse; event_data: (%p) -> event_type: (%p)\n", handler->data, event_type);
}

void mouse_receive(void *const subscriber_data, event_type_t *const event_type, void *const event_data, const event_id_t handler)
{
    printf("RECEIVE mouse; subscriber_data: (%p), event_type: (%p), handler_id: (%zu)\n", subscriber_data, event_type, handler);
}

int mouse_tick(event_type_t *const event_type, event_handler_t *const handler)
{
    UNUSED(event_type, handler);
    printf("TICK mouse\n");
    return 0;
}

void mouse_close(event_type_t *const event_type)
{
    printf("CLOSE mouse event: (%p) \n", event_type);
}

void mouse_on_publisher_close(void *const subscriber_data, void *const event_type_data)
{
    printf("On PUBLISHER_CLOSE mouse event\n");
}

static event_publisher_interface_t get_my_mouse_event_pub_impl(void)
{
    return (event_publisher_interface_t){
        .subscribe = mouse_subscribe,
        .unsubscribe = mouse_unsubscribe,
        .send = mouse_send,
        .tick = mouse_tick,
        .close = mouse_close,
    };
}

static event_subscriber_interface_t get_my_mouse_event_sub_impl(void)
{
    return (event_subscriber_interface_t){
        .on_event = mouse_receive,
        .on_publisher_close = mouse_on_publisher_close,
    };
}

typedef void (*setup_func_t) (event_system_t *const es);
typedef bool (*test_func_t) (event_system_t *const es);
typedef void (*cleanup_func_t) (event_system_t *const es);

static bool run_test(const char *const test_name, setup_func_t setup_func, test_func_t test_func, cleanup_func_t cleanup_func);
static void setup(event_system_t *es);
static void cleanup(event_system_t *es);

static bool test_es(event_system_t *const es)
{
    TEST_ASSERT(es, RED("TEST"));

    /* USER allocates event type data */
    mouse_event_type_data_t mouse_event_type_data = {0};
    keyboard_event_type_data_t keyboard_event_type_data = {0};

    event_type_opts_t my_mouse_event_type_opts = {
        .event_type_id = MY_EVENT_MOUSE,
        .impl = get_my_mouse_event_pub_impl(),
        .data = &mouse_event_type_data,
    };

    event_type_opts_t my_keyboard_event_type_opts = {
        .event_type_id = MY_EVENT_KEYBOARD,
        .impl = get_my_kb_event_pub_impl(),
        .data = &keyboard_event_type_data,
    };

    /* Registering event types */
    es_create_publisher(es, &my_mouse_event_type_opts);
    es_create_publisher(es,  &my_keyboard_event_type_opts);

    // Subscribers

    subscriber_data_t subscriber_data;

    event_subscriber_opts_t my_mouse_sub_opts = {
        .event_type_id = MY_EVENT_MOUSE,
        .impl = get_my_mouse_event_sub_impl(),
        .subscriber_data = &subscriber_data,
    };
    es_subscribe(es, &my_mouse_sub_opts);

    event_subscriber_opts_t my_keyboard_sub_opts = {
        .event_type_id = MY_EVENT_KEYBOARD,
        .impl = get_my_kb_event_sub_impl(),
        .subscriber_data = &subscriber_data,
    };
    es_subscribe(es, &my_keyboard_sub_opts);

    TEST_SUCCESS();
}

int main(void)
{
    RUN_TEST(setup, test_es, cleanup);

    return 0;
}

static void setup(event_system_t *es)
{
    es_init(es);
}

static void cleanup(event_system_t *es)
{
    es_deinit(es);
}

static bool run_test(const char *const test_name, setup_func_t setup_func, test_func_t test_func, cleanup_func_t cleanup_func)
{
    event_system_t es;
    setup_func(&es);

    bool result = test_func(&es);
    if (!result) TEST_MSG("["RED("FAILED")"] Test %s\n", test_name);

    cleanup_func(&es);
    return result;
}

