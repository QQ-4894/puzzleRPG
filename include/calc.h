#ifndef CALC_H
#define CALC_H

#include "party.h"
#include "battle.h"
#include "gems.h"

typedef struct PARTY Party;
typedef struct MONSTER Monster;
typedef struct BATTLE_FIELD BattleField;
typedef struct BATTLE_INFO BattleInfo;

int calcEnemyAttackDamage(Party* pParty, Monster* pEnemy);
int calcAttackDamage(Monster* pAttackMonster, Monster* pEnemy, BanishInfo bi, int numCombo);
int calcRecoverDamage(BattleField* pField, BanishInfo bi, int numCombo);

#endif