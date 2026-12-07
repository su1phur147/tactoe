#include <raylib.h>

#define WINDOW_W 540
#define WINDOW_H 320

int main()
{
    InitWindow(WINDOW_W, WINDOW_H, "tactoe");

    SetTargetFPS(30);

    while (!WindowShouldClose())
    {
        BeginDrawing();

        DrawText("Hello", 200, 160, 16, BLACK);
        ClearBackground(RAYWHITE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}