/* 卓03 2552966 杨涵 */
#include "mine_sweeper.h"
#include <iostream>
using namespace std;

int main()
{
    cct_showstr(10, 2, "请输出雪花的大小", COLOR_BLACK, COLOR_WHITE, 2);
    cout << endl << endl;
    cct_showstr(10, 4, "╔═══汉诺塔═══╗", COLOR_BLACK, COLOR_WHITE, 1);
    cct_showstr(10, 5, "╔═══汉诺塔 ═══╗", COLOR_WHITE, COLOR_BLACK, 1);
    cct_showstr(10, 6, "╔═══H汉诺塔 ═══╗", COLOR_RED, COLOR_HYELLOW, 1);

    cct_showstr(10, 8, "**╔═╦═╗中", COLOR_CYAN, COLOR_YELLOW, 1);
    cct_showstr(10, 9, "中║测║试║**", COLOR_HBLUE, COLOR_HPINK, 1);
    cct_showstr(10, 10, "**╠═╬═╣**", COLOR_YELLOW, COLOR_HGREEN, 1);
    cct_showstr(10, 11, "中║ab║12║中", COLOR_HPINK, COLOR_HCYAN, 1);
    cct_showstr(10, 12, "**╚═╩═╝中", COLOR_GREEN, COLOR_HBLUE, 1);

    to_be_continued("请确认上面的输出无乱码且无重叠");

    MineGame game;
    InitGame(game, LEVEL_EASY);

    while (true) {
        int choice = MenuSelect();

        if (choice == 10) {
            cct_cls();
            break;
        }

        cct_cls();
        switch (choice) {
        case 1: SolveSubItem1(game); break;
        case 2: SolveSubItem2(game); break;
        case 3: SolveSubItem3(game); break;
        case 4: SolveSubItem4(game); break;
        case 5: SolveSubItem5(game); break;
        case 6: SolveSubItem6(game); break;
        case 7: SolveSubItem7(game); break;
        case 8: SolveSubItem8(game); break;
        case 9: SolveSubItem9(game); break;
        default: break;
        }
    }

    return 0;
}