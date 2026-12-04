#include <raylib.h>

int player1_score = 0;
int player2_score = 0;

typedef struct {
    float x, y, speed_x, speed_y, counter;
    int radius;
} Ball;

void draw_ball(const Ball *b) {
    DrawCircle(b->x, b->y, b->radius, YELLOW);
}

void reset_ball(Ball *b) {
    b->x = GetScreenWidth() / 2;
    b->y = GetScreenHeight() / 2;

    int speed_choice[2] = {-1, 1};
    b->speed_x = 7;
    b->speed_y = 7;
    b->speed_x *= speed_choice[GetRandomValue(0, 1)];
    b->speed_y *= speed_choice[GetRandomValue(0, 1)];
}

void ball_update(Ball *b) {
    b->x += b->speed_x;
    b->y += b->speed_y;

    b->counter += GetFrameTime();
    if (b->counter >= 5) {
        if (b->speed_x > 0) b->speed_x += 1;
        else if (b->speed_x < 0) b->speed_x -= 1;
        if (b->speed_y > 0) b->speed_y += 1;
        else if (b->speed_y < 0) b->speed_y -= 1;

        b->counter = 0;
    }

    if (b->y + b->radius >= GetScreenHeight() || b->y - b->radius <= 0) b->speed_y *= -1;
    if (b->x + b->radius >= GetScreenWidth()) {
        player1_score++;
        reset_ball(b);
    }
    if (b->x - b->radius <= 0) {
        player2_score++;
        reset_ball(b);
    }


}

typedef struct {
    float x, y, width, height;
    int speed;
    int up_key, down_key;
} Paddle;

void draw_paddle(const Paddle *p) {
    DrawRectangleRounded((Rectangle){p->x, p->y, p->width, p->height}, 0.8, 0, WHITE);
}

void paddle_update(Paddle *p) {
    if (IsKeyDown(p->up_key)) p->y -= p->speed;
    if (IsKeyDown(p->down_key)) p->y += p->speed;

    if (p->y <= 0) p->y = 0;
    if (p->y + p->height >= GetScreenHeight()) p->y = GetScreenHeight() - p->height;
}

int main(void) {
    const int screen_width = 1280;
    const int screen_height = 800;
    InitWindow(screen_width, screen_height, "PONG");
    SetTargetFPS(60);

    Ball ball = {
        .radius = 20,
        .x = screen_width / 2,
        .y = screen_height / 2,
        .speed_x = 7,
        .speed_y = 7,
        .counter = 0.0f
    };

    Paddle paddle1 = {
        .width = 25,
        .height = 120,
        .speed = 6,
        .up_key = KEY_I,
        .down_key = KEY_K
    };
    paddle1.x = screen_width - paddle1.width - 10;
    paddle1.y = screen_height / 2 - paddle1.height / 2;

    Paddle paddle2 = {
        .width = 25,
        .height = 120,
        .speed = 6,
        .up_key = KEY_W,
        .down_key = KEY_S
    };
    paddle2.x = 10;
    paddle2.y = screen_height / 2 - paddle2.height / 2;

    while (!WindowShouldClose()) {
        // Update
        ball_update(&ball);
        paddle_update(&paddle1);
        paddle_update(&paddle2);

        if (CheckCollisionCircleRec((Vector2){ball.x, ball.y}, ball.radius, (Rectangle){paddle1.x, paddle1.y, paddle1.width, paddle1.height}) && ball.speed_x > 0)
            ball.speed_x *= -1;
        if (CheckCollisionCircleRec((Vector2){ball.x, ball.y}, ball.radius, (Rectangle){paddle2.x, paddle2.y, paddle2.width, paddle2.height}) && ball.speed_x < 0)
            ball.speed_x *= -1;

        // Draw
        BeginDrawing();
        ClearBackground(BLACK);

        DrawLine(screen_width / 2, 0, screen_width / 2, screen_height, WHITE);
        draw_ball(&ball);
        draw_paddle(&paddle1);
        draw_paddle(&paddle2);
        DrawText(TextFormat("%i", player1_score), screen_width / 4 - 20, 20, 80, WHITE);
        DrawText(TextFormat("%i", player2_score), 3 * screen_width / 4 - 20, 20, 80, WHITE);

        if (player1_score == 5) {
            DrawText("Player 1 WINS!!!", (GetScreenWidth() - MeasureText("PLAYER 1 WINS!!!", 70)) / 2, GetScreenHeight() / 2 + 160, 70, WHITE);
            DrawText("Press R on the keyboard to restart", (GetScreenWidth() - MeasureText("Press R on the keyboard to restart", 25)), GetScreenHeight() - 25, 25, WHITE);
            reset_ball(&ball);
            ball.speed_x = 0;
            ball.speed_y = 0;
        } else if (player2_score == 5) {
            DrawText("Player 2 WINS!!!", (GetScreenWidth() - MeasureText("PLAYER 2 WINS!!!", 70)) / 2, GetScreenHeight() / 2 + 160, 70, WHITE);
            DrawText("Press R on the keyboard to restart", (GetScreenWidth() - MeasureText("Press R on the keyboard to restart", 25)), GetScreenHeight() - 25, 25, WHITE);
            reset_ball(&ball);
            ball.speed_x = 0;
            ball.speed_y = 0;
        }

        if(IsKeyPressed(KEY_R)) {
            reset_ball(&ball);
            player1_score = 0;
            player2_score = 0;
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}