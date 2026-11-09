
#include "renderer.h"
#include "raylib.h"

#include <math.h>
#include <stddef.h>

#define SOURCE_X 130
#define SLIT_X 450
#define SCREEN_X 900
#define CENTER_Y 400

#define SCREEN_TOP 100
#define SCREEN_HEIGHT 600
#define SCREEN_WIDTH 45

static int slit_offset(const Simulation *simulation) {
    if (simulation == NULL) return 35;

    return (int)(
        35.0 * simulation->slit_distance / 0.0002
    );
}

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

static void draw_slits(const Simulation *simulation) {
    int offset = slit_offset(simulation);

    int top = CENTER_Y - offset;
    int bottom = CENTER_Y + offset;

    const int opening = 16;

    DrawRectangle(
        SLIT_X - 5,
        SCREEN_TOP,
        10,
        top - opening / 2 - SCREEN_TOP,
        GRAY
    );

    DrawRectangle(
        SLIT_X - 5,
        top + opening / 2,
        10,
        bottom - top - opening,
        GRAY
    );

    DrawRectangle(
        SLIT_X - 5,
        bottom + opening / 2,
        10,
        SCREEN_TOP + SCREEN_HEIGHT -
            bottom - opening / 2,
        GRAY
    );

    DrawText(
        "Double slit",
        SLIT_X - 55,
        720,
        20,
        RAYWHITE
    );
}

static void draw_waves(
    const Simulation *simulation,
    double animation_time
) {
    if (simulation == NULL) return;

    int offset = slit_offset(simulation);

    float spacing = (float)(
        22.0 * simulation->wavelength / 500e-9
    );

    float speed = 65.0f;

    float phase = fmodf(
        (float)animation_time * speed,
        spacing
    );

    Vector2 slit1 = {
        SLIT_X,
        CENTER_Y - offset
    };

    Vector2 slit2 = {
        SLIT_X,
        CENTER_Y + offset
    };

    /*
     * Draw only inside the region between
     * the barrier and the detection screen.
     */
    BeginScissorMode(
        SLIT_X + 6,
        SCREEN_TOP,
        SCREEN_X - SLIT_X - 6,
        SCREEN_HEIGHT
    );

    for (float radius = phase;
         radius < 650.0f;
         radius += spacing) {

        if (radius < 1.0f) continue;

        DrawCircleLines(
            (int)slit1.x,
            (int)slit1.y,
            radius,
            Fade(SKYBLUE, 0.35f)
        );

        DrawCircleLines(
            (int)slit2.x,
            (int)slit2.y,
            radius,
            Fade(YELLOW, 0.35f)
        );
    }

    EndScissorMode();
}

static void draw_screen(const Simulation *simulation) {
    if (simulation == NULL ||
        simulation->intensity == NULL) {
        return;
    }

    double maximum =
        4.0 * simulation->amplitude *
        simulation->amplitude;

    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        int simulation_y =
            y * simulation->height / SCREEN_HEIGHT;

        double intensity = simulation_get_intensity(
            simulation,
            simulation->width / 2,
            simulation_y
        );

        double normalized = 0.0;

        if (isfinite(intensity) &&
            isfinite(maximum) &&
            maximum > 0.0) {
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
            SCREEN_TOP + y,
            SCREEN_WIDTH,
            1,
            color
        );
    }

    DrawRectangleLines(
        SCREEN_X,
        SCREEN_TOP,
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        WHITE
    );

    DrawText(
        "Detection screen",
        SCREEN_X - 45,
        720,
        20,
        RAYWHITE
    );
}

void renderer_init(int width, int height) {
    InitWindow(width, height, "Double Slit Experiment");
    SetTargetFPS(60);
}

int renderer_should_close(void) {
    return WindowShouldClose();
}

void renderer_draw(
    const Simulation *simulation,
    const Controls *controls
) {
    if (simulation == NULL || controls == NULL) {
        return;
    }

    BeginDrawing();

    ClearBackground((Color){15, 18, 30, 255});

    DrawText(
        "DOUBLE SLIT EXPERIMENT",
        300, 35, 32, RAYWHITE
    );

    draw_waves(simulation, controls->animation_time);
    draw_source();
    draw_slits(simulation);
    draw_screen(simulation);
    controls_draw(controls);

    EndDrawing();
}

void renderer_close(void) {
    CloseWindow();
}
