#include <lvgl.h>
#include "styles.h"

lv_style_t cellstyle;
lv_style_t labelstyles;

void init_game_styles()
{
    lv_style_init(&cellstyle);
    lv_style_set_bg_color(&cellstyle, lv_color_hex(0x141420));
    lv_style_set_bg_opa(&cellstyle, LV_OPA_COVER);
    lv_style_set_border_side(&cellstyle, LV_BORDER_SIDE_FULL);
    lv_style_set_border_width(&cellstyle, 2);
    lv_style_set_border_color(&cellstyle, lv_color_hex(0xF5F5F5));
    lv_style_set_text_font(&cellstyle, &lv_font_montserrat_28);
    lv_style_set_text_color(&cellstyle, lv_color_hex(0xF5F5F5));
    lv_style_set_text_align(&cellstyle, LV_TEXT_ALIGN_CENTER);

    lv_style_init(&labelstyles);
    lv_style_set_border_width(&labelstyles,1);
    lv_style_set_border_color(&labelstyles,lv_color_hex(0x999999));
    lv_style_set_radius(&labelstyles,5);
    lv_style_set_text_font(&labelstyles, &lv_font_montserrat_16);
    lv_style_set_text_color(&labelstyles,lv_color_hex(0xF5F5F5));
    lv_style_set_bg_color(&labelstyles,lv_color_hex(0x003D82));
    lv_style_set_text_align(&labelstyles,LV_TEXT_ALIGN_CENTER);
    lv_style_set_bg_opa(&labelstyles,LV_OPA_COVER);
    lv_style_set_pad_all(&labelstyles,5);

    lv_style_set_width(&labelstyles,70);
    lv_style_set_height(&labelstyles,30);
}
