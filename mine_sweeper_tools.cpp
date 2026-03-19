/* 卓03 2552966 杨涵 */
#include "mine_sweeper.h"
#include <iostream>
#include <conio.h>
using namespace std;

// 暂停并提示
void to_be_continued(const char* prompt, const int X, const int Y)
{
    cct_setcolor();
    cct_gotoxy(X, Y);

    if (prompt) cout << prompt << "，按回车键继续...";
    else cout << "按回车键继续...";

    while (_getch() != '\r');
    cout << endl;
}

// 设置难度和初始数据
void InitGame(MineGame& game, int level) {
    switch (level) {
    case LEVEL_EASY:   game.rows = 9;  game.cols = 9;  game.total_mines = 10; break;
    case LEVEL_NORMAL: game.rows = 16; game.cols = 16; game.total_mines = 40; break;
    case LEVEL_HARD:   game.rows = 16; game.cols = 30; game.total_mines = 99; break;
    default:           game.rows = 9;  game.cols = 9;  game.total_mines = 10; break;
    }

    // 清空棋盘
    for (int i = 0; i < game.rows; i++) {
        for (int j = 0; j < game.cols; j++) {
            game.board[i][j].content = 0;
            game.board[i][j].state = STATE_CLOSED;
        }
    }

    game.game_state = 0;
    game.is_first_step = true;
    game.start_time = (int)time(0);
}

// 统计周围地雷数
void CalculateNumbers(MineGame& game) {
    for (int i = 0; i < game.rows; i++) {
        for (int j = 0; j < game.cols; j++) {
            if (game.board[i][j].content == CONTENT_MINE) continue;

            int count = 0;
            for (int r = i - 1; r <= i + 1; r++) {
                for (int c = j - 1; c <= j + 1; c++) {
                    if (r >= 0 && r < game.rows && c >= 0 && c < game.cols) {
                        if (game.board[r][c].content == CONTENT_MINE) count++;
                    }
                }
            }
            game.board[i][j].content = count;
        }
    }
}

// 生成雷
void GenerateMines(MineGame& game, int first_r, int first_c) {
    int mines_placed = 0;
    srand((unsigned int)time(0));

    while (mines_placed < game.total_mines) {
        int r = rand() % game.rows;
        int c = rand() % game.cols;

        if (game.board[r][c].content == CONTENT_MINE) continue;

        // 第一次点的位置周围不放雷
        if (r >= first_r - 1 && r <= first_r + 1 &&
            c >= first_c - 1 && c <= first_c + 1) {
            continue;
        }

        game.board[r][c].content = CONTENT_MINE;
        mines_placed++;
    }
    CalculateNumbers(game);
}

// 自动展开空白区域
void ExpandEmptyArea(MineGame& game, int r, int c) {
    if (r < 0 || r >= game.rows || c < 0 || c >= game.cols) return;
    if (game.board[r][c].state == STATE_OPENED || game.board[r][c].state == STATE_FLAGGED) return;

    game.board[r][c].state = STATE_OPENED;

    // 如果有数字就停下
    if (game.board[r][c].content != 0) return;

    // 递归周围
    for (int i = r - 1; i <= r + 1; i++) {
        for (int j = c - 1; j <= c + 1; j++) {
            if (i == r && j == c) continue;
            ExpandEmptyArea(game, i, j);
        }
    }
}

// 处理点击
bool OpenCell(MineGame& game, int r, int c) {
    if (r < 0 || r >= game.rows || c < 0 || c >= game.cols) return true;
    if (game.board[r][c].state != STATE_CLOSED) return true;

    // 第一步先布雷
    if (game.is_first_step) {
        GenerateMines(game, r, c);
        game.is_first_step = false;
    }

    if (game.board[r][c].content == CONTENT_MINE) {
        game.board[r][c].state = STATE_OPENED;
        game.game_state = 2; // 输了
        return false;
    }

    if (game.board[r][c].content == 0) {
        ExpandEmptyArea(game, r, c);
    }
    else {
        game.board[r][c].state = STATE_OPENED;
    }
    return true;
}

// 插旗/取消
void ToggleFlag(MineGame& game, int r, int c) {
    if (r < 0 || r >= game.rows || c < 0 || c >= game.cols) return;

    if (game.board[r][c].state == STATE_CLOSED) {
        game.board[r][c].state = STATE_FLAGGED;
    }
    else if (game.board[r][c].state == STATE_FLAGGED) {
        game.board[r][c].state = STATE_CLOSED;
    }
}

// 赢的条件判断
bool CheckWin(MineGame& game) {
    if (game.game_state == 2) return false;

    int opened_count = 0;
    for (int i = 0; i < game.rows; i++) {
        for (int j = 0; j < game.cols; j++) {
            if (game.board[i][j].state == STATE_OPENED) opened_count++;
        }
    }

    if (opened_count == (game.rows * game.cols - game.total_mines)) {
        game.game_state = 1;
        return true;
    }
    return false;
}