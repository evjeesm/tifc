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
    ui_element_interface_t impl;
    arena_t *arena;

    test_element_payload_t payload;
}
test_element_opts_t;

typedef struct test_element_t
{
    ui_element_t ui_element;

    test_element_payload_t payload;
}
test_element_t;

ui_element_interface_t test_element_get_impl(void);

#endif/* _TEST_ELEMENT_H_ */
