#ifndef _UI_BASE_H_
#define _UI_BASE_H_

#include "arena.h"

/*
* Any new type of the object in tifc has this base type.
* Therefore the user is obligated to create it first while introducing new kind of data.
*/

struct ui_t;
typedef size_t ui_id_t; // identifier used for everything (kinds,instances)

typedef enum ui_status
{
    UI_SUCCESS = 0,
    UI_FAIL = 1,
    UI_CONTAINER_NOT_FOUND = 2,
    UI_ELEMENT_NOT_FOUND = 3,
}
ui_status_t;

typedef void *(*inst_alloc_t) (arena_t *const arena);
typedef ui_status_t (*inst_init_t) (struct ui_t *const ui, void *const instance, void *const opts, ui_id_t const instance_id);
typedef void  (*inst_deinit_t) (struct ui_t *const ui, void *const instance, ui_id_t const instance_id);

typedef struct
{
    inst_alloc_t inst_alloc;
    inst_init_t inst_init;
    inst_deinit_t inst_deinit;
}
ui_kind_interface_t;

typedef struct ui_base
{
    ui_id_t kind;    // used to retrieve polymorphic kind of the instance
                     // TODO: Relpace with bitset map of registered components

    ui_id_t id;      // identifies itself in the hashmap of components
    ui_id_t next;    // next component kind

    arena_t *arena;  // allocator
}
ui_base_t;

typedef struct
{
    arena_t *arena;
}
ui_base_opts_t;



ui_kind_interface_t ui_base_get_kind_impl(void);
void *ui_base_alloc(arena_t *const arena);
ui_status_t ui_base_init(struct ui_t *const ui, ui_base_t *const ui_base, const ui_base_opts_t *const opts, ui_id_t const instance);
void ui_base_deinit(struct ui_t *const ui, ui_base_t *const ui_base, ui_id_t const instance);

#endif/* _UI_BASE_H_ */
