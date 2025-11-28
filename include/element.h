#ifndef ELEMENT_H
#define ELEMENT_H

typedef enum Element {FIRE, WATER, WIND, EARTH, LIFE, EMPTY} Element;

extern const char ELEMENT_SYMBOLS[];

extern const int ELEMENT_COLORS[EMPTY + 1];

enum {MAX_GEMS = 14};

extern const double ELEMENT_BOOST[EMPTY + 1][EMPTY + 1];

#endif
