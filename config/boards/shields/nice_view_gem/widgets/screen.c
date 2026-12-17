#include <inttypes.h>
#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

#include <zmk/battery.h>
#include <zmk/ble.h>
#include <zmk/display.h>
#include <zmk/endpoints.h>
#include <zmk/event_manager.h>
#include <zmk/events/activity_state_changed.h>
#include <zmk/events/battery_state_changed.h>
#include <zmk/events/ble_active_profile_changed.h>
#include <zmk/events/endpoint_changed.h>
#include <zmk/events/layer_state_changed.h>
#include <zmk/events/usb_conn_state_changed.h>
#include <zmk/keymap.h>
#include <zmk/split/central.h>
#include <zmk/usb.h>

#include "../assets/custom_fonts.h"
#include "screen.h"

LV_IMAGE_DECLARE(profiles);
LV_IMAGE_DECLARE(l_battery_100);
LV_IMAGE_DECLARE(l_battery_90);
LV_IMAGE_DECLARE(l_battery_75);
LV_IMAGE_DECLARE(l_battery_50);
LV_IMAGE_DECLARE(l_battery_25);
LV_IMAGE_DECLARE(l_battery_10);
LV_IMAGE_DECLARE(r_battery_100);
LV_IMAGE_DECLARE(r_battery_90);
LV_IMAGE_DECLARE(r_battery_75);
LV_IMAGE_DECLARE(r_battery_50);
LV_IMAGE_DECLARE(r_battery_25);
LV_IMAGE_DECLARE(r_battery_10);
LV_IMAGE_DECLARE(toucan_logo);
LV_IMAGE_DECLARE(sleep_icon);

struct battery_status_state {
    uint8_t level;
};

struct layer_status_state {
    uint8_t index;
};

struct output_status_state {
    struct zmk_endpoint_instance selected_endpoint;
    int active_profile_index;
};

static sys_slist_t widgets = SYS_SLIST_STATIC_INIT(&widgets);

static void style_fullscreen_container(lv_obj_t *obj) {
    lv_obj_set_size(obj, SCREEN_WIDTH, SCREEN_HEIGHT);
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(obj, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(obj, 0, 0);
    lv_obj_set_style_pad_all(obj, 0, 0);
    lv_obj_set_style_radius(obj, 0, 0);
}

static const lv_image_dsc_t *battery_icon_for_level(uint8_t level, bool right) {
    if (level > 90) {
        return right ? &r_battery_100 : &l_battery_100;
    } else if (level > 75) {
        return right ? &r_battery_90 : &l_battery_90;
    } else if (level > 50) {
        return right ? &r_battery_75 : &l_battery_75;
    } else if (level > 25) {
        return right ? &r_battery_50 : &l_battery_50;
    } else if (level > 10) {
        return right ? &r_battery_25 : &l_battery_25;
    } else if (level > 1) {
        return right ? &r_battery_10 : &l_battery_10;
    }
    return NULL;
}

static void update_battery_img(lv_obj_t *img, uint8_t level, bool right) {
    const lv_image_dsc_t *src = battery_icon_for_level(level, right);
    if (src != NULL) {
        lv_image_set_src(img, src);
        lv_obj_remove_flag(img, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_add_flag(img, LV_OBJ_FLAG_HIDDEN);
    }
}

/* Central (Left) battery */
static void battery_status_update_cb(struct battery_status_state state) {
    struct zmk_widget_screen *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) {
        update_battery_img(widget->l_batt_img, state.level, false);
    }
}

static struct battery_status_state battery_status_get_state(const zmk_event_t *eh) {
    const struct zmk_battery_state_changed *ev = as_zmk_battery_state_changed(eh);
    return (struct battery_status_state){
        .level = (ev != NULL) ? ev->state_of_charge : zmk_battery_state_of_charge(),
    };
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_battery_status, struct battery_status_state,
                            battery_status_update_cb, battery_status_get_state);
ZMK_SUBSCRIPTION(widget_battery_status, zmk_battery_state_changed);
#if IS_ENABLED(CONFIG_USB_DEVICE_STACK)
ZMK_SUBSCRIPTION(widget_battery_status, zmk_usb_conn_state_changed);
#endif

/* Peripheral (Right) battery */
static void battery_peripheral_status_update_cb(struct battery_status_state state) {
    uint8_t level = state.level;
    zmk_split_central_get_peripheral_battery_level(0, &level);

    struct zmk_widget_screen *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) {
        update_battery_img(widget->r_batt_img, level, true);
    }
}

static struct battery_status_state battery_peripheral_status_get_state(const zmk_event_t *eh) {
    const struct zmk_peripheral_battery_state_changed *ev =
        as_zmk_peripheral_battery_state_changed(eh);
    uint8_t level = 0;
    if (ev != NULL) {
        level = ev->state_of_charge;
    } else {
        zmk_split_central_get_peripheral_battery_level(0, &level);
    }
    return (struct battery_status_state){
        .level = level,
    };
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_battery_peripheral_status, struct battery_status_state,
                            battery_peripheral_status_update_cb,
                            battery_peripheral_status_get_state);
ZMK_SUBSCRIPTION(widget_battery_peripheral_status, zmk_peripheral_battery_state_changed);

/* Layer status */
static void layer_status_update_cb(struct layer_status_state state) {
    char fallback[16];
    const char *name = zmk_keymap_layer_name(zmk_keymap_layer_index_to_id(state.index));
    if (name == NULL || name[0] == '\0') {
        snprintf(fallback, sizeof(fallback), "L#%" PRIu8, state.index);
        name = fallback;
    }

    struct zmk_widget_screen *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) {
        lv_label_set_text(widget->layer_label, name);
    }
}

static struct layer_status_state layer_status_get_state(const zmk_event_t *eh) {
    return (struct layer_status_state){
        .index = zmk_keymap_highest_layer_active(),
    };
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_layer_status, struct layer_status_state,
                            layer_status_update_cb, layer_status_get_state);
ZMK_SUBSCRIPTION(widget_layer_status, zmk_layer_state_changed);

/* Output & BLE profile status */
static void output_status_update_cb(struct output_status_state state) {
    const char *transport_text = "NULL";
    switch (state.selected_endpoint.transport) {
    case ZMK_TRANSPORT_USB:
        transport_text = "USB";
        break;
    case ZMK_TRANSPORT_BLE:
        transport_text = "BLE";
        break;
    default:
        break;
    }

    int profile_idx = state.active_profile_index;
    if (profile_idx < 0) {
        profile_idx = 0;
    } else if (profile_idx > 4) {
        profile_idx = 4;
    }

    struct zmk_widget_screen *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) {
        lv_label_set_text(widget->output_label, transport_text);
        lv_obj_set_pos(widget->active_profile_box, 85 + (profile_idx * 10), 143);
    }
}

static struct output_status_state output_status_get_state(const zmk_event_t *eh) {
    return (struct output_status_state){
        .selected_endpoint = zmk_endpoint_get_selected(),
        .active_profile_index = zmk_ble_active_profile_index(),
    };
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_output_status, struct output_status_state,
                            output_status_update_cb, output_status_get_state);
ZMK_SUBSCRIPTION(widget_output_status, zmk_endpoint_changed);
#if IS_ENABLED(CONFIG_USB_DEVICE_STACK)
ZMK_SUBSCRIPTION(widget_output_status, zmk_usb_conn_state_changed);
#endif
#if defined(CONFIG_ZMK_BLE)
ZMK_SUBSCRIPTION(widget_output_status, zmk_ble_active_profile_changed);
#endif

/* Activity state handling for sleep screen */
static void set_sleep_visible(bool sleep) {
    struct zmk_widget_screen *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) {
        if (sleep) {
            lv_obj_add_flag(widget->active_view, LV_OBJ_FLAG_HIDDEN);
            lv_obj_remove_flag(widget->sleep_view, LV_OBJ_FLAG_HIDDEN);
        } else {
            lv_obj_add_flag(widget->sleep_view, LV_OBJ_FLAG_HIDDEN);
            lv_obj_remove_flag(widget->active_view, LV_OBJ_FLAG_HIDDEN);
        }
    }
}

static int display_activity_event_handler(const zmk_event_t *eh) {
    const struct zmk_activity_state_changed *ev = as_zmk_activity_state_changed(eh);
    if (ev == NULL) {
        return -ENOTSUP;
    }

    switch (ev->state) {
    case ZMK_ACTIVITY_ACTIVE:
        set_sleep_visible(false);
        break;
    case ZMK_ACTIVITY_SLEEP:
        set_sleep_visible(true);
        lv_timer_handler();
        lv_refr_now(NULL);
        break;
    default:
        break;
    }
    return 0;
}

ZMK_LISTENER(nice_view_gem_display, display_activity_event_handler);
ZMK_SUBSCRIPTION(nice_view_gem_display, zmk_activity_state_changed);

/* Initialization */
int zmk_widget_screen_init(struct zmk_widget_screen *widget, lv_obj_t *parent) {
    widget->obj = lv_obj_create(parent);
    style_fullscreen_container(widget->obj);

    /* Active status screen */
    widget->active_view = lv_obj_create(widget->obj);
    style_fullscreen_container(widget->active_view);

    widget->l_batt_img = lv_image_create(widget->active_view);
    lv_obj_set_pos(widget->l_batt_img, 8, 10);
    lv_obj_add_flag(widget->l_batt_img, LV_OBJ_FLAG_HIDDEN);

    widget->r_batt_img = lv_image_create(widget->active_view);
    lv_obj_set_pos(widget->r_batt_img, 80, 10);
    lv_obj_add_flag(widget->r_batt_img, LV_OBJ_FLAG_HIDDEN);

    lv_obj_t *logo = lv_image_create(widget->active_view);
    lv_image_set_src(logo, &toucan_logo);
    lv_obj_set_pos(logo, (SCREEN_WIDTH - toucan_logo.header.w) / 2, 40);

    widget->layer_label = lv_label_create(widget->active_view);
    lv_obj_set_pos(widget->layer_label, 0, 100);
    lv_obj_set_width(widget->layer_label, SCREEN_WIDTH);
    lv_obj_set_style_text_font(widget->layer_label, &quinquefive_18, 0);
    lv_obj_set_style_text_color(widget->layer_label, lv_color_white(), 0);
    lv_obj_set_style_text_align(widget->layer_label, LV_TEXT_ALIGN_CENTER, 0);
    lv_label_set_text(widget->layer_label, "BASE");

    widget->output_label = lv_label_create(widget->active_view);
    lv_obj_set_pos(widget->output_label, 12, 140);
    lv_obj_set_style_text_font(widget->output_label, &quinquefive_8, 0);
    lv_obj_set_style_text_color(widget->output_label, lv_color_white(), 0);
    lv_label_set_text(widget->output_label, "BLE");

    lv_obj_t *profiles_img = lv_image_create(widget->active_view);
    lv_image_set_src(profiles_img, &profiles);
    lv_obj_set_pos(profiles_img, 85, 143);

    widget->active_profile_box = lv_obj_create(widget->active_view);
    lv_obj_set_size(widget->active_profile_box, 8, 8);
    lv_obj_set_pos(widget->active_profile_box, 85, 143);
    lv_obj_remove_flag(widget->active_profile_box, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(widget->active_profile_box, lv_color_white(), 0);
    lv_obj_set_style_bg_opa(widget->active_profile_box, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(widget->active_profile_box, 0, 0);
    lv_obj_set_style_radius(widget->active_profile_box, 0, 0);

    /* Sleep screen */
    widget->sleep_view = lv_obj_create(widget->obj);
    style_fullscreen_container(widget->sleep_view);
    lv_obj_add_flag(widget->sleep_view, LV_OBJ_FLAG_HIDDEN);

    lv_obj_t *sleep_img = lv_image_create(widget->sleep_view);
    lv_image_set_src(sleep_img, &sleep_icon);
    lv_obj_set_pos(sleep_img, 24, 32);

    lv_obj_t *sleep_label = lv_label_create(widget->sleep_view);
    lv_obj_set_pos(sleep_label, 12, 140);
    lv_obj_set_style_text_font(sleep_label, &quinquefive_8, 0);
    lv_obj_set_style_text_color(sleep_label, lv_color_white(), 0);
    lv_label_set_text(sleep_label, "SLEEP");

    sys_slist_append(&widgets, &widget->node);
    widget_battery_status_init();
    widget_battery_peripheral_status_init();
    widget_layer_status_init();
    widget_output_status_init();

    return 0;
}

lv_obj_t *zmk_widget_screen_obj(struct zmk_widget_screen *widget) { return widget->obj; }
