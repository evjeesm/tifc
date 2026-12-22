
#define ARENA_IMPLEMENTATION

#include "ui.h"
#include "display_types.h"
#include "input.h"
#include "logger.h"
#include "display.h"
#include "utils.h"


//
// Mouse events
//
static void ui_hover(const mouse_event_t *const, void *const);
static void ui_press(const mouse_event_t *const, void *const);
static void ui_release(const mouse_event_t *const, void *const);
static void ui_drag_begin(const mouse_event_t *const, void *const);
static void ui_drag(const mouse_event_t *const, const mouse_event_t *const, void *const);
static void ui_drag_end(const mouse_event_t *const, const mouse_event_t *const, void *const);
static void ui_scroll(const mouse_event_t *const, void *const);

//
// Keyboard
//
static void ui_keystroke(const keystroke_event_t *const, void *const);

static input_hooks_t hooks_init(void)
{
    return (input_hooks_t)
    {
        .on_hover = ui_hover,
        .on_press = ui_press,
        .on_release = ui_release,
        .on_drag_begin = ui_drag_begin,
        .on_drag = ui_drag,
        .on_drag_end = ui_drag_end,
        .on_scroll = ui_scroll,
        .on_keystroke = ui_keystroke,
    };
}


void ui_init(ui_t *const ui)
{
    *ui = (ui_t){
        .hooks = hooks_init(),
        .new_kind_id = UI_KIND_BASE,
    };

    ui_id_t base = ui_create_kind(ui, &(ui_kind_opts_t) {
        .instance_size = sizeof(ui_base_t*),
        .impl = ui_base_get_kind_impl() }
    );
    assert(base == UI_KIND_BASE && "Kind base id missmatch");

    ui_id_t element = ui_create_kind(ui, &(ui_kind_opts_t) {
        .instance_size = sizeof(ui_element_t*),
        .impl = ui_element_get_kind_impl() }
    );
    assert(element == UI_KIND_ELEMENT && "Element kind id missmatch");

    ui_id_t container = ui_create_kind(ui, &(ui_kind_opts_t) {
        .instance_size = sizeof(ui_container_t*),
        .impl = ui_container_get_kind_impl() }
    );
    assert(container == UI_KIND_CONTAINER && "Element kind id missmatch");
}


void ui_deinit(ui_t *const ui)
{
    assert(ui);
}

static int render_element(const void *const key, const void *const value, void *const param)
{
    UNUSED(key);

    // need deref because hashmap stores pointers to an arena allocated instance
    ui_element_t *element = *(ui_element_t**)value;
    display_t *display = param;

    S_LOG(LOGGER_DEBUG, "ui_render!\n");
    ui_element_render(element, display);
    return 0;
}

void ui_render(ui_t *const ui, display_t *const display)
{
    assert(ui);

    // render elements
    hashmap_t *elements = ui->kinds[UI_KIND_ELEMENT].components;
    hm_foreach(elements, render_element, display);
}

void ui_recalculate(ui_t *const ui, const display_t *const display)
{
    assert(ui);
    assert(display);

    // disp_area_t bounds = {
    //     .first = {0, 0},
    //     .second = {display->size.x - 1, display->size.y - 1}
    // };
}


ui_id_t ui_create_kind(ui_t *const ui, ui_kind_opts_t *const opts)
{
    ui_id_t kind_id = ui->new_kind_id;
    ui->kinds[kind_id] = (ui_kind_t){
        .impl = opts->impl,
        .data = opts->data,
        .components = hm_create(
            .hashfunc = hash_long,
            .key_size = sizeof(ui_id_t),
            .value_size = opts->instance_size,
        )
    };

    assert(ui->kinds[kind_id].components && "Failed to allocate storage for instances");

    ++ui->new_kind_id;
    return kind_id;
}

static ui_id_t create_base(ui_t *const ui, arena_t *const arena, ui_base_opts_t *const opts)
{
    assert(ui);
    assert(arena);
    assert(opts);

    ui_id_t inst_id = ui->new_instance_id++;
    ui_kind_t *base_kind = &ui->kinds[UI_KIND_BASE];
    void *memory = base_kind->impl.inst_alloc(arena);
    base_kind->impl.inst_init(ui, memory, opts, inst_id);

    void **const component = 0;
    hm_reserve(&base_kind->components, &inst_id, (void **const)&component);
    *component = memory;

    return inst_id;
}

static ui_base_t *get_base(ui_t *const ui, ui_id_t const id)
{
    assert(ui);
    assert(id < ui->new_instance_id && "invalid instance id");

    ui_kind_t *base_kind = &ui->kinds[UI_KIND_BASE];
    void **component = hm_get(base_kind->components, &id);

    return (component) ? *component : NULL;
}


ui_id_t ui_create_instance_of_kind(ui_t *const ui, const ui_id_t kind, arena_t *const arena, void *const instance_opts)
{
    assert(kind < ui->new_kind_id && "invalid kind id");
    ui_id_t inst_id = create_base(ui, arena, &(ui_base_opts_t){.arena = arena,});

    ui_base_t *base = get_base(ui, inst_id);
    ui_kind_t *_kind = &ui->kinds[kind];

    UNUSED(base);

    void *memory = _kind->impl.inst_alloc(arena);
    _kind->impl.inst_init(ui, memory, instance_opts, inst_id);

    (DISCARD) hm_insert(&(_kind->components), &inst_id, &memory);

    return inst_id;
}

ui_status_t ui_create_component(ui_t *const ui, const ui_id_t kind, arena_t *const arena, void *const opts, const ui_id_t id)
{
    assert(kind < ui->new_kind_id && "invalid kind id");

    ui_kind_t *_kind = &ui->kinds[kind];
    assert((!hm_get(_kind->components, &id)) && "Component was already registered!");

    void **component = 0;
    hm_status_t status = hm_reserve(&_kind->components, &id, component);
    assert(status == HM_SUCCESS);

    void *memory = _kind->impl.inst_alloc(arena);
    *component = memory;

    return _kind->impl.inst_init(ui, memory, opts, id);
}

ui_id_t ui_create_element(ui_t *const ui, ui_element_opts_t *const opts)
{
    return ui_create_instance_of_kind(ui, UI_KIND_ELEMENT, opts->arena, opts);
}


ui_id_t ui_create_container(ui_t *const ui, ui_container_opts_t *const opts)
{
    return ui_create_instance_of_kind(ui, UI_KIND_CONTAINER, opts->arena, opts);
}


ui_status_t ui_assign_to_container(ui_t *const ui, ui_id_t element_id,
                                   ui_id_t container_id, ui_id_t area_id)
{
    ui_element_t *element =  *(ui_element_t**) hm_get(ui->kinds[UI_KIND_ELEMENT].components, &element_id);
    if (!element)
    {
        return UI_ELEMENT_NOT_FOUND;
    }

    ui_container_t *container = *(ui_container_t**) hm_get(ui->kinds[UI_KIND_CONTAINER].components, &container_id);
    if (!container)
    {
        return UI_CONTAINER_NOT_FOUND;
    }

    /* TODO assign element to container */
    UNUSED(area_id);

    return UI_SUCCESS;
}


static void ui_hover(const mouse_event_t *const hover, void *const param)
{
    // ui_t *ui = param;
    UNUSED(param);
    S_LOG(LOGGER_DEBUG, "UI::hover, at %u, %u\n",
        hover->position.x, hover->position.y);
}


static void ui_press(const mouse_event_t *const press, void *const param)
{
    // ui_t *ui = param;
    UNUSED(param);
    S_LOG(LOGGER_DEBUG, "UI::press %d, at %u, %u\n",
        press->mouse_button, press->position.x, press->position.y);
}


static void ui_release(const mouse_event_t *const press, void *const param)
{
    // ui_t *ui = param;
    UNUSED(param);
    S_LOG(LOGGER_DEBUG, "UI::release %d, at %u, %u\n",
        press->mouse_button, press->position.x, press->position.y);
}


static void ui_drag_begin(const mouse_event_t *const begin,
        void *const param)
{
    UNUSED(param);
    S_LOG(LOGGER_DEBUG, "UI::drag %d begin, at %u, %u\n",
        begin->mouse_button, begin->position.x, begin->position.y);
}


static void ui_drag(const mouse_event_t *const begin, const mouse_event_t *const moved, void *const param)
{
    UNUSED(param);
    S_LOG(LOGGER_DEBUG, "UI::drag %d drag moving to %u, %u\n",
        begin->mouse_button, moved->position.x, moved->position.y);
}


static void ui_drag_end(const mouse_event_t *const begin,
        const mouse_event_t *const end, void *const param)
{
    UNUSED(param);
    S_LOG(LOGGER_DEBUG, "UI::drag %d from %u, %u to %u, %u\n",
        begin->mouse_button,
        begin->position.x, begin->position.y,
        end->position.x, end->position.y);
}


static void ui_scroll(const mouse_event_t *const scroll, void *const param)
{
    // ui_t *ui = param;

    UNUSED(param);
    S_LOG(LOGGER_DEBUG, "UI::scroll %d at %u, %u\n",
        scroll->mouse_button, scroll->position.x, scroll->position.y);
}


static void ui_keystroke(const keystroke_event_t *const event, void *const param)
{
    ui_t *ui = param;

    S_LOG(LOGGER_DEBUG, "UI::keystroke %x(%d)\n mod:%x\n", event->stroke, event->code, event->modifier);

    if (KEY_D == event->code && MOD_CTRL == event->modifier)
    {
        ui->exit_requested = true;
        return;
    }
}
