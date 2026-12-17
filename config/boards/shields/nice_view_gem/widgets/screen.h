#pragma once

#include <lvgl.h>
#include <zephyr/kernel.h>
#include <zmk/endpoints.h>

#define SCREEN_WIDTH 144
#define SCREEN_HEIGHT 168

struct zmk_widget_screen {
    sys_snode_t node;
    lv_obj_t *obj;
    lv_obj_t *active_view;
    lv_obj_t *sleep_view;
    lv_obj_t *l_batt_img;
    lv_obj_t *r_batt_img;
    lv_obj_t *layer_label;
    lv_obj_t *output_label;
    lv_obj_t *active_profile_box;
};

int zmk_widget_screen_init(struct zmk_widget_screen *widget, lv_obj_t *parent);
lv_obj_t *zmk_widget_screen_obj(struct zmk_widget_screen *widget);
