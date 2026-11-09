
#ifndef CONTROLS_H
#define CONTROLS_H

typedef struct {
    double wavelength_nm;
    double slit_distance_mm;
    double screen_distance_m;

    double animation_time;
    int paused;
} Controls;

void controls_init(Controls *controls);

/* Returns 1 if a physical parameter changed. */
int controls_update(Controls *controls, float delta_time);

void controls_draw(const Controls *controls);

#endif
