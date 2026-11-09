
#include "renderer.h"
#include "raylib.h"

#include <stddef.h>
#include <math.h>

#define WINDOW_WIDTH 1200
#define WINDOW_HEIGHT 800

#define SOURCE_X 130
#define SLIT_X 450
#define SCREEN_X 900

#define CENTER_Y 400
#define SLIT_GAP 70
#define SLIT_OPENING 16

static void draw_source(void) {
    DrawCircle(SOURCE_X, CENTER_Y, 12, RED);

    DrawText(
        "Light source",
        SOURCE_X - 45,
        CENTER_Y + 25,
        18,
        RAYWHITE
    );
}

static void draw_slits(void) {
    int top = CENTER_Y - SLIT_GAP / 2;
    int bottom = CENTER_Y + SLIT_GAP / 2;

    Color barrier = GRAY;

    DrawRectangle(
        SLIT_X - 5,
        100,
        10,
        top - SLIT_OPENING / 2 - 100,
        barrier
    );

    DrawRectangle(
        SLIT_X - 5,
        top + SLIT_OPENING / 2,
        10,
        SLIT_GAP - SLIT_OPENING,
        barrier
    );

    DrawRectangle(
        SLIT_X - 5,
        bottom + SLIT_OPENING / 2,
        10,
        700 - bottom - SLIT_OPENING / 2,
        barrier
    );

    DrawText(
        "Double slit",
        SLIT_X - 55,
        720,
        20,
        RAYWHITE
    );
}

static void draw_screen(const Simulation *simulation) {
    if (simulation == NULL || simulation->intensity == NULL) {
        return;
    }

    int screen_height = 600;
    int screen_top = CENTER_Y - screen_height / 2;
    int screen_width = 45;

    for (int y = 0; y < screen_height; y++) {
        int simulation_y =
            y * simulation->height / screen_height;

        double intensity = simulation_get_intensity(
            simulation,
            simulation->width / 2,
            simulation_y
        );

        if (!isfinite(intensity)) {
            intensity = 0.0;
        }

        /*
         * For two equal coherent sources,
         * the maximum theoretical intensity is 4*A*A.
         */
        double maximum =
            4.0 * simulation->amplitude * simulation->amplitude;

        double normalized = 0.0;

        if (maximum > 0.0 && isfinite(maximum)) {
            normalized = intensity / maximum;
        }

        if (normalized < 0.0) normalized = 0.0;
        if (normalized > 1.0) normalized = 1.0;

        unsigned char brightness =
            (unsigned char)(255.0 * normalized);

        Color color = {
            brightness,
            brightness,
            0,
            255
        };

        DrawRectangle(
            SCREEN_X,
            screen_top + y,
            screen_width,
            1,
            color
        );
    }

    DrawRectangleLines(
        SCREEN_X,
        screen_top,
        screen_width,
        screen_height,
        RAYWHITE
    );

    DrawText(
        "Detection screen",
        SCREEN_X - 45,
        720,
        20,
        RAYWHITE
    );
}

static void draw_connections(void) {
    DrawLine(
        SOURCE_X,
        CENTER_Y,
        SLIT_X,
        CENTER_Y,
        Fade(RED, 0.5f)
    );

    DrawLine(
        SLIT_X,
        CENTER_Y - SLIT_GAP / 2,
        SCREEN_X,
        CENTER_Y - 150,
        Fade(YELLOW, 0.35f)
    );

    DrawLine(
        SLIT_X,
        CENTER_Y + SLIT_GAP / 2,
        SCREEN_X,
        CENTER_Y + 150,
        Fade(YELLOW, 0.35f)
    );
}

void renderer_init(int width, int height) {
    InitWindow(width, height, "Double Slit Experiment");
    SetTargetFPS(60);
}

int renderer_should_close(void) {
    return WindowShouldClose();
}

void renderer_draw(const Simulation *simulation) {
    BeginDrawing();

    ClearBackground((Color){15, 18, 30, 255});

    DrawText(
        "DOUBLE SLIT EXPERIMENT",
        340, 35, 32, RAYWHITE
    );

    draw_connections();
    draw_source();
    draw_slits();
    draw_screen(simulation);

    EndDrawing();
}

void renderer_close(void) {
    CloseWindow();
}
