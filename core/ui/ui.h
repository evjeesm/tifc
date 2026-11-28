#ifndef _UI_H_
#define _UI_H_

#include "ui_element.h"
#include "ui_container.h"

#include "input.h"
#include "hashmap.h"

#define MAX_KINDS 32

typedef enum
{
    UI_KIND_ELEMENT   = 0,
    UI_KIND_CONTAINER = 1,
    LAST_UI_KIND
}
ui_kind_ids_t;

typedef void *(*inst_alloc_t) (arena_t *const arena);
typedef void  (*inst_init_t) (void *const instance, void *const opts);
typedef void  (*inst_deinit_t) (void *const instance);

typedef struct
{
    inst_alloc_t inst_alloc;
    inst_init_t inst_init;
    inst_deinit_t inst_deinit;
}
ui_kind_interface_t;


typedef struct
{
    /* behavior */
    ui_kind_interface_t impl;

    /* custom kind data */
    void *data;

    /* storage */
    hashmap_t *instances;
}
ui_kind_t;


typedef struct
{
    ui_kind_interface_t impl;
    void                *data;
    size_t              instance_size;
}
ui_kind_opts_t;


typedef struct
{
    /* Element storage type   */
    /* hashmap_t *elements;   */
    /* hashmap_t *containers; */

    ui_kind_t kinds[MAX_KINDS];  /* Register element kind */

    ui_id_t new_kind_id;    /* Incremental id for kinds */
    ui_id_t new_element_id; /* Incremental id for elements */

    input_hooks_t hooks;
    bool exit_requested;
}
ui_t;


typedef enum ui_status
{
    UI_SUCCESS = 0,
    UI_FAIL = 1,
    UI_CONTAINER_NOT_FOUND = 2,
    UI_ELEMENT_NOT_FOUND = 3,
}
ui_status_t;


void ui_init(ui_t *const ui);
void ui_deinit(ui_t *const ui);
void ui_render(ui_t *const ui, display_t *const display);
void ui_recalculate(ui_t *const ui, const display_t *const display);

ui_id_t ui_create_kind(ui_t *const ui, ui_kind_opts_t *const opts);
ui_id_t ui_create_instance_of_kind(ui_t *const ui, const ui_id_t kind, arena_t *const arena, void *const instance_opts);
ui_id_t ui_create_element(ui_t *const ui, ui_element_opts_t *const opts);
ui_id_t ui_create_container(ui_t *const ui, ui_container_opts_t *const opts);
ui_status_t ui_assign_to_container(ui_t *const ui, ui_id_t element_id, ui_id_t container_id, ui_id_t area_id);



#endif /* _UI_H_ */
