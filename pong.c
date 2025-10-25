#include <stdio.h>

void Draw_Field(int left_paddle_y, int right_paddle_y, int ball_x, int ball_y) {
    int paddle_width = 1;
    int paddle_height = 3;
    int left_paddle_x = 0;
    int right_paddle_x = 78 - paddle_width;

    for (int i = 0; i < 80; i++) {
        printf("#");
    }
    printf("\n");

    for (int i = 0; i < 23; i++) {
        printf("]");
        for (int p = 0; p < 78; p++) {
            if (i >= left_paddle_y && i < left_paddle_y + paddle_height && p == left_paddle_x) {
                printf("|");
            } else if (i >= right_paddle_y && i < right_paddle_y + paddle_height && p == right_paddle_x) {
                printf("|");
            } else if (i == ball_y && p == ball_x) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("[\n");
    }

    for (int j = 0; j < 80; j++) {
        printf("#");
    }
    printf("\n");
}

int Move_left(int left_paddle_y, char input) {
    if (input == 'a' && left_paddle_y > 0) return left_paddle_y - 1;
    if (input == 'z' && left_paddle_y < 20) return left_paddle_y + 1;
    return left_paddle_y;
}

int Move_right(int right_paddle_y, char input) {
    if (input == 'k' && right_paddle_y > 0) return right_paddle_y - 1;
    if (input == 'm' && right_paddle_y < 20) return right_paddle_y + 1;
    return right_paddle_y;
}

int main() {
    int left_paddle_y = 13;
    int right_paddle_y = 8;
    int ball_x = 38;
    int ball_y = 12;
    int dx = 1, dy = 1;
    int points_fst = 0, points_scd = 0;

    while ((points_fst != 21) && (points_scd != 21)) {
        printf("\033[0d\033[2J");
        Draw_Field(left_paddle_y, right_paddle_y, ball_x, ball_y);
        printf("Очки первого игрока %d | Очки второго игрока %d \n", points_fst, points_scd);
        printf("Введите: a/z (левая ракетка), k/m (правая), q (выход): ");

        int new_ball_x = ball_x + dx;
        int new_ball_y = ball_y + dy;
        int new_dx = dx;
        int new_dy = dy;

        if (new_ball_y <= 0 || new_ball_y >= 22) {
            new_ball_y = (new_ball_y <= 0) ? 0 : 22;
            new_dy = -new_dy;
        }

        if (new_ball_x == 0 && new_ball_y >= left_paddle_y && new_ball_y < left_paddle_y + 3) {
            new_dx = -new_dx;
            new_ball_x = 1;
        } else if (new_ball_x == 77 && new_ball_y >= right_paddle_y && new_ball_y < right_paddle_y + 3) {
            new_dx = -new_dx;
            new_ball_x = 76;
        }

        if (new_ball_x == 0) {
            points_scd++;
            new_ball_x = 38;
            new_ball_y = 12;
            new_dx = 1;
        } else if (new_ball_x == 77) {
            points_fst++;
            new_ball_x = 38;
            new_ball_y = 12;
            new_dx = -1;
        }

        ball_x = new_ball_x;
        ball_y = new_ball_y;
        dx = new_dx;
        dy = new_dy;

        char input = getchar();

        if (input == 'q') {
            printf("\033[0d\033[2J");
            printf("Игра завершена\n");
            return 0;
        }
        if (input == 'a' || input == 'z') {
            left_paddle_y = Move_left(left_paddle_y, input);
        }
        if (input == 'k' || input == 'm') {
            right_paddle_y = Move_right(right_paddle_y, input);
        }

        while (getchar() != '\n');
        printf("\033[0d\033[2J");
    }

    printf("\033[0d\033[2J");
    if (points_fst == 21) {
        printf("Игра завершена, победил Игрок 1\nИтоговый счёт %d : %d\n", points_fst, points_scd);
    } else {
        printf("Игра завершена, победил Игрок 2\nИтоговый счёт %d : %d\n", points_fst, points_scd);
    }

    return 0;
}
