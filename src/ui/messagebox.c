#include <lvgl.h>

#include "ui.h"

bool is_mbox_open;

void messagebox_close(lv_timer_t * timer) {
    lv_obj_t * mbox = (lv_obj_t *)timer->user_data;
    
    if (mbox) {
        lv_msgbox_close(mbox);
        is_mbox_open = false;
    }
}

void create_messagebox(const char * title, const char * message) {
    lv_obj_t * mbox = lv_msgbox_create(telajogo);
    is_mbox_open = true;
    lv_msgbox_add_title(mbox,title);
    lv_msgbox_add_text(mbox,message);
    lv_obj_set_style_bg_color(mbox,lv_color_hex(0x141420),LV_PART_MAIN);
    lv_obj_set_style_border_width(mbox,2,LV_PART_MAIN);
    lv_obj_set_style_text_color(mbox,lv_color_hex(0xFFFFFF),LV_PART_MAIN);
    lv_obj_t * header = lv_msgbox_get_header(mbox);
    lv_obj_set_style_bg_color(header,lv_color_hex(0x101019),LV_PART_MAIN);
    lv_obj_set_style_text_color(header,lv_color_hex(0x00A4EF),LV_PART_MAIN);
    lv_timer_t * timer = lv_timer_create(messagebox_close,2000,mbox);
    lv_timer_set_repeat_count(timer,1);
}