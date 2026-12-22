#include <lvgl.h>
#include "ui.h"
#include "styles.h"

lv_obj_t *telamenu;
lv_obj_t *botaoX;
lv_obj_t *botaoO;

char player1_symbol = 'X';
char player2_symbol = 'O';

static void change_button_state()
{
    if (player1_symbol == 'X')
    {

        lv_obj_clear_state(botaoO, LV_STATE_CHECKED);
        lv_obj_add_state(botaoX, LV_STATE_CHECKED);
    }
    else
    {

        lv_obj_clear_state(botaoX, LV_STATE_CHECKED);
        lv_obj_add_state(botaoO, LV_STATE_CHECKED);
    }
}

static void pvp_mode(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);

    if (code == LV_EVENT_CLICKED)
    {
        lv_obj_delete(telamenu);
        setup_players(player1_symbol, player2_symbol, false);
        create_game_screen();
    }
}
static void ai_mode(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);

    if (code == LV_EVENT_CLICKED)
    {
        lv_obj_delete(telamenu);
        setup_players(player1_symbol, player2_symbol, true);
        create_game_screen();
    }
}

static void state_check_event(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);

    if (code == LV_EVENT_CLICKED)
    {
        if (lv_obj_has_state(botaoX, LV_EVENT_CLICKED))
        {
            player1_symbol = 'X';
            player2_symbol = 'O';
            change_button_state();
        }
        else if (lv_obj_has_state(botaoO, LV_EVENT_CLICKED))
        {
            player1_symbol = 'O';
            player2_symbol = 'X';
            change_button_state();
        }
    }
}

void create_menu_screen(void)
{
    telamenu = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(telamenu, lv_color_hex(0x141420), LV_PART_MAIN);

    init_button_style();

    lv_screen_load(telamenu);
    lv_obj_t *botaojogar = lv_button_create(telamenu);
    lv_obj_t *botaoia = lv_button_create(telamenu);
    lv_obj_t *labelia = lv_label_create(botaoia);
    lv_obj_t *labeljogar = lv_label_create(botaojogar);
    lv_obj_t *labelmenu = lv_label_create(telamenu);
    botaoX = lv_button_create(telamenu);
    botaoO = lv_button_create(telamenu);
    lv_obj_t *labelbotaoX = lv_label_create(botaoX);
    lv_obj_t *labelbotaoO = lv_label_create(botaoO);

    lv_label_set_text(labeljogar, "Jogador vs Jogador");
    lv_obj_center(labeljogar);
    lv_obj_align(botaojogar, LV_ALIGN_CENTER, 0, -30);
    lv_obj_add_style(botaojogar, &buttom_style, LV_PART_MAIN);
    lv_obj_set_style_text_font(labeljogar, &lv_font_montserrat_16, 0);

    lv_label_set_text(labelmenu, "JOGO DA VELHA");
    lv_obj_set_style_text_color(labelmenu, lv_color_hex(0xF5F5F5), LV_PART_MAIN);
    lv_obj_set_style_text_font(labelmenu, &lv_font_montserrat_32, 0);
    lv_obj_align_to(labelmenu, botaojogar, LV_ALIGN_OUT_TOP_MID, 0, -20);

    lv_obj_center(labelia);
    lv_label_set_text(labelia, "Jogador vs IA");
    lv_obj_add_style(botaoia, &buttom_style, LV_PART_MAIN);
    lv_obj_set_style_bg_color(botaoia, lv_color_hex(0x003D82), LV_PART_MAIN);
    lv_obj_set_style_shadow_color(botaoia, lv_color_hex(0x003D82), LV_PART_MAIN);
    lv_obj_set_style_text_font(labelia, &lv_font_montserrat_16, 0);
    lv_obj_align_to(botaoia, botaojogar, LV_ALIGN_OUT_BOTTOM_MID, 0, 10);
    lv_obj_add_event_cb(botaojogar, pvp_mode, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(botaoia, ai_mode, LV_EVENT_CLICKED, NULL);

    lv_label_set_text(labelbotaoX, "X");
    lv_label_set_text(labelbotaoO, "O");
    lv_obj_center(labelbotaoO);
    lv_obj_center(labelbotaoX);
    lv_obj_align_to(botaoX, botaoia, LV_ALIGN_BOTTOM_LEFT, -10, 50);
    lv_obj_align_to(botaoO, botaoia, LV_ALIGN_BOTTOM_RIGHT, -52, 50);
    lv_obj_set_size(botaoX, 100, 50);
    lv_obj_set_size(botaoO, 100, 50);
    lv_obj_add_flag(botaoX, LV_OBJ_FLAG_CHECKABLE);
    lv_obj_add_flag(botaoO, LV_OBJ_FLAG_CHECKABLE);
    lv_obj_add_style(botaoX, &option_style, LV_PART_MAIN);
    lv_obj_add_style(botaoO, &option_style, LV_PART_MAIN);
    lv_obj_add_style(botaoX, &checked_style, LV_STATE_CHECKED);
    lv_obj_add_style(botaoO, &checked_style, LV_STATE_CHECKED);
    lv_obj_add_event_cb(botaoO, state_check_event, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(botaoX, state_check_event, LV_EVENT_ALL, NULL);

    change_button_state();
}