#include <lvgl.h>
#include "styles.h"

lv_style_t buttom_style;
lv_style_t option_style;
lv_style_t checked_style;

void init_button_style() {
    lv_style_init(&buttom_style);
    lv_style_set_bg_color(&buttom_style,lv_color_hex(0xC41E32));
    lv_style_set_shadow_width(&buttom_style, 6);
    lv_style_set_shadow_color(&buttom_style, lv_color_hex(0xC41E3A));
    lv_style_set_size(&buttom_style,240,50);
    lv_style_set_pad_all(&buttom_style,12);

    lv_style_init(&option_style);
    lv_style_set_bg_opa(&option_style,LV_OPA_0);
    lv_style_set_border_width(&option_style,2);
    lv_style_set_border_color(&option_style,lv_color_hex(0xF5F5F5));
    lv_style_set_shadow_width(&option_style,0);

    lv_style_init(&checked_style);
    lv_style_set_bg_opa(&checked_style,LV_OPA_0);
    lv_style_set_border_width(&checked_style,2);
    lv_style_set_border_color(&checked_style,lv_color_hex(0x00AE4F));
    lv_style_set_shadow_width(&checked_style,0);
    lv_style_set_text_color(&checked_style,lv_color_hex(0x00AE4F));
}