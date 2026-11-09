
#include "controls.h"
#include "raylib.h"

#include <math.h>
#include <stdio.h>

#define PANEL_X 965
#define SLIDER_WIDTH 190
#define SLIDER_HEIGHT 8

static int slider_update(
    double *value,
    double minimum,
    double maximum,
    int y
) {
    Vector2 mouse = GetMousePosition();

    Rectangle area = {
        PANEL_X,
        (float)y - 12,
        SLIDER_WIDTH,
        32
    };

    if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT) ||
        !CheckCollisionPointRec(mouse, area)) {
        return 0;
    }

    double fraction =
        (mouse.x - PANEL_X) / SLIDER_WIDTH;

    if (fraction < 0.0) fraction = 0.0;
    if (fraction > 1.0) fraction = 1.0;

    double new_value =
        minimum + fraction * (maximum - minimum);

    if (fabs(new_value - *value) < 1e-9) {
        return 0;
    }

    *value = new_value;
    return 1;
}

static void slider_draw(
    const char *label,
    double value,
    double minimum,
    double maximum,
    const char *unit,
    int y
) {
    char text[100];

    snprintf(
        text, sizeof(text),
        "%s: %.2f %s",
        label, value, unit
    );

    DrawText(text, PANEL_X, y - 34, 16, RAYWHITE);

    DrawRectangle(
        PANEL_X, y,
        SLIDER_WIDTH, SLIDER_HEIGHT,
        DARKGRAY
    );

    double fraction =
        (value - minimum) / (maximum - minimum);

    int knob_x =
        PANEL_X + (int)(fraction * SLIDER_WIDTH);

    DrawRectangle(
        PANEL_X, y,
        knob_x - PANEL_X,
        SLIDER_HEIGHT,
        SKYBLUE
    );

    DrawCircle(
        knob_x,
        y + SLIDER_HEIGHT / 2,
        9,
        WHITE
    );
}

void controls_init(Controls *controls) {
    if (controls == NULL) return;

    controls->wavelength_nm = 500.0;
    controls->slit_distance_mm = 0.2;
    controls->screen_distance_m = 1.0;

    controls->animation_time = 0.0;
    controls->paused = 0;
}

int controls_update(Controls *controls, float delta_time) {
    if (controls == NULL) return 0;

    int changed = 0;

    changed |= slider_update(
        &controls->wavelength_nm,
        380.0, 750.0, 240
    );

    changed |= slider_update(
        &controls->slit_distance_mm,
        0.1, 0.5, 340
    );

    changed |= slider_update(
        &controls->screen_distance_m,
        0.5, 2.5, 440
    );

    Rectangle button = {
        PANEL_X, 510, SLIDER_WIDTH, 42
    };

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(GetMousePosition(), button)) {
        controls->paused = !controls->paused;
    }

    if (!controls->paused) {
        controls->animation_time += delta_time;
    }

    return changed;
}

void controls_draw(const Controls *controls) {
    if (controls == NULL) return;

    DrawText(
        "CONTROLS",
        PANEL_X, 130, 24, RAYWHITE
    );

    slider_draw(
        "Wavelength",
        controls->wavelength_nm,
        380.0, 750.0,
        "nm", 240
    );

    slider_draw(
        "Slit distance",
        controls->slit_distance_mm,
        0.1, 0.5,
        "mm", 340
    );

    slider_draw(
        "Screen distance",
        controls->screen_distance_m,
        0.5, 2.5,
        "m", 440
    );

    Rectangle button = {
        PANEL_X, 510, SLIDER_WIDTH, 42
    };

    DrawRectangleRec(button, DARKBLUE);
    DrawRectangleLinesEx(button, 1, SKYBLUE);

    const char *label =
        controls->paused ? "RESUME" : "PAUSE";

    int text_width = MeasureText(label, 20);

    DrawText(
        label,
        PANEL_X + (SLIDER_WIDTH - text_width) / 2,
        521,
        20,
        WHITE
    );
}
