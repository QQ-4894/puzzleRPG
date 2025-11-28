#ifndef BATTLE_H
#define BATTLE_H

#include <stdbool.h>
#include "utils.h"
#include "gems.h"
#include "monster.h"
#include "element.h"

typedef struct PARTY Party;
typedef struct MONSTER Monster;

typedef struct DUNGEON {
    Monster* monsters;
    const int numMonsters;
} Dungeon;

typedef struct BATTLE_FIELD {
    Party* pParty;
    Monster* pEnemy;
    Element gems[MAX_GEMS];
} BattleField;

int goDungeon(Party* pParty, Dungeon* pDungeon);
int doBattle(Party* pParty, Monster* pEnemy);
bool checkVolidCommand(char* command);
void doRecover(BattleField* pField, BanishInfo bi, int numCombo);
void onPlayerTurn(BattleField* pField);
void doAttack(BattleField* pField, BanishInfo bi, int numCombo);
void onEnemyTurn(BattleField* pField);
void doEnemyAttack(BattleField* pField);
void showBattleField(BattleField* pField);

#endif