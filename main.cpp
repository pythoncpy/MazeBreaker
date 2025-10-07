#include <iostream>
#include <cstdio>
using namespace std;
int width, height;
int startx, starty, endx, endy;
int map[1000][1000] = {0};
int ways[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
bool find_path(int x, int y) {
    if (y == endy-1 && x == endx-1) return true;
    map[y][x] = 2;
    for (int i = 0; i < 4; i++) {
        if (x+ways[i][1] < width && x+ways[i][1] >= 0 && y+ways[i][0] < height && y+ways[i][0] >= 0) {
            if (map[y+ways[i][0]][x+ways[i][1]] == 0) {
                bool flag = find_path(x+ways[i][1], y+ways[i][0]);
                if (flag) return true;
            }
        }
    }
    map[y][x] = 0;
    return false;
}
int main() {
    freopen("/Users/sandy/Desktop/coding_work/走迷宫/in.txt", "r", stdin);
    scanf("%d %d", &width, &height);
    scanf("%d %d %d %d", &startx, &starty, &endx, &endy);
    char tmp;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            scanf("%c", &tmp);
            if (tmp == '\n') {j--;continue;}  // don't move, magic!
            map[i][j] = tmp-48;
        }
        scanf("%c", &tmp);  // don't move, magic!
    }
    /*
    0 means can-walk-through
    1 means wall/obsical
    2 means path
    */
    bool flag = find_path(startx-1, starty-1);
    if (flag) {
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                printf("%d", map[i][j]);
            }
            printf("\n");
        }
    } else {
        printf("No answer\n");
    }
    return 0;
}