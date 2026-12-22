#include <lvgl.h>
#include "game_logic.h"
#include "ui.h"
#include <string.h>
#include "styles.h"
#include <stdbool.h>

typedef struct
{
    int score;
    char symbol;
    bool is_ai;
    const char *name;
} Player;

char board[3][3];
int plays;
char title[10];

Player player1;
Player player2;
Player current_player;

lv_obj_t *telajogo;
lv_obj_t *table;
lv_obj_t *player1_label;
lv_obj_t *player2_label;
lv_obj_t *player1turn;
lv_obj_t *player2turn;

lv_timer_t *ai_timer;

void checkWhoWins()
{
    if (checkWinner(player1.symbol, board) && plays >= 5)
    {
        lv_snprintf(title, sizeof(title), "%c Venceu", player1.symbol);
        create_messagebox(title, "Jogador 1 Pontuou");
        player1.score++;
        plays = 0;
        lv_label_set_text_fmt(player1_label, "%s: %d", player1.name, player1.score);
        clearTable(table, board);
        if (player2.is_ai)
        {
            lv_timer_reset(ai_timer);
        }
    }
    else if (checkWinner(player2.symbol, board) && plays >= 5)
    {
        lv_snprintf(title, sizeof(title), "%c Venceu", player2.symbol);
        create_messagebox(title, "Jogador 2 Pontuou");
        player2.score++;
        plays = 0;
        lv_label_set_text_fmt(player2_label, "%s : %d", player2.name, player2.score);
        clearTable(table, board);
        if (player2.is_ai)
        {
            lv_timer_reset(ai_timer);
        }
    }

    else if (plays == 9)
    {
        clearTable(table, board);
        create_messagebox("EMPATE", "Ninguem Pontuou");
        plays = 0;
        if (player2.is_ai)
        {
            lv_timer_reset(ai_timer);
        }
    }
}

void turn_labels_change()
{
    if (current_player.symbol == player1.symbol)
    {
        lv_obj_set_style_text_color(player1turn, lv_color_hex(0x00A4EF), LV_PART_MAIN);
        lv_obj_set_style_text_color(player2turn, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    }
    else
    {
        lv_obj_set_style_text_color(player1turn, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
        lv_obj_set_style_text_color(player2turn, lv_color_hex(0x00A4EF), LV_PART_MAIN);
    }
}

void ai_move_timer(lv_timer_t *timer)
{
    if (current_player.is_ai && !is_mbox_open)
    {
        makeMove(board, player2.symbol, player1.symbol, table);
        current_player = (current_player.symbol == player1.symbol) ? player2 : player1;
        plays++;
        turn_labels_change();
        checkWhoWins();
    }
}
void setup_players(char player1_symbol, char player2_symbol, bool is_ai)
{

    player1.symbol = player1_symbol;
    player2.symbol = player2_symbol;
    player1.score = 0;
    player2.score = 0;

    if (is_ai)
    {
        player1.name = "J";
        player2.name = "IA";
        player2.is_ai = is_ai;
        ai_timer = lv_timer_create(ai_move_timer, 1000, NULL);
    }
    else
    {

        player1.name = "J1";
        player2.name = "J2";
        player2.is_ai = is_ai;
    }

    current_player = (player1.symbol == 'X') ? player1 : player2;
}

static void change_event_cb(lv_event_t *e)
{

    lv_obj_t *obj = lv_event_get_target_obj(e);
    lv_event_code_t code = lv_event_get_code(e);

    uint32_t row;
    uint32_t col;
    lv_table_get_selected_cell(obj, &row, &col);

    if (is_mbox_open)
        return;

    if (code == LV_EVENT_VALUE_CHANGED)
    {
        if (!current_player.is_ai)
        {
            if (strcmp(lv_table_get_cell_value(obj, row, col), "") == 0)
            {
                lv_table_set_cell_value_fmt(obj, row, col, "%c", current_player.symbol);
                board[row][col] = current_player.symbol;
                current_player = (current_player.symbol == player1.symbol) ? player2 : player1;
                plays++;
                turn_labels_change();
            }
            if (player2.is_ai)
            {
                lv_timer_reset(ai_timer);
            }
            checkWhoWins();
        }
    }
}

static void back_to_menu_event(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);

    if (code == LV_EVENT_CLICKED && !is_mbox_open)
    {
        clearTable(table, board);
        lv_obj_delete(telajogo);
        create_menu_screen();
        plays = 0;
        if (ai_timer != NULL) {
            lv_timer_delete(ai_timer);
            ai_timer = NULL;
        }
    }
}

void create_game_screen(void)
{

    memset(board, ' ', sizeof(board));
    telajogo = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(telajogo, lv_color_hex(0x141420), LV_PART_MAIN);
    lv_screen_load(telajogo);

    init_game_styles();

    table = lv_table_create(telajogo);
    player1_label = lv_label_create(telajogo);
    player2_label = lv_label_create(telajogo);
    player1turn = lv_label_create(telajogo);
    player2turn = lv_label_create(telajogo);
    lv_obj_t *buttonback = lv_button_create(telajogo);
    lv_obj_t *labelbuttonback = lv_label_create(buttonback);

    lv_table_set_row_count(table, 3);
    lv_table_set_column_count(table, 3);
    lv_table_set_column_width(table, 0, 105);
    lv_table_set_column_width(table, 1, 105);
    lv_table_set_column_width(table, 2, 105);

    lv_obj_align(table, LV_ALIGN_CENTER, 0, -35);
    lv_obj_add_style(table, &cellstyle, LV_PART_ITEMS);
    lv_obj_add_event_cb(table, change_event_cb, LV_EVENT_VALUE_CHANGED, NULL);

    lv_label_set_text_fmt(player1_label, "%s : 0", player1.name);
    lv_obj_align_to(player1_label, table, LV_ALIGN_BOTTOM_LEFT, 0, 25);
    lv_obj_add_style(player1_label, &labelstyles, LV_PART_MAIN);

    lv_label_set_text_fmt(player2_label, "%s : 0", player2.name);
    lv_obj_align_to(player2_label, table, LV_ALIGN_BOTTOM_RIGHT, -35, 25);
    lv_obj_add_style(player2_label, &labelstyles, LV_PART_MAIN);
    lv_obj_set_style_bg_color(player2_label, lv_color_hex(0xC41E32), LV_PART_MAIN);

    lv_label_set_text(labelbuttonback, LV_SYMBOL_HOME);
    lv_obj_align_to(buttonback, table, LV_ALIGN_CENTER, 0, 120);
    lv_obj_add_event_cb(buttonback, back_to_menu_event, LV_EVENT_CLICKED, NULL);

    lv_label_set_text_fmt(player1turn, "%c", player1.symbol);
    lv_obj_align_to(player1turn, player1_label, LV_ALIGN_BOTTOM_MID, 0, 30);

    lv_label_set_text_fmt(player2turn, "%c", player2.symbol);
    lv_obj_align_to(player2turn, player2_label, LV_ALIGN_BOTTOM_MID, 0, 30);

    turn_labels_change();
}