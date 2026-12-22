#include "ui_base.h"
#include "utils.h" // UNUSED
#include "logger.h" // S_LOG
#include <assert.h>


ui_kind_interface_t ui_base_get_kind_impl(void)
{
    return (ui_kind_interface_t){
        .inst_alloc = (inst_alloc_t) ui_base_alloc,
        .inst_init = (inst_init_t) ui_base_init,
        .inst_deinit = (inst_deinit_t) ui_base_deinit,
    };
}


void *ui_base_alloc(arena_t *const arena)
{
    assert(arena);

    return arena_alloc(arena, sizeof(ui_base_t));
}


ui_status_t ui_base_init(struct ui_t *const ui, ui_base_t *const ui_base, const ui_base_opts_t *const opts, ui_id_t const id)
{
    UNUSED(id);

    assert(ui);
    assert(ui_base);
    assert(opts);


    S_LOG(LOGGER_DEBUG, "ui_base_init!\n");
    *ui_base = (ui_base_t){
        .arena = opts->arena,
    };

    return UI_SUCCESS;
}


void ui_base_deinit(struct ui_t *const ui, ui_base_t *const ui_base, ui_id_t const id)
{
    UNUSED(id);

    assert(ui);
    assert(ui_base);
}

