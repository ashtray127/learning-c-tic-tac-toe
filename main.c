#include <stdio.h>
#include <stdlib.h>

#define ANSI_ESCAPE "\x1B"
#define CLEAR_SCREEN ANSI_ESCAPE"[2J"
#define SELECTED_TEXT ANSI_ESCAPE"[1;31m"
#define DEFAULT_TEXT ANSI_ESCAPE"[1;39m"

#define BOARD_SIDE_LENGTH 3


char board[BOARD_SIDE_LENGTH][BOARD_SIDE_LENGTH];

int selected_row = 0;
int selected_col = 0;

int current_turn = 1;

const char PLAYER_1_CHAR = 'X';
const char PLAYER_2_CHAR = 'O'; 


void determine_win_streak(int *current_streak, char board_space) 
{
    if (*current_streak == 0 && board_space == PLAYER_1_CHAR)
        *current_streak = 1;
    else if (*current_streak == 0 && board_space == PLAYER_2_CHAR)
        *current_streak = 2;
    else if (*current_streak == 0 && board_space == ' ') 
        *current_streak = 0;
    else if (*current_streak == 1 && board_space != PLAYER_1_CHAR) 
        *current_streak = 0;
    else if (*current_streak == 2 && board_space != PLAYER_2_CHAR) 
        *current_streak = 0;
} 

int check_win()
{
    // Check wins across rows
    for (int row = 0; row < BOARD_SIDE_LENGTH; row++) {
        int current_streak = 0;

        for (int col = 0; col < BOARD_SIDE_LENGTH; col++) {
            determine_win_streak(&current_streak, board[row][col]);

            if (current_streak == 0)
                break;
        }

        if (current_streak)
            return current_streak;
    }

    // Check wins across cols
    for (int col = 0; col < BOARD_SIDE_LENGTH; col++) {
        int current_streak = 0;

        for (int row = 0; row < BOARD_SIDE_LENGTH; row++) {
            determine_win_streak(&current_streak, board[row][col]);

            if (current_streak == 0)
                break;
        }

        if (current_streak)
            return current_streak;
    }

    // Check diagonals
    int current_streak_ltr = 0;
    for (int loc = 0; loc < BOARD_SIDE_LENGTH; loc++) {
        determine_win_streak(&current_streak_ltr, board[loc][loc]);
        if (current_streak_ltr == 0)
            break;
    }
    if (current_streak_ltr)
        return current_streak_ltr;
    
    int current_streak_rtl = 0;
    for (int loc = 0; loc < BOARD_SIDE_LENGTH; loc++) {
        determine_win_streak(&current_streak_rtl, board[loc][BOARD_SIDE_LENGTH-loc-1]);
        if (current_streak_rtl == 0)
            break;
    }
    if (current_streak_rtl)
        return current_streak_rtl;

    return 0;
}

void print_board()
{
    system("clear");

    for (int row = 0; row < BOARD_SIDE_LENGTH; row++) {

        for (int col = 0; col < BOARD_SIDE_LENGTH; col++) {

            if (row == selected_row && col == selected_col) 
                printf(SELECTED_TEXT);
            else
                printf(DEFAULT_TEXT);

            printf(" %c ", board[row][col]);

            if (row == selected_row && (col == selected_col || col+1 == selected_col))
                printf(SELECTED_TEXT);
            else
                printf(DEFAULT_TEXT);

            printf("|");
        } 

        printf("\b \n");

        if (row == BOARD_SIDE_LENGTH-1)
            break; // no need to print a row seperator at the very bottom

        for (int col = 0; col < BOARD_SIDE_LENGTH; col++) {
            
            if ((row == selected_row || row+1 == selected_row) && (col == selected_col)) 
                printf(SELECTED_TEXT);
            else 
                printf(DEFAULT_TEXT);
            
            printf("----");
        }

        printf("\b \n"); 
    }

}

void move_on_board(int hor, int vert)
{
    selected_row += vert;
    if (selected_row >= BOARD_SIDE_LENGTH)
        selected_row = BOARD_SIDE_LENGTH-1;
    else if (selected_row < 0)
        selected_row = 0;
    
    selected_col += hor;
    if (selected_col >= BOARD_SIDE_LENGTH)
        selected_col = BOARD_SIDE_LENGTH-1;
    else if (selected_col < 0)
        selected_col = 0;
}

void handle_input(char input) 
{
    switch (input) {
    case 'w':
        move_on_board(0, -1);
        break;
    case 'a':
        move_on_board(-1, 0);
        break;
    case 's':
        move_on_board(0, 1);
        break;
    case 'd':
        move_on_board(1, 0);
        break;
    case '\n':
    case ' ':
        if (board[selected_row][selected_col] != ' ')
            return;

        board[selected_row][selected_col] = current_turn == 1? PLAYER_1_CHAR : PLAYER_2_CHAR;
        current_turn = current_turn == 1? 2 : 1;
        break;
    }
}

int main() 
{
    for (int row = 0; row < BOARD_SIDE_LENGTH; row++) {
        for (int col = 0; col < BOARD_SIDE_LENGTH; col++ ) {
            board[row][col] = ' ';
        }
    }

    system("stty cbreak"); // make it so that you can type just one character

    while (1) {
        print_board();

        char inp = (char)getchar();
        handle_input(inp);

        if (check_win()) {
            print_board();
            printf("\n%s%s Wins!\n", DEFAULT_TEXT, current_turn == 1? "Player 2" : "Player 1");
            break;
        }

        if (inp == 'x') {
            print_board();
            break;
        }
    }

    return 0;
}