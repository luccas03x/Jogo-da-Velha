#include <lvgl.h>
#include <string.h>

void init_random()
{
}

bool checkWinner(char player, char board[3][3])
{
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
        {
            return true;
        }
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
        {
            return true;
        }
    }

    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
    {
        return true;
    }
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
    {
        return true;
    }
    return false;
}

void clearTable(lv_obj_t *table, char board[3][3])
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            board[i][j] = ' ';
            lv_table_set_cell_value(table, i, j, "");
        }
    }
}

bool isBoardFull(char board[3][3])
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == ' ')
                return false;
        }
    }
    return true;
}

int minimax(char board[3][3], char ai, char player, bool is_ai_turn, int depth)
{
    if (checkWinner(ai, board))
        return 10;
    if (checkWinner(player, board))
        return -10;
    if (isBoardFull(board))
        return 0; // draw

    int best = is_ai_turn ? -1000 : 1000;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == ' ')
            {
                board[i][j] = is_ai_turn ? ai : player;
                int score = minimax(board, ai, player, !is_ai_turn, depth + 1);
                board[i][j] = ' ';
                best = is_ai_turn ? (score > best ? score : best)
                                  : (score < best ? score : best);
            }
    return best;
}

int ai_get_move(char board[3][3], char ai, char player)
{
    int best_score = -1000;
    int best_index = -1;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == ' ')
            {
                board[i][j] = ai;
                int score = minimax(board, ai, player, false, 0);
                board[i][j] = ' ';
                if (score > best_score)
                {
                    best_score = score;
                    best_index = i * 3 + j;
                }
            }
    return best_index;
}

void makeMove(char board[3][3], char ai, char player, lv_obj_t *table)
{
    int move = ai_get_move(board, ai, player);
    int ai_row = move / 3;
    int ai_col = move % 3;
    board[ai_row][ai_col] = ai;
    lv_table_set_cell_value_fmt(table, ai_row, ai_col, "%c", ai);
}