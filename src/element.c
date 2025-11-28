#include <stdio.h>
#include "element.h"

const char ELEMENT_SYMBOLS[] = {'$', '~', '@', '#', '&', ' '};

const int ELEMENT_COLORS[EMPTY + 1] = {1, 6, 2, 3, 5, 0};

const double ELEMENT_BOOST[EMPTY + 1][EMPTY + 1] = {
    {1.0, 0.5, 2.0, 1.0, 1.0, 1.0}, // FIRE
    {2.0, 1.0, 1.0, 0.5, 1.0, 1.0}, // WATER
    {0.5, 1.0, 1.0, 2.0, 1.0, 1.0}, // WIND
    {1.0, 2.0, 0.5, 1.0, 1.0, 1.0}, // EARTH
    {1.0, 1.0, 1.0, 1.0, 1.0, 1.0}, // LIFE
    {1.0, 1.0, 1.0, 1.0, 1.0, 1.0}  // EMPTY
};