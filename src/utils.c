#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "battle.h"
#include "utils.h"
#include "element.h"

void printMonsterName(Monster* pMonster)
{
    char symbol = ELEMENT_SYMBOLS[pMonster->element];

    printf("\x1b[3%dm", ELEMENT_COLORS[pMonster->element]);
    printf("%c%s%c", symbol, pMonster->name, symbol);
    printf("\x1b[0m");
}


void fillGems(Element* gems, bool emptyOnly)
{
    for (int i = 0; i < MAX_GEMS; i++) {
        if(!emptyOnly || gems[i] == EMPTY) {
            gems[i] = rand() % EMPTY;
        }
    }
}


void printGems(Element* gems)
{
    for (int i = 0; i < MAX_GEMS; i++) {
        printf(" ");
        printGem(gems[i]);
    }
    printf("\n");
}


void printGem(Element e)
{
    printf("\x1b[30m");
    printf("\x1b[4%dm", ELEMENT_COLORS[e]);
    printf("%c", ELEMENT_SYMBOLS[e]);
    printf("\x1b[0m");
}


void moveGem(Element* gems, int fromPos, int toPos, bool printProcess)
{
    int step = (toPos > fromPos) ? 1 : -1;

    printGems(gems);
    for (int i = fromPos; i != toPos; i += step) {
        swapGem(gems, i , step);
        printGems(gems);
    }
}


void swapGem(Element* gems, int pos, int step)
{
    Element buf = gems[pos];
    gems[pos] = gems[pos + step];
    gems[pos + step] = buf;
}


int countGems(Element* gems, Element target)
{
    int num = 0;
    for (int i = 0; i < MAX_GEMS; i++) {
        if (gems[i] == target) num++;
    }
    return num;
}


int blurDamage(int base, int percent)
{
    int r = rand() % (percent * 2 + 1) - percent + 100;
    return base * r / 100;
}


void printCombo(int numCombo)
{
    if (numCombo > 1) {
        printf("\x1b[37m\x1b[41m");
        printf("%d COMBO!", numCombo);
        printf("\x1b[0m");
    }
}