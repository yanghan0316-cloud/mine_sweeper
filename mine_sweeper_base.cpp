/* 卓03 2552966 杨涵 */
#include "mine_sweeper.h"
#include <iostream>
#include <conio.h>
#include <iomanip>
using namespace std;

enum InputCmd { CMD_QUIT = 0, CMD_MOVE = 1, CMD_TIME = 2, CMD_MARK = 3, CMD_UNMARK = 4 };

// 字符转坐标索引
static int CharToRowIndex(char ch) {
    if (ch >= 'A' && ch <= 'Z') return ch - 'A';
    return -1;
}

static int CharToColIndex(char ch) {
    if (ch >= '1' && ch <= '9') return ch - '1';
    if (ch >= 'a' && ch <= 'u') return ch - 'a' + 9;
    if (ch >= 'A' && ch <= 'U') return ch - 'A' + 9;
    return -1;
}

// 简单输入
static bool GetInputImmediate(int& row, int& col, int max_r, int max_c) {
    char k1, k2;

    // 读行号
    while (true) {
        k1 = _getch();
        if (k1 == 'q' || k1 == 'Q') {
            cout << k1; return false;
        }

        int temp_r = CharToRowIndex(k1);
        if (temp_r != -1 && temp_r < max_r) {
            cout << k1;
            row = temp_r;
            break;
        }
    }

    // 读列号
    while (true) {
        k2 = _getch();
        int temp_c = CharToColIndex(k2);
        if (temp_c != -1 && temp_c < max_c) {
            cout << k2;
            col = temp_c;
            return true;
        }
    }
}

// 复杂输入
static InputCmd GetInputComplex(int& row, int& col, int max_r, int max_c) {
    char k1;
    while (true) {
        k1 = _getch();

        if (k1 == 'q' || k1 == 'Q') { cout << k1; return CMD_QUIT; }
        if (k1 == '&') { cout << k1; return CMD_TIME; }

        // 标记操作
        if (k1 == '@' || k1 == '#') {
            cout << k1;

            while (true) {
                char temp = _getch();
                int temp_idx = CharToRowIndex(temp);
                if (temp_idx != -1 && temp_idx < max_r) {
                    cout << temp;
                    row = temp_idx;
                    break;
                }
            }

            while (true) {
                char temp = _getch();
                int temp_idx = CharToColIndex(temp);
                if (temp_idx != -1 && temp_idx < max_c) {
                    cout << temp;
                    col = temp_idx;
                    return (k1 == '@') ? CMD_MARK : CMD_UNMARK;
                }
            }
        }

        // 普通移动
        int temp_r = CharToRowIndex(k1);
        if (temp_r != -1 && temp_r < max_r) {
            cout << k1;
            row = temp_r;

            while (true) {
                char temp = _getch();
                int temp_idx = CharToColIndex(temp);
                if (temp_idx != -1 && temp_idx < max_c) {
                    cout << temp;
                    col = temp_idx;
                    return CMD_MOVE;
                }
            }
        }
    }
}

void PrintInternalBoard(const MineGame& game) {
    cout << "  |";
    for (int c = 0; c < game.cols; c++) {
        if (c < 9) cout << (c + 1) << " ";
        else cout << (char)('a' + (c - 9)) << " ";
    }
    cout << endl << "--+";
    for (int c = 0; c < game.cols; c++) cout << "--";
    cout << endl;

    for (int r = 0; r < game.rows; r++) {
        cout << (char)('A' + r) << " |";
        for (int c = 0; c < game.cols; c++) {
            if (game.board[r][c].content == CONTENT_MINE) cout << "* ";
            else cout << game.board[r][c].content << " ";
        }
        cout << endl;
    }
    cout << endl;
}

void PrintMaskedBoard(const MineGame& game) {
    cct_setcolor(COLOR_BLACK, COLOR_WHITE);
    cout << "  |";
    for (int c = 0; c < game.cols; c++) {
        if (c < 9) cout << (c + 1) << " ";
        else cout << (char)('a' + (c - 9)) << " ";
    }
    cout << endl << "--+";
    for (int c = 0; c < game.cols; c++) cout << "--";
    cout << endl;

    for (int r = 0; r < game.rows; r++) {
        cct_setcolor(COLOR_BLACK, COLOR_WHITE);
        cout << (char)('A' + r) << " |";

        for (int c = 0; c < game.cols; c++) {
            const MineCell& cell = game.board[r][c];

            if (cell.state == STATE_OPENED) {
                if (cell.content == CONTENT_MINE) {
                    cct_setcolor(COLOR_HRED, COLOR_WHITE);
                    cout << "*";
                }
                else {
                    int fg = COLOR_BLACK;
                    switch (cell.content) {
                    case 1: fg = COLOR_BLUE;   break;
                    case 2: fg = COLOR_GREEN;  break;
                    case 3: fg = COLOR_RED;    break;
                    case 4: fg = COLOR_HBLUE;  break;
                    case 5: fg = COLOR_HPINK;  break;
                    case 6: fg = COLOR_CYAN;   break;
                    default: fg = COLOR_BLACK; break;
                    }
                    cct_setcolor(COLOR_HYELLOW, fg);
                    cout << cell.content;
                }
            }
            else if (cell.state == STATE_FLAGGED) {
                cct_setcolor(COLOR_RED, COLOR_WHITE);
                cout << "X";
            }
            else {
                cct_setcolor(COLOR_BLACK, COLOR_WHITE);
                cout << "X";
            }
            cct_setcolor(COLOR_BLACK, COLOR_WHITE);
            cout << " ";
        }
        cout << endl;
    }
}

// 选择难度
static int SelectLevel() {
    cct_cls();
    cct_showstr(0, 0, "请输入扫雷游戏的等级（数字），初级\\中级\\高级（1\\2\\3）");
    while (true) {
        char key = _getch();
        if (key >= '1' && key <= '3') {
            cout << key;
            cct_delay(200);
            return key - '0';
        }
    }
}

void SolveSubItem1(MineGame& game) {
    InitGame(game, SelectLevel());
    GenerateMines(game, -10, -10);
    cct_cls();
    cout << "内部数组：" << endl;
    PrintInternalBoard(game);
    to_be_continued();
}

void SolveSubItem2(MineGame& game) {
    InitGame(game, SelectLevel());
    cct_cls();
    cout << "内部数组：" << endl;
    PrintMaskedBoard(game);

    cout << endl << "输入纵横坐标（如Gf、A1，按q退出）：";
    int row = -1, col = -1;

    if (!GetInputImmediate(row, col, game.rows, game.cols)) return;

    cout << endl << endl;
    GenerateMines(game, row, col);
    game.is_first_step = false;
    ExpandEmptyArea(game, row, col);
    cout << "点开后的数组：" << endl;
    PrintMaskedBoard(game);

    int x, y; cct_getxy(x, y);
    to_be_continued(NULL, 0, y + 1);
}

void SolveSubItem3(MineGame& game) {
    InitGame(game, SelectLevel());
    cct_cls();
    cout << "内部数组：" << endl;
    PrintMaskedBoard(game);

    while (game.game_state == 0) {
        cout << endl << "输入纵横坐标（如Gf、A1，按q退出）：";
        int row = -1, col = -1;
        if (!GetInputImmediate(row, col, game.rows, game.cols)) break;

        cout << endl << endl;
        OpenCell(game, row, col);
        cout << "点开后的数组：" << endl;
        PrintMaskedBoard(game);

        if (game.game_state == 2) cout << endl << "你输了，游戏结束" << endl;
        else if (CheckWin(game))  cout << endl << "恭喜胜利，游戏结束" << endl;
    }
    int x, y; cct_getxy(x, y);
    to_be_continued(NULL, 0, y + 1);
}

void SolveSubItem4(MineGame& game) {
    InitGame(game, SelectLevel());
    clock_t start_clock = clock();

    cct_cls();
    cout << "内部数组：" << endl;
    PrintMaskedBoard(game);

    while (game.game_state == 0) {
        cout << endl << "输入纵横坐标（如Gf、A1，按q退出，&显示时间，@A3标记，#A3取消）：";
        int row = -1, col = -1;

        InputCmd cmd = GetInputComplex(row, col, game.rows, game.cols);

        if (cmd == CMD_QUIT) break;
        if (cmd == CMD_TIME) {
            double elapsed = (double)(clock() - start_clock) / CLOCKS_PER_SEC;
            cout << endl << "已运行时间：" << fixed << setprecision(3) << elapsed << "秒" << endl;
            continue;
        }

        cout << endl << endl;
        if (cmd == CMD_MOVE) OpenCell(game, row, col);
        else if (cmd == CMD_MARK) {
            if (game.board[row][col].state == STATE_CLOSED) game.board[row][col].state = STATE_FLAGGED;
        }
        else if (cmd == CMD_UNMARK) {
            if (game.board[row][col].state == STATE_FLAGGED) game.board[row][col].state = STATE_CLOSED;
        }

        cout << "点开后的数组：" << endl;
        PrintMaskedBoard(game);

        if (game.game_state == 2) cout << endl << "你输了，游戏结束" << endl;
        else if (CheckWin(game)) cout << endl << "恭喜胜利，游戏结束" << endl;
    }

    int x, y; cct_getxy(x, y);
    to_be_continued(NULL, 0, y + 1);
}