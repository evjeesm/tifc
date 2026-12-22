#ifndef _UI_H_
#define _UI_H_

#include "ui_element.h"
#include "ui_container.h"

#include "input.h"
#include "hashmap.h"

#define MAX_KINDS 32

typedef enum
{
    UI_KIND_BASE      = 0,
    UI_KIND_ELEMENT   = 1,
    UI_KIND_CONTAINER = 2,
    LAST_UI_KIND
}
ui_kind_ids_t;

typedef struct ui_t ui_t;



typedef struct
{
    /* behavior */
    ui_kind_interface_t impl;

    /* custom kind data */
    void *data;

    /* storage */
    hashmap_t *components;
}
ui_kind_t;


typedef struct
{
    ui_kind_interface_t impl;
    void                *data;
    size_t              instance_size;
}
ui_kind_opts_t;


struct ui_t
{
    /* Element storage type   */
    /* hashmap_t *elements;   */
    /* hashmap_t *containers; */

    ui_kind_t kinds[MAX_KINDS];  /* Register element kind */

    ui_id_t new_kind_id; /* Incremental id for kinds */
    ui_id_t new_instance_id; /* Incremental id for instances */

    input_hooks_t hooks;
    bool exit_requested;
};



void ui_init(ui_t *const ui);
void ui_deinit(ui_t *const ui);
void ui_render(ui_t *const ui, display_t *const display);
void ui_recalculate(ui_t *const ui, const display_t *const display);

ui_id_t ui_create_kind(ui_t *const ui, ui_kind_opts_t *const opts);

// creates a component of a given kind for a specific instance
ui_status_t ui_create_component(ui_t *const ui, const ui_id_t kind, arena_t *const arena, void *const opts, const ui_id_t id);

ui_id_t ui_create_instance_of_kind(ui_t *const ui, const ui_id_t kind, arena_t *const arena, void *const instance_opts);

ui_id_t ui_create_element(ui_t *const ui, ui_element_opts_t *const opts);
ui_id_t ui_create_container(ui_t *const ui, ui_container_opts_t *const opts);

ui_status_t ui_assign_to_container(ui_t *const ui, ui_id_t element_id, ui_id_t container_id, ui_id_t area_id);



#endif /* _UI_H_ */
