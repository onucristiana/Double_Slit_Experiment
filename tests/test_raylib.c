#include "raylib.h"

int main(void) {
    InitWindow(1200, 800, "Double Slit Experiment");

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        DrawText("Double Slit Experiment", 400, 350, 30, GREEN);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}