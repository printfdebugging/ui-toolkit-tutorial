#include "button.h"
#include "element.h"
#include "label.h"
#include "panel.h"
#include "platform.h"
#include "stb_ds.h"

#include <stdio.h>
#include <string.h>
#include <stdint.h>

struct panel *container;

#define PROPERTY_KEY_MAX_SIZE (14)
#define OBJECT_COUNTER        (1)
#define PROPERTY_U32          (1)

struct react_data {
    const char *key;
    union {
        struct {
            const char *prefix;
        } u32_display;
        struct {
            uint32_t minimum, maximum;
            int32_t click_delta;
        } u32_button;
    };
};

struct property {
    uint8_t type;
    char key[PROPERTY_KEY_MAX_SIZE + 1];
    union {
        uint32_t u32;
    };
};

struct object {
    int type;
    struct property *properties;
};

struct {
    uint64_t key;
    struct object value;
} *objects;

uint64_t allocator_object_id;
uint64_t selected_object_id;

struct button *react_u32_button_create(
    struct element *parent,
    int flags,
    const char *key,
    const char *label,
    uint32_t minimum,
    uint32_t maximum,
    int32_t click_delta
);

struct label *react_u32_display_create(
    struct element *parent,
    int flags,
    const char *key,
    const char *prefix
);

int react_u32_button_message(struct element *element, enum message message, int di, void *dp);
int react_u32_display_message(struct element *element, enum message message, int di, void *dp);

struct property object_read_any(struct object *object, const char *key);
uint32_t object_read_u32(struct object *object, const char *key, uint32_t default_value);
struct object *selected_object();

void property_free(struct property property);
void object_free(struct object object);
void document_free();

int button_disabled_message(struct element *element, enum message message, int di, void *dp) {
    if (message == MESSAGE_BUTTON_GET_COLOR) {
        *(uint32_t *) dp = 0xCCCCCC;
    }
    return 0;
}

void populate();

int main() {
    platform_initialize();
    struct window *window = window_create("OpenGL", 400, 120);

    /* create an object for the counter element */
    struct object object_counter = { 0 };
    object_counter.type = OBJECT_COUNTER;

    /* add a count property to the counter object */
    struct property property_count = { 0 };
    property_count.type = PROPERTY_U32;
    strcpy(property_count.key, "count");
    property_count.u32 = 2;
    arrput(object_counter.properties, property_count);

    /* put the object in the objects */
    allocator_object_id++;
    hmput(objects, allocator_object_id, object_counter);
    selected_object_id = allocator_object_id;

    struct panel *panel = panel_create(&window->element, PANEL_GREY);
    panel->border = rectangle_make(10, 10, 10, 10);
    panel->gap = 15;

    container = panel_create(&panel->element, ELEMENT_H_FILL | ELEMENT_V_FILL);
    populate();

    int result = message_loop();
    document_free();
    return result;
}

void populate() {
    for (uintptr_t i = 0; i < container->element.child_count; ++i)
        element_destroy(container->element.children[i]);

    struct object *object = selected_object();
    if (object->type == OBJECT_COUNTER) {
        struct panel *row = panel_create(&container->element, PANEL_HORIZONTAL | ELEMENT_H_FILL);
        react_u32_button_create(&row->element, 0, "count", "-", 0, 10, -1);
        react_u32_display_create(&row->element, ELEMENT_H_FILL | LABEL_CENTER, "count", "Count: ");
        react_u32_button_create(&row->element, 0, "count", "+", 0, 10, 1);
    } else {
    }

    element_message(&container->element, MESSAGE_LAYOUT, 0, 0);
    element_repaint(&container->element, NULL);
}

struct property object_read_any(struct object *object, const char *key) {
    for (int i = 0; i < arrlen(object->properties); ++i) {
        if (0 == strcmp(object->properties[i].key, key)) {
            return object->properties[i];
        }
    }

    struct property empty = { 0 };
    return empty;
}

uint32_t object_read_u32(struct object *object, const char *key, uint32_t default_value) {
    struct property property = object_read_any(object, key);
    return property.type == PROPERTY_U32 ? property.u32 : default_value;
}

struct object *selected_object() {
    return &hmgetp(objects, selected_object_id)->value;
}

void property_free(struct property property) {
    /* todo: */
}

void object_free(struct object object) {
    for (int i = 0; i < arrlen(object.properties); ++i) {
        property_free(object.properties[i]);
    }
    arrfree(object.properties);
}

void document_free() {
    for (int i = 0; i < hmlen(objects); ++i) {
        object_free(objects[i].value);
    }
    hmfree(objects);
}

struct button *react_u32_button_create(
    struct element *parent,
    int flags,
    const char *key,
    const char *label,
    uint32_t minimum,
    uint32_t maximum,
    int32_t click_delta
) {
    /* save the button data */
    struct react_data *data = (struct react_data *) calloc(1, sizeof(struct react_data));
    data->key = key;
    data->u32_button.minimum = minimum;
    data->u32_button.maximum = maximum;
    data->u32_button.click_delta = click_delta;

    struct button *button = button_create(parent, flags, label, -1);
    button->element.user_message_handler = react_u32_button_message;
    button->element.context = data;
    return button;
}

struct label *react_u32_display_create(struct element *parent, int flags, const char *key, const char *prefix) {
    /* save the label data */
    struct react_data *data = (struct react_data *) calloc(1, sizeof(struct react_data));
    data->key = key;
    data->u32_display.prefix = prefix;

    char buffer[64];
    snprintf(buffer, sizeof(buffer), "%s%d", prefix, object_read_u32(selected_object(), key, 0));
    struct label *label = label_create(parent, flags, buffer, -1);
    label->element.user_message_handler = react_u32_display_message;
    label->element.context = data;
    return label;
}

int react_u32_display_message(struct element *element, enum message message, int di, void *dp) {
    struct react_data *data = (struct react_data *) element->context;
    if (message == MESSAGE_DESTROY) {
        free(data);
    }

    return 0;
}

int react_u32_button_message(struct element *element, enum message message, int di, void *dp) {
    struct react_data *data = (struct react_data *) element->context;
    if (message == MESSAGE_DESTROY) {
        free(data);
    } else if (message == MESSAGE_BUTTON_GET_COLOR) {
        int64_t result = data->u32_button.click_delta + object_read_u32(selected_object(), data->key, 0);
        if (result < data->u32_button.minimum || result > data->u32_button.maximum) {
            *(uint32_t *) dp = 0xCCCCCC;
        }
    }
    return 0;
}
