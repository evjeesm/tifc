#include "app.h"
#include "tifc.h"
#include "test_element.h"

typedef struct example_app
{
    arena_t arena;
    const char *title;
}
example_app_t;


/* lets link client app statically,
 * I will use global symbol for user data */
void *app_get_data(void)
{
    static example_app_t data;
    return &data;
}


void app_init(void *app, tifc_t *tifc)
{
    S_LOG(LOGGER_DEBUG, "example_app::app_init()\n");
    example_app_t * const _app = app;

    _app->title = "Hello Tifc App!\n";
    _app->arena = DEFAULT_ARENA;

    /* here goes ui setup code */
    test_element_opts_t *const opts = & (test_element_opts_t) {
        .element_opts = {
            .impl = test_element_get_impl(),
            .arena =  &_app->arena,
        },
        .payload = (test_element_payload_t) { .text = _app->title, .text_size = 16 }
    };

    // // create new type of elements
    // ui_id_t test_element_kind = ui_create_kind(ui, &(ui_kind_opts_t) {
    //     .instance_size = sizeof(ui_element_t*),
    //     .impl = ui_element_kind_impl }
    // );

    S_LOG(LOGGER_DEBUG, "  before ui_create_element \n");

    ui_id_t element = ui_create_element(&tifc->ui, (ui_element_opts_t *const)opts);
    UNUSED(element);
}


void app_deinit(void *app, tifc_t *tifc)
{
    S_LOG(LOGGER_DEBUG, "example_app::app_deinit()\n");
    UNUSED(app, tifc);
}
