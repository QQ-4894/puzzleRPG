#ifndef MONSTER_H
#define MONSTER_H

#include "utils.h"
#include "element.h"

typedef struct MONSTER {
    char* name;
    int hp;
    int maxHp;
    Element element;
    int attack;
    int defense;
} Monster;

#endif
