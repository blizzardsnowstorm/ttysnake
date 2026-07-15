#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define W 50
#define H 20

int main() {
    struct termios t;
    tcgetattr(0, &t);
    struct termios raw = t;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &raw);
    fcntl(0, F_SETFL, O_NONBLOCK);

    printf("\e[?25l\e[2J");

    int x[1000] = {10, 10, 10}, y[1000] = {10, 11, 12};
    int len = 3;
    int dx = 0, dy = -1;
    int fx = 16, fy = 15;
    int score = 0;
    char ch;

    printf("\e[1;1H# [ SCORE: 000 ] ");
    for (int i = 18; i <= W; i++) printf("#");
    printf("\e[%d;1H", H);
    for (int i = 0; i <= W; i++) printf("#");
    for (int i = 2; i < H; i++) printf("\e[%d;1H#\e[%d;%dH#", i, i, W);

    while (1) {
        if (read(0, &ch, 1) > 0) {
            if (ch == 'q') break;
            if (ch == 'a' && dx == 0) { dx = -2; dy = 0; }
            if (ch == 'd' && dx == 0) { dx = 2;  dy = 0; }
            if (ch == 'w' && dy == 0) { dx = 0;  dy = -1;}
            if (ch == 's' && dy == 0) { dx = 0;  dy = 1; }
        }

        int tail_x = x[len - 1];
        int tail_y = y[len - 1];

        for (int i = len - 1; i > 0; i--) {
            x[i] = x[i - 1];
            y[i] = y[i - 1];
        }
        x[0] += dx;
        y[0] += dy;

        printf("\e[%d;%dH  ", tail_y, tail_x);
        printf("\e[1;11H%03d", score);
        printf("\e[%d;%dH()", fy, fx);

        for (int i = 0; i < len; i++) {
            printf("\e[%d;%dH[]", y[i], x[i]);
        }
        fflush(stdout);

        if (x[0] <= 1 || x[0] >= W - 1 || y[0] <= 1 || y[0] >= H) break;
        for (int i = 1; i < len; i++) {
            if (x[0] == x[i] && y[0] == y[i]) goto end;
        }

        if ((x[0] == fx || x[0] == fx + 1) && y[0] == fy) {
            len++;
            score += 10;

            fx = 2 + 2 * (rand() % ((W - 4) / 2));
            fy = 2 + rand() % (H - 3);
        }

        usleep(100000);
    }

    end:
    tcsetattr(0, TCSANOW, &t);
    printf("\e[?25h\e[2J\e[1;1HGame Over! Final Score: %d\n", score);
    return 0;
}
