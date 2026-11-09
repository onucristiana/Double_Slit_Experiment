
#ifndef RENDERER_H
#define RENDERER_H

#include "../services/simulation.h"
#include "../ui/controls.h"

void renderer_init(int width, int height);

void renderer_draw(
    const Simulation *simulation,
    const Controls *controls
);

int renderer_should_close(void);

void renderer_close(void);

#endif
