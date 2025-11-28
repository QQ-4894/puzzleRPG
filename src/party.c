#include <stdio.h>
#include "party.h"
#include "battle.h"

Party organizeParty(char* playerName, Monster* monsters, int numMonsters)
{
    int sumHp = 0;
    int sumDefense = 0;

    for (int i = 0; i < numMonsters; i++) {
        sumHp += monsters[i].hp;
        sumDefense += monsters[i].defense;
    }

    int avgDefense = sumDefense / numMonsters;

    Party p = {playerName, monsters, numMonsters, sumHp, sumHp, avgDefense};
    return p;
}


void showParty(Party* pParty)
{
    printf("<パーティ編成>----\n");
    for (int i = 0; i < pParty->numMonsters; i++) {
        printMonsterName(&(pParty->monsters[i]));
        printf(" HP=%4d 攻撃=%3d 防御=%3d\n",
            pParty->monsters[i].hp,
            pParty->monsters[i].attack,
            pParty->monsters[i].defense
        );
    }
    printf("----------------\n");
}