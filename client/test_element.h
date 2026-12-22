#ifndef _TEST_ELEMENT_H_
#define _TEST_ELEMENT_H_

#include "ui_element.h"

typedef struct test_element_payload
{
    const char *text;
    size_t text_size;
}
test_element_payload_t;

typedef struct test_element_opts
{
    ui_element_opts_t element_opts;
    test_element_payload_t payload;
}
test_element_opts_t;

typedef struct test_element_t
{
    test_element_payload_t payload;
}
test_element_t;

ui_element_interface_t test_element_get_impl(void);
void *test_element_alloc(arena_t *const arena);
ui_status_t test_element_init(struct ui_t *const ui, ui_element_t *const element, const void *const opts, ui_id_t const id);
void test_element_deinit(struct ui_t *const ui, ui_element_t *const element, ui_id_t const id);


#endif/* _TEST_ELEMENT_H_ */
