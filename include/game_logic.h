#include <lvgl.h>

#ifndef GAME_LOGIC_H 
#define GAME_LOGIC_H 

bool checkWinner(char player, char board[3][3]);
void clearTable(lv_obj_t *table,char board[3][3]);
void makeMove(char board[3][3], char ai, char player, lv_obj_t *table);

#endif

