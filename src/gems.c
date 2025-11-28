#include <stdio.h>
#include <stdbool.h>
#include "battle.h"
#include "utils.h"
#include "gems.h"

void evaluateGems(BattleField* pField)
{
    int numCombo = 1;
    BanishInfo bi = checkBanishable(pField->gems);
    while (bi.len != 0) {
        banishGems(pField, bi, numCombo);
        numCombo++;
        shiftGems(pField->gems);

        bi = checkBanishable(pField->gems);
        if (bi.len == 0) {
            spawnGems(pField->gems);

            bi = checkBanishable(pField->gems);
            if (bi.len == 0) {
                break;
            }
        }
    }
}


BanishInfo checkBanishable(Element* gems)
{
    const int BANISH_GEMS = 3;

    for (int i = 0; i < MAX_GEMS - BANISH_GEMS + 1; i++) {
        Element targetGem = gems[i];
        int len = 1;

        if (targetGem == EMPTY) continue;
        for (int j = i + 1; j < MAX_GEMS; j++) {
            if (gems[i] == gems[j]) {
                len++;
            } else {
                break;
            }
        }
        if (len >= BANISH_GEMS) {
            BanishInfo found = {i, len, targetGem};
            return found;
        }
    }

    BanishInfo notFound = {0, 0, EMPTY};
    return notFound;
}


void banishGems(BattleField* pField, BanishInfo bi, int numCombo)
{
    for (int i = bi.pos; i < bi.pos + bi.len; i++) {
        pField->gems[i] = EMPTY;
    }
    printGems(pField->gems);

    switch (bi. element) {
        case FIRE:
        case WATER:
        case WIND:
        case EARTH:
        doAttack(pField, bi, numCombo);
        break;

        case LIFE:
        doRecover(pField, bi, numCombo);
        break;

        default:
        break;
    }
}


void shiftGems(Element* gems)
{
    int numEmpty = countGems(gems, EMPTY);

    for (int i = 0; i < MAX_GEMS - numEmpty; i++) {
        if (gems[i] == EMPTY) {
            moveGem(gems, i, MAX_GEMS - 1, false);
            i--;
        }
    }

    printGems(gems);
}


void spawnGems(Element* gems)
{
    fillGems(gems, true);
    printGems(gems);
}