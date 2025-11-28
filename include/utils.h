#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>
#include "element.h"

typedef struct MONSTER Monster;

void printMonsterName(Monster* pMonster);
void fillGems(Element* gems, bool emptyOnly);
void printGems(Element* gems);
void printGem(Element element);
void moveGem(Element* gems, int fromPos, int toPos, bool printProcess);
void swapGem(Element* gems, int pos, int step);
int countGems(Element* gems, Element target);
int blurDamage(int base, int percent);
void printCombo(int numCombo);

#endif