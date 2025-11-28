#include <stdio.h>
#include "battle.h"
#include "party.h"
#include "gems.h"
#include "utils.h"
#include "calc.h"

int calcEnemyAttackDamage(Party* pParty, Monster* pEnemy)
{
    int damage = blurDamage(pEnemy->attack - pParty->defense, 10);
    if (damage <= 0) damage = 1;
    return damage;
}


int calcAttackDamage(Monster* pAttackMonster, Monster* pEnemy, BanishInfo bi, int numCombo)
{
    int damage = (pAttackMonster->attack - pEnemy->defense) * ELEMENT_BOOST[pAttackMonster->element][pEnemy->element];
    for (int j = 0; j < bi.len - 2 + numCombo; j++) {
        damage *= 1.25;
    }
    damage = blurDamage(damage, 10);
    if (damage <= 0) damage = 1;
    return damage;
}


int calcRecoverDamage(BattleField* pField, BanishInfo bi, int numCombo)
{
    int damage = 20;
    int boost = bi.len - 2 + numCombo;
    for (int i = 0; i < boost; i++) {
        damage *= 1.25;
    }
    damage = blurDamage(damage, 10);

    int recoverble = pField->pParty->maxHp - pField->pParty->hp;
    if (recoverble < damage) {
        damage = recoverble;
    }

    return damage;
}