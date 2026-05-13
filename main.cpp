#include "raylib.h"

const int SCREEN_W = 900;
const int SCREEN_H = 600;

int main() {
    bool onTitleScreen = true;

    float blinkTimer   = 0.0f;
    bool  showPrompt   = true;

    float playerX      = 430.0f;
    float playerY      = 490.0f;
    const float SPEED  = 180.0f;

    int playerHP       = 100;
    int playerMaxHP    = 100;
    int playerGold     = 0;


    InitWindow(SCREEN_W, SCREEN_H, "Dungeon Screen");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        float delta = GetFrameTime();


        if (onTitleScreen) {
            blinkTimer += delta;
            if (blinkTimer >= 0.6f) {
                showPrompt  = !showPrompt;
                blinkTimer  = 0.0f;
            }
            if (IsKeyPressed(KEY_ENTER)) {
                onTitleScreen = false;
            }
        }

        if (onTitleScreen) {

            if (showPrompt)
                DrawText("Press ENTER to begin", 285, 540, 22, LIGHTGRAY);
        }
        else {
            if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    playerY -= SPEED * delta;
            if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  playerY += SPEED * delta;
            if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  playerX -= SPEED * delta;
            if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) playerX += SPEED * delta;

            if (playerX < 20)            playerX = 20;
            if (playerX > SCREEN_W - 40) playerX = SCREEN_W - 40;
            if (playerY < 60)            playerY = 60;
            if (playerY > SCREEN_H - 60) playerY = SCREEN_H - 60;


            DrawRectangle(0, 40, SCREEN_W, SCREEN_H - 40, {30, 20, 15, 255});

            DrawRectangle(0,  0, SCREEN_W, 40,  DARKGRAY);
            DrawRectangle(0,  SCREEN_H - 20, SCREEN_W, 20, DARKGRAY);
            DrawRectangle(0,  0, 20, SCREEN_H, DARKGRAY);
            DrawRectangle(SCREEN_W - 20, 0, 20, SCREEN_H, DARKGRAY);

            DrawRectangle((int)playerX, (int)playerY, 24, 24, {100, 180, 255, 255});
            DrawRectangleLines((int)playerX, (int)playerY, 24, 24, WHITE);
        }



        BeginDrawing();
        ClearBackground(BLACK);

        DrawRectangle(0, 0, SCREEN_W, SCREEN_H / 2, {10, 5, 30, 255});      // deep night sky
        DrawRectangle(0, SCREEN_H / 2, SCREEN_W, SCREEN_H / 2, {20, 12, 8, 255}); // dark ground

        DrawCircle(80,  40,  2, RAYWHITE);
        DrawCircle(200, 70,  2, RAYWHITE);
        DrawCircle(350, 25,  3, RAYWHITE);

        DrawCircle(120, 30,  3, RAYWHITE);
        DrawCircle(100, 50,  3, RAYWHITE);
        DrawCircle(135, 60,  3, RAYWHITE);
        DrawCircle(185, 90,  3, RAYWHITE);
        DrawCircle(153, 36,  3, RAYWHITE);


        DrawCircle(750, 80, 40, {230, 230, 200, 255});   // moon
        DrawCircle(770, 65, 38, {10, 5, 30, 255});        // shadow circle that creates crescent shape

        DrawText("SHADOW KEEP",       180, 60,  52, {200, 160, 255, 255});
        DrawText("SHADOW KEEP",       182, 62,  52, {100, 50,  180, 255});  // shadow offset

        DrawText("Press ENTER to begin", 285, 540, 22, LIGHTGRAY);


        DrawRectangle(10, 8, 200, 22, DARKGRAY);
        int hpBarWidth = (int)(200.0f * playerHP / playerMaxHP);
        DrawRectangle(10, 8, hpBarWidth, 22, {60, 180, 60, 255});
        DrawRectangleLines(10, 8, 200, 22, WHITE);
        DrawText(TextFormat("HP: %d / %d", playerHP, playerMaxHP), 15, 10, 18, WHITE);

        DrawText(TextFormat("Gold: %d", playerGold), 720, 10, 20, GOLD);

        DrawText("WASD = move   ESC = quit", 280, SCREEN_H - 18, 16, DARKGRAY);
        EndDrawing();

    }
    CloseWindow();
    return 0;
}