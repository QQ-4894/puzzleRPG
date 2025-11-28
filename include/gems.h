#ifndef GEMS_H
#define GEMS_H

#include "element.h"

typedef struct BATTLE_FIELD BattleField;
typedef struct BATTLE_INFO BattleInfo;

typedef struct BANISH_INFO {
    int pos;
    int len;
    Element element;
} BanishInfo;

void evaluateGems(BattleField* pField);
BanishInfo checkBanishable(Element* gems);
void banishGems(BattleField* pField, BanishInfo bi, int numCombo);
void shiftGems(Element* gems);
void spawnGems(Element* gems);

#endif