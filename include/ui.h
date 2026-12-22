#include <lvgl.h>

#ifndef UI_H 
#define UI_H  

#ifdef __cplusplus
extern "C" {
#endif

extern lv_obj_t * telajogo;

extern lv_obj_t * telamenu;

extern bool is_mbox_open;

void create_game_screen(void);

void create_menu_screen(void);

void create_messagebox(const char * title, const char * message);

void setup_players(char player1, char player2, bool is_ai);

#ifdef __cplusplus
}
#endif

#endif