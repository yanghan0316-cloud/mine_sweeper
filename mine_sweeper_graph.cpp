/* 卓03 2552966 杨涵 */
#include "mine_sweeper.h"
#include <iostream>
#include <conio.h>
#include <iomanip>
using namespace std;

// 选择难度
static int GraphSelectLevel() {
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

// 获取插旗数量
static int GetFlagCount(const MineGame& game) {
    int count = 0;
    for (int r = 0; r < game.rows; r++) {
        for (int c = 0; c < game.cols; c++) {
            if (game.board[r][c].state == STATE_FLAGGED) {
                count++;
            }
        }
    }
    return count;
}

static int GetNumberColor(int num) {
    switch (num) {
    case 1: return COLOR_BLUE;
    case 2: return COLOR_GREEN;
    case 3: return COLOR_RED;
    case 4: return COLOR_BLUE;
    case 5: return COLOR_RED;
    case 6: return COLOR_CYAN;
    case 8: return COLOR_HBLACK;
    case CONTENT_MINE: return COLOR_BLACK;
    default: return COLOR_BLACK;
    }
}

// 绘图
static void DrawBoardAndData(const MineGame& game, bool reveal_all = true) {
    const int START_X = 4;
    const int START_Y = 2;
    const int CELL_W = 4;
    const int BORDER_W = 2;
    const int CELL_H = 2;

    const int BG_GRID = COLOR_HWHITE;
    const int FG_GRID = COLOR_BLACK;

    const int BG_CELL_OPENED = COLOR_WHITE;
    const int BG_CELL_CLOSED = COLOR_YELLOW;
    const int FG_CELL_DEFAULT = COLOR_BLACK;

    int step_x = BORDER_W + CELL_W;
    int step_y = 1 + CELL_H;

    // 画顶部的列号
    cct_setcolor(COLOR_BLACK, COLOR_HWHITE);
    for (int c = 0; c < game.cols; c++) {
        int center_x = START_X + c * step_x + BORDER_W + 1;
        if (c < 26) cct_showch(center_x, START_Y - 1, 'a' + c);
        else cct_showint(center_x, START_Y - 1, c, COLOR_BLACK, COLOR_HWHITE);
    }

    // 逐行绘制
    for (int r = 0; r < game.rows; r++) {
        int current_top_y = START_Y + r * step_y;

        // 画表格线
        for (int c = 0; c < game.cols; c++) {
            int current_x = START_X + c * step_x;
            if (c == 0) {
                if (r == 0) cct_showstr(current_x, current_top_y, "╔", BG_GRID, FG_GRID);
                else        cct_showstr(current_x, current_top_y, "╠", BG_GRID, FG_GRID);
            }
            else {
                if (r == 0) cct_showstr(current_x, current_top_y, "╦", BG_GRID, FG_GRID);
                else        cct_showstr(current_x, current_top_y, "╬", BG_GRID, FG_GRID);
            }
            cct_showstr(current_x + BORDER_W, current_top_y, "══", BG_GRID, FG_GRID, 1);
        }
        int right_end_x = START_X + game.cols * step_x;
        if (r == 0) cct_showstr(right_end_x, current_top_y, "╗", BG_GRID, FG_GRID);
        else        cct_showstr(right_end_x, current_top_y, "╣", BG_GRID, FG_GRID);

        // 画格子内容
        int y1 = current_top_y + 1;
        int y2 = current_top_y + 2;

        cct_showch(START_X - 2, y1, 'A' + r, COLOR_BLACK, COLOR_HWHITE); // 行号

        for (int c = 0; c < game.cols; c++) {
            int border_x = START_X + c * step_x;
            int content_x = border_x + BORDER_W;

            cct_showstr(border_x, y1, "║", BG_GRID, FG_GRID);
            cct_showstr(border_x, y2, "║", BG_GRID, FG_GRID);

            int state = game.board[r][c].state;
            int content = game.board[r][c].content;

            bool show_content = reveal_all || (state == STATE_OPENED);

            if (show_content) {
                // 已打开或作弊模式
                cct_showstr(content_x, y1, "    ", BG_CELL_OPENED, FG_CELL_DEFAULT);
                cct_showstr(content_x, y2, "    ", BG_CELL_OPENED, FG_CELL_DEFAULT);

                if (content != 0) {
                    int fg = GetNumberColor(content);
                    if (content == CONTENT_MINE) {
                        cct_showstr(content_x + 1, y2, "*", BG_CELL_OPENED, FG_GRID);
                    }
                    else {
                        cct_showint(content_x + 1, y2, content, BG_CELL_OPENED, fg);
                    }
                }
            }
            else if (state == STATE_FLAGGED) {
                // 插旗
                cct_showstr(content_x, y1, "    ", COLOR_RED, COLOR_HWHITE);
                cct_showstr(content_x, y2, " #  ", COLOR_RED, COLOR_HWHITE);
            }
            else {
                // 未打开
                cct_showstr(content_x, y1, "    ", BG_CELL_CLOSED, FG_CELL_DEFAULT);
                cct_showstr(content_x, y2, "    ", BG_CELL_CLOSED, FG_CELL_DEFAULT);
            }
        }
        cct_showstr(right_end_x, y1, "║", BG_GRID, FG_GRID);
        cct_showstr(right_end_x, y2, "║", BG_GRID, FG_GRID);
    }

    // 画底边
    int bottom_y = START_Y + game.rows * step_y;
    for (int c = 0; c < game.cols; c++) {
        int current_x = START_X + c * step_x;
        if (c == 0) cct_showstr(current_x, bottom_y, "╚", BG_GRID, FG_GRID);
        else        cct_showstr(current_x, bottom_y, "╩", BG_GRID, FG_GRID);
        cct_showstr(current_x + BORDER_W, bottom_y, "══", BG_GRID, FG_GRID, 1);
    }
    int right_end_x = START_X + game.cols * step_x;
    cct_showstr(right_end_x, bottom_y, "╝", BG_GRID, FG_GRID);
}

void SolveSubItem5(MineGame& game) {
    int level = GraphSelectLevel();
    InitGame(game, level);
    GenerateMines(game, -10, -10);

    int need_width = 4 + game.cols * 6 + 10;
    int need_height = 2 + game.rows * 3 + 6;

    cct_setconsoleborder(need_width, need_height, need_width, need_height);

    cct_cls();
    DrawBoardAndData(game);

    int bottom_y = 2 + game.rows * 3 + 2;
    cct_setcolor(COLOR_BLACK, COLOR_WHITE);
    to_be_continued(NULL, 0, bottom_y);

    cct_setconsoleborder(100, 30, 100, 30);
}

// 计算鼠标坐标对应的格子
static bool GetMouseGridPos(const MineGame& game, int mx, int my, int& r, int& c) {
    const int START_X = 4;
    const int START_Y = 2;
    const int CELL_W = 4;
    const int BORDER_W = 2;
    const int CELL_H = 2;

    int step_x = BORDER_W + CELL_W;
    int step_y = 1 + CELL_H;

    if (mx < START_X || my < START_Y) return false;

    int rel_x = mx - START_X;
    int rel_y = my - START_Y;

    int temp_c = rel_x / step_x;
    int temp_r = rel_y / step_y;

    if (temp_c < 0 || temp_c >= game.cols) return false;
    if (temp_r < 0 || temp_r >= game.rows) return false;

    // 除去边框部分
    int offset_x = rel_x % step_x;
    if (offset_x < BORDER_W) return false;

    int offset_y = rel_y % step_y;
    if (offset_y < 1) return false;

    r = temp_r;
    c = temp_c;
    return true;
}

void SolveSubItem6(MineGame& game) {
    int level = GraphSelectLevel();
    InitGame(game, level);
    GenerateMines(game, -10, -10);

    int need_width = 4 + game.cols * 6 + 10;
    int need_height = 2 + game.rows * 3 + 6;
    cct_setconsoleborder(need_width, need_height, need_width, need_height);

    cct_cls();
    DrawBoardAndData(game);

    int status_y = 2 + game.rows * 3 + 2;

    cct_enable_mouse();

    int mx, my, action, k1, k2;
    int cur_r = -1, cur_c = -1;

    while (true) {
        int type = cct_read_keyboard_and_mouse(mx, my, action, k1, k2);

        if (type == CCT_MOUSE_EVENT) {
            bool new_valid = GetMouseGridPos(game, mx, my, cur_r, cur_c);

            cct_gotoxy(0, status_y);
            cct_setcolor(COLOR_BLACK, COLOR_WHITE);
            cout << "                                            ";
            cct_gotoxy(0, status_y);

            if (new_valid) {
                cout << "[当前光标] " << (char)('A' + cur_r) << "行";
                if (cur_c < 26) cout << (char)('a' + cur_c) << "列";
                else cout << cur_c << "列";
            }
            else {
                cout << "[当前光标] 位置非法";
            }

            if (action == MOUSE_LEFT_BUTTON_CLICK && new_valid) {
                break;
            }
        }
    }

    cct_disable_mouse();
    to_be_continued(NULL, 0, status_y + 2);
    cct_setconsoleborder(100, 30, 100, 30);
}

void SolveSubItem7(MineGame& game) {
    int level = GraphSelectLevel();
    InitGame(game, level);

    int need_width = 4 + game.cols * 6 + 10;
    int need_height = 2 + game.rows * 3 + 6;
    cct_setconsoleborder(need_width, need_height, need_width, need_height);

    cct_cls();
    DrawBoardAndData(game, false);

    int status_y = 2 + game.rows * 3 + 2;
    cct_enable_mouse();

    int mx, my, action, k1, k2;
    int cur_r = -1, cur_c = -1;

    while (true) {
        int type = cct_read_keyboard_and_mouse(mx, my, action, k1, k2);

        if (type == CCT_MOUSE_EVENT) {
            bool valid = GetMouseGridPos(game, mx, my, cur_r, cur_c);

            cct_gotoxy(0, status_y);
            cct_setcolor(COLOR_BLACK, COLOR_WHITE);
            cout << "                                            ";
            cct_gotoxy(0, status_y);

            if (valid) {
                cout << "[当前光标] " << (char)('A' + cur_r) << "行";
                if (cur_c < 26) cout << (char)('a' + cur_c) << "列";
                else cout << cur_c << "列";
            }
            else {
                cout << "[当前光标] 位置非法";
            }

            // 左键生成雷并点开
            if (valid && action == MOUSE_LEFT_BUTTON_CLICK) {
                GenerateMines(game, cur_r, cur_c);
                game.is_first_step = false;

                ExpandEmptyArea(game, cur_r, cur_c);
                DrawBoardAndData(game, false);
                break;
            }
        }
    }

    cct_disable_mouse();
    to_be_continued(NULL, 0, status_y + 2);
    cct_setconsoleborder(100, 30, 100, 30);
}

void SolveSubItem8(MineGame& game) {
    int level = GraphSelectLevel();
    InitGame(game, level);

    int need_width = 4 + game.cols * 6 + 10;
    int need_height = 2 + game.rows * 3 + 6;
    cct_setconsoleborder(need_width, need_height, need_width, need_height);

    cct_cls();
    cct_showstr(0, 0, "按ESC退出", COLOR_BLACK, COLOR_WHITE);
    DrawBoardAndData(game, false);

    int status_y = 2 + game.rows * 3 + 2;
    cct_enable_mouse();

    int mx, my, action, k1, k2;
    int cur_r = -1, cur_c = -1;

    while (true) {
        int type = cct_read_keyboard_and_mouse(mx, my, action, k1, k2);

        if (type == CCT_KEYBOARD_EVENT) {
            if (k1 == 27) break; // ESC
        }

        if (type == CCT_MOUSE_EVENT) {
            bool valid = GetMouseGridPos(game, mx, my, cur_r, cur_c);

            cct_gotoxy(0, status_y);
            cct_setcolor(COLOR_BLACK, COLOR_WHITE);
            cout << "                                            ";
            cct_gotoxy(0, status_y);

            if (valid) {
                cout << "[当前光标] " << (char)('A' + cur_r) << "行";
                if (cur_c < 26) cout << (char)('a' + cur_c) << "列";
                else cout << cur_c << "列";
            }
            else {
                cout << "[当前光标] 位置非法";
            }

            if (valid && action == MOUSE_LEFT_BUTTON_CLICK) {
                OpenCell(game, cur_r, cur_c);
                CheckWin(game);

                if (game.game_state == 2) {
                    DrawBoardAndData(game, true);
                    cct_gotoxy(0, status_y + 1);
                    cct_setcolor(COLOR_RED, COLOR_WHITE);
                    cout << "你输了，游戏结束！";
                    break;
                }
                else if (game.game_state == 1) {
                    DrawBoardAndData(game, false);
                    cct_gotoxy(0, status_y + 1);
                    cct_setcolor(COLOR_BLUE, COLOR_HWHITE);
                    cout << "恭喜胜利，游戏结束！";
                    break;
                }
                else {
                    DrawBoardAndData(game, false);
                }
            }
            else if (valid && action == MOUSE_RIGHT_BUTTON_CLICK) {
                ToggleFlag(game, cur_r, cur_c);
                DrawBoardAndData(game, false);
            }
        }
    }

    cct_disable_mouse();
    to_be_continued(NULL, 0, status_y + 3);
    cct_setconsoleborder(100, 30, 100, 30);
}

void SolveSubItem9(MineGame& game) {
    int level = GraphSelectLevel();
    InitGame(game, level);
    clock_t start_clock = clock();

    int need_width = 4 + game.cols * 6 + 10;
    int need_height = 2 + game.rows * 3 + 6;
    cct_setconsoleborder(need_width, need_height, need_width, need_height);

    cct_cls();
    cct_showstr(0, 0, "ESC退出，空格显示时间", COLOR_BLACK, COLOR_WHITE);
    DrawBoardAndData(game, false);

    int status_y = 2 + game.rows * 3 + 2;
    cct_enable_mouse();

    int mx, my, action, k1, k2;
    int cur_r = -1, cur_c = -1;

    while (true) {
        int type = cct_read_keyboard_and_mouse(mx, my, action, k1, k2);

        if (type == CCT_KEYBOARD_EVENT) {
            if (k1 == 27) break;
            if (k1 == 32) { // Space
                double elapsed = (double)(clock() - start_clock) / CLOCKS_PER_SEC;

                cct_gotoxy(0, 0);
                cct_setcolor(COLOR_BLACK, COLOR_WHITE);
                cout << "                                                        ";
                cct_gotoxy(0, 0);

                cct_setcolor(COLOR_BLACK, COLOR_YELLOW);
                cout << "当前时间：" << fixed << setprecision(6) << elapsed << "秒，";
                cct_setcolor(COLOR_BLACK, COLOR_WHITE);
                cout << "ESC退出，空格显示时间";
            }
        }

        if (type == CCT_MOUSE_EVENT) {
            bool valid = GetMouseGridPos(game, mx, my, cur_r, cur_c);

            cct_gotoxy(0, status_y);
            cct_setcolor(COLOR_BLACK, COLOR_WHITE);
            cout << "                                            ";
            cct_gotoxy(0, status_y);

            if (valid) {
                cout << "[当前光标] " << (char)('A' + cur_r) << "行";
                if (cur_c < 26) cout << (char)('a' + cur_c) << "列";
                else cout << cur_c << "列";
            }
            else {
                cout << "[当前光标] 位置非法";
            }

            bool board_changed = false;

            if (valid && action == MOUSE_LEFT_BUTTON_CLICK) {
                OpenCell(game, cur_r, cur_c);
                board_changed = true;
            }
            else if (valid && action == MOUSE_RIGHT_BUTTON_CLICK) {
                ToggleFlag(game, cur_r, cur_c);
                board_changed = true;
            }

            if (board_changed) {
                DrawBoardAndData(game, false);
                CheckWin(game);
                if (game.game_state != 0) break;

                int flags = GetFlagCount(game);
                int remain = game.total_mines - flags;

                cct_gotoxy(0, 0);
                cct_setcolor(COLOR_BLACK, COLOR_WHITE);
                cout << "                                                        ";
                cct_gotoxy(0, 0);

                cct_setcolor(COLOR_BLACK, COLOR_YELLOW);
                cout << "剩余雷数：" << remain << "，";
                cct_setcolor(COLOR_BLACK, COLOR_WHITE);
                cout << "ESC退出，空格显示时间";
            }
        }
    }

    cct_disable_mouse();

    // 游戏结束显示
    double total_time = (double)(clock() - start_clock) / CLOCKS_PER_SEC;

    DrawBoardAndData(game, false);
    cct_gotoxy(0, status_y + 1);

    cct_setcolor(COLOR_BLACK, COLOR_YELLOW);
    cout << "共用时：" << fixed << setprecision(6) << total_time << "秒，";

    if (game.game_state == 2) {
        cct_setcolor(COLOR_BLACK, COLOR_RED);
        cout << "你输了，游戏结束";
    }
    else if (game.game_state == 1) {
        cct_setcolor(COLOR_BLACK, COLOR_HBLUE);
        cout << "恭喜胜利，游戏结束";
    }
    else {
        cct_setcolor(COLOR_BLACK, COLOR_WHITE);
        cout << "游戏中止";
    }

    cct_gotoxy(0, status_y + 2);
    cct_setcolor(COLOR_BLACK, COLOR_WHITE);
    cout << "按回车键继续...";

    while (true) {
        char k = _getch();
        if (k == 13) break;
    }

    cct_setconsoleborder(100, 30, 100, 30);
}