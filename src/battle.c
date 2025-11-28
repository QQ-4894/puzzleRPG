#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "party.h"
#include "battle.h"
#include "utils.h"
#include "gems.h"
#include "calc.h"

int goDungeon(Party* pParty, Dungeon* pDungeon)
{
    printf("%sのパーティ(HP=%d)はダンジョンに到着した!\n\n", pParty->playerName, pParty->hp);
    showParty(pParty);

    int winCount = 0;
    for (int i = 0; i < pDungeon->numMonsters; i++) {
        winCount += doBattle(pParty, &(pDungeon->monsters[i]));

        if (pParty->hp <= 0) {
            printf("%sはダンジョンから逃げ出した...\n", pParty->playerName);
            break;
        } else {
            printf("%sはさらに奥へと進んだ\n\n", pParty->playerName);
            printf("=============\n\n");
        }
    }

    printf("%sはダンジョンを制覇した!\n", pParty->playerName);
    return winCount;
}


int doBattle(Party* pParty, Monster* pEnemy)
{
    printMonsterName(pEnemy);
    printf("が現れた!\n");

    BattleField field = {pParty, pEnemy};
    fillGems(field.gems, false);

    while(true) {
        onPlayerTurn(&field);
        if(pEnemy->hp <= 0) {
            printMonsterName(pEnemy);
            printf("を倒した!\n");
            return 1;
        }

        onEnemyTurn(&field);
        if (pParty->hp <= 0) {
            printf("%sは倒れた...\n", pParty->playerName);
            return 0;
        }
    }
}


void onPlayerTurn(BattleField* pField)
{
    printf("\n【%sのターン】\n", pField->pParty->playerName);
    showBattleField(pField);

    char command[3];
    do {
        printf("コマンド？>");
        scanf("%2s", command);
    } while (checkVolidCommand(command) == false);

    moveGem(pField->gems, command[0] - 'A', command[1] - 'A', true);
    evaluateGems(pField);
}


void doAttack(BattleField* pField, BanishInfo bi, int numCombo)
{
    for (int i = 0; i < pField->pParty->numMonsters; i++) {
        Monster* attacker = &(pField->pParty->monsters[i]);
        if (attacker->element == bi.element) {
            printMonsterName(attacker);
            printf("の攻撃!\n");
            printCombo(numCombo);
            printf("\n");

            int damage = calcAttackDamage(attacker, pField->pEnemy, bi, 1);

            pField->pEnemy->hp -= damage;
            printf("%sに%dのダメージ!\n", pField->pEnemy->name, damage);
        }
    }
}


void onEnemyTurn(BattleField* pField)
{
    printf("\n【%sのターン】\n", pField->pEnemy->name);
    doEnemyAttack(pField);
}

void doEnemyAttack(BattleField* pField)
{
    printMonsterName(pField->pEnemy);
    printf("の攻撃!");

    int damage = calcEnemyAttackDamage(pField->pParty, pField->pEnemy);
    pField->pParty->hp -= damage;
    printf("%dのダメージを受けた\n", damage);
}


void showBattleField(BattleField* pField)
{
    printf("------------------------\n\n");
    printf("       ");
    printMonsterName(pField->pEnemy);
    printf("\n     HP= %4d / %4d\n", pField->pEnemy->hp, pField->pEnemy->maxHp);
    printf("\n\n");
    for (int i = 0; i < pField->pParty->numMonsters; i++) {
        printMonsterName(&(pField->pParty->monsters[i]));
        printf("  ");
    }

    printf("\n");
    printf("     HP= %4d / %4d\n", pField->pParty->hp, pField->pParty->maxHp);
    printf("-------------------------\n");
    printf(" ");
    for(int i = 0; i < MAX_GEMS; i++) {
        printf("%c ", 'A' + i);
    }

    printf("\n");
    printGems(pField->gems);
    printf("-------------------------\n");
}


bool checkVolidCommand(char* c)
{
    if(strlen(c) != 2) return false;
    if(c[0] == c[1]) return false;
    if(c[0] < 'A' || c[0] > 'A' + MAX_GEMS - 1) return false;
    if(c[1] < 'A' || c[1] > 'A' + MAX_GEMS - 1) return false;
    return true;
}


void doRecover(BattleField* pField, BanishInfo bi, int numCombo)
{
    printf("%sは命の宝石を使った!\n", pField->pParty->playerName);
    printCombo(numCombo);
    printf("\n");

    int damage = calcRecoverDamage(pField, bi, numCombo);
    pField->pParty->hp += damage;
    printf("HPが%d回復した!\n", damage);
}
