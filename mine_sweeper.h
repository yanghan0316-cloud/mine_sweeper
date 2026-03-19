/* 卓03 2552966 杨涵 */
#pragma once
#include "cmd_console_tools.h"
#include <ctime>
#include <cstdlib>

/* 游戏常量定义 */
#define MAX_ROWS 30
#define MAX_COLS 30

#define LEVEL_EASY   1
#define LEVEL_NORMAL 2
#define LEVEL_HARD   3

#define STATE_CLOSED  0 
#define STATE_OPENED  1 
#define STATE_FLAGGED 2 

#define CONTENT_MINE  -1 
#define CONTENT_0      0 

struct MineCell {
    int content; // -1表示雷，0-8表示周围雷数
    int state;   // CLOSED, OPENED, FLAGGED
};

struct MineGame {
    MineCell board[MAX_ROWS][MAX_COLS];
    int rows;
    int cols;
    int total_mines;
    int start_time;
    int game_state;     // 0:进行中, 1:胜利, 2:失败
    bool is_first_step; // 用于首发防雷
};

/* --- 核心逻辑工具 (mine_sweeper_tools.cpp) --- */
void InitGame(MineGame& game, int level);
void GenerateMines(MineGame& game, int first_r, int first_c);
void CalculateNumbers(MineGame& game);
bool OpenCell(MineGame& game, int r, int c);
void ExpandEmptyArea(MineGame& game, int r, int c);
void ToggleFlag(MineGame& game, int r, int c);
bool CheckWin(MineGame& game);
void to_be_continued(const char* prompt = NULL, const int X = 0, const int Y = 22);

/* --- 菜单界面 (mine_sweeper_menu.cpp) --- */
int MenuSelect();

/* --- 题目功能实现 (mine_sweeper_base.cpp) --- */
void PrintInternalBoard(const MineGame& game);
void PrintMaskedBoard(const MineGame& game);

void SolveSubItem1(MineGame& game);
void SolveSubItem2(MineGame& game);
void SolveSubItem3(MineGame& game);
void SolveSubItem4(MineGame& game);

/* --- 图形界面功能实现 (mine_sweeper_graph.cpp) --- */
void SolveSubItem5(MineGame& game);
void SolveSubItem6(MineGame& game);
void SolveSubItem7(MineGame& game);
void SolveSubItem8(MineGame& game);
void SolveSubItem9(MineGame& game);