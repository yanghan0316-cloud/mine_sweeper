/* 卓03 2552966 杨涵 */
#include "mine_sweeper.h"
#include <iostream>
#include <conio.h>
using namespace std;

int MenuSelect()
{
    cct_cls();
    const int X = 0;
    int Y = 0;
    const char* line = "--------------------------------------------";

    cct_setcolor(COLOR_BLACK, COLOR_WHITE);
    cct_showstr(X, Y++, line);
    cct_showstr(X, Y++, "1.选择模式，显示内部数组");
    cct_showstr(X, Y++, "2.输入一个位置，显示打开区域");
    cct_showstr(X, Y++, "3.内部数组基础版");
    cct_showstr(X, Y++, "4.内部数组完整版（标记、运行时间）");
    cct_showstr(X, Y++, "5.画出框架，显示内部数据");
    cct_showstr(X, Y++, "6.检测鼠标位置和合法性，以及左键点击");
    cct_showstr(X, Y++, "7.鼠标点击一次，显示打开区域");
    cct_showstr(X, Y++, "8.允许连续游戏，支持右键标记，判断游戏结束");
    cct_showstr(X, Y++, "9.完整游戏，标明雷数，空格、结束显示时间");
    cct_showstr(X, Y++, "0.退出游戏");
    cct_showstr(X, Y++, line);

    cct_showstr(X, Y, "[请选择]");

    char key;
    while (true) {
        key = _getch();
        if (key >= '0' && key <= '9') {
            cout << key;
            break;
        }
    }

    return (key == '0') ? 10 : (key - '0');
}