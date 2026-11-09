
#ifndef RENDERER_H
#define RENDERER_H

#include "../services/simulation.h"

//Opens the graphical window.
void renderer_init(int width, int height);


//Draws the complete experiment.
void renderer_draw(const Simulation *simulation);


//Returns 1 when the user wants to close the window.
int renderer_should_close(void);


//Closes the graphical window.
void renderer_close(void);

#endif
