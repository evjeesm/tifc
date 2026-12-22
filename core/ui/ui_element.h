#ifndef _UI_ELEMENT_H_
#define _UI_ELEMENT_H_

#include "ui_base.h"
#include "display.h"
#include "input.h"


struct ui_element;

typedef struct ui_element_interface
{
    // optional override of the init
    ui_status_t (*init)(struct ui_t *const ui, struct ui_element *const ui_element, const void *const opts, ui_id_t const id);
    // override of the deinit
    void (*deinit)(struct ui_t *const ui, struct ui_element *const ui_element, ui_id_t const id);

    void (*recalculate) (struct ui_element *const element, disp_area_t *const bounds);
    void (*render) (const struct ui_element *element, display_t *const display);

    void (*enter) (struct ui_element *const ui_element, const disp_pos_t pos);
    void (*hover) (struct ui_element *const ui_element, const disp_pos_t pos);
    void (*leave) (struct ui_element *const ui_element, const disp_pos_t pos);
    void (*scroll) (struct ui_element *const ui_element, const disp_pos_t pos, const int direction);
    void (*press) (struct ui_element *const ui_element, const disp_pos_t pos, const int btn);
    void (*release) (struct ui_element *const ui_element, const disp_pos_t pos, const int btn);
    void (*keystroke) (struct ui_element *const ui_element, const keystroke_event_t *const event);
    void (*recv_focus) (struct ui_element *const ui_element);
    void (*lost_focus) (struct ui_element *const ui_element);
    /* ... */
}
ui_element_interface_t;


typedef struct ui_element
{
    ui_id_t                kind;    // used to retrieve kind of an instance
    ui_id_t                id;      // identifies itself in hashmap of instances of the kind
    ui_id_t                parent;  // parent link for referencing outer container
    disp_area_t            area;    // area that element occupies
    ui_element_interface_t impl;    // functionality
    arena_t                *arena;  // allocator
}
ui_element_t;


typedef struct
{
    ui_element_interface_t impl;
    arena_t                *arena;
}
ui_element_opts_t;


ui_kind_interface_t ui_element_get_kind_impl(void);
void *ui_element_alloc(arena_t *const arena);
ui_status_t ui_element_init(struct ui_t *const ui, ui_element_t *const ui_element, const ui_element_opts_t *const opts, ui_id_t const id);
void ui_element_deinit(struct ui_t *const ui, ui_element_t *const ui_element, ui_id_t const id);
void ui_element_recalculate(ui_element_t *ui_element, disp_area_t *const bounds);
void ui_element_render(const ui_element_t *ui_element, display_t *const display);
void ui_element_enter(ui_element_t *const ui_element, const disp_pos_t pos);
void ui_element_hover(ui_element_t *const ui_element, const disp_pos_t pos);
void ui_element_leave(ui_element_t *const ui_element, const disp_pos_t pos);
void ui_element_scroll(ui_element_t *const ui_element, const disp_pos_t pos, const int direction);
void ui_element_press(ui_element_t *const ui_element, const disp_pos_t pos, const int btn);
void ui_element_release(ui_element_t *const ui_element, const disp_pos_t pos, const int btn);
void ui_element_keystroke(ui_element_t *const ui_element, const keystroke_event_t *const event);
void ui_element_recv_focus(ui_element_t *const ui_element);
void ui_element_lost_focus(ui_element_t *const ui_element);

#endif // _UI_ELEMENT_H_
