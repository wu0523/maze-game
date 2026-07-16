#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#include <conio.h> /* 用于 _getch() */
#endif

/* 迷宫尺寸 */
#define WIDTH 20
#define HEIGHT 10

/* 迷宫地图 - ' ' 是路, '#' 是墙, 'S' 是起点, 'E' 是终点 */
/* 使用全局变量存储迷宫地图和玩家位置，方便在不同函数中访问 */
char g_maze[HEIGHT][WIDTH + 1] = {
    "####################",
    "#S                 #",
    "################## #",
    "#                  #",
    "# ##################",
    "#                  #",
    "################## #",
    "#                  #",
    "# ################E#",
    "####################"
};

/* 玩家位置 */
int g_player_x;
int g_player_y;

/* 函数声明 */
void setup_game(void);
void draw_maze(void);
void handle_input(void);
void clear_screen(void);

int main(void) {
    /* 为以后使用UTF-8字符做准备，在Windows上设置控制台代码页 */
#ifdef _WIN32
   // SetConsoleOutputCP(CP_UTF8);
#endif

    setup_game();
    
    while (1) {
        clear_screen();
        draw_maze();
        printf("使用 W/A/S/D 移动, Q 退出。\n");
        handle_input();

        /* 简单的胜利条件判断 */
        if (g_maze[g_player_y][g_player_x] == 'E') {
            clear_screen();
            draw_maze();
            printf("\n恭喜你，找到了出口！\n");
            break;
        }
    }

    return 0;
}

/**
 * @brief 处理用户输入并移动玩家
 */
void handle_input(void) {
    int key;
    int next_x = g_player_x;
    int next_y = g_player_y;

    /* _getch() 会立即读取一个字符而无需按回车 */
    key = _getch();

    switch (key) {
        case 'w':
        case 'W':
            next_y--;
            break;
        case 's':
        case 'S':
            next_y++;
            break;
        case 'a':
        case 'A':
            next_x--;
            break;
        case 'd':
        case 'D':
            next_x++;
            break;
        case 'q':
        case 'Q':
            printf("游戏结束。\n");
            exit(0);
        default:
            return; /* 如果不是有效按键，则不进行任何操作 */
    }

    /* 碰撞检测：检查下一个位置是否是墙 '#' */
    if (g_maze[next_y][next_x] != '#') {
        g_player_x = next_x;
        g_player_y = next_y;
    }
}

/**
 * @brief 清除控制台屏幕
 */
void clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    /* 对于 Linux/macOS */
    system("clear");
#endif
}

/**
 * @brief 初始化游戏，找到起点'S'并设置玩家的初始位置
 */
void setup_game(void) {
    int y, x;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            if (g_maze[y][x] == 'S') {
                g_player_x = x;
                g_player_y = y;
                return; /* 找到起点后退出 */
            }
        }
    }
}

/**
 * @brief 在控制台屏幕上绘制迷宫
 */
void draw_maze(void) {
    int y, x;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            if (x == g_player_x && y == g_player_y) {
                printf("P"); /* 玩家当前位置用 'P' 表示 */
            } else {
                putchar(g_maze[y][x]);
            }
        }
        putchar('\n');
    }
}
