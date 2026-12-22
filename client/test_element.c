#include "test_element.h"


static void test_element_recalculate(ui_element_t *const element, disp_area_t *const bounds);
static void test_element_render(const ui_element_t *element, display_t *const display);


ui_element_interface_t test_element_get_impl(void)
{
    return (ui_element_interface_t){
        // .alloc = test_element_alloc,
        .init = test_element_init,
        // .deinit = test_element_deinit,
        .recalculate = test_element_recalculate,
        .render = test_element_render,
    };
}

void *test_element_alloc(arena_t *const arena)
{
    assert(arena);

    return arena_alloc(arena, sizeof(test_element_t));
}


ui_status_t test_element_init(struct ui_t *const ui, ui_element_t *const element, const void *const opts, ui_id_t const id)
{
    assert(ui);
    assert(element);
    assert(opts);

    test_element_t * test_element = (test_element_t*) element;
    const test_element_opts_t *const test_element_opts = opts;
    test_element->payload = test_element_opts->payload;

    return UI_SUCCESS;
}


void test_element_deinit(struct ui_t *const ui, ui_element_t *const element, ui_id_t const id)
{
}


static void test_element_recalculate(ui_element_t *const element, disp_area_t *const bounds)
{
}


static void test_element_render(const ui_element_t *element, display_t *const display)
{
    S_LOG(LOGGER_DEBUG, "test_element::render()");
    test_element_t *test_element = (test_element_t*)element;
    disp_pos_t pos = { 0, 0 };
    style_t style = { };
    display_draw_string(display, test_element->payload.text_size, test_element->payload.text, pos, style);
}


