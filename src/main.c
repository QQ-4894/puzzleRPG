#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "party.h"
#include "battle.h"
#include "gems.h"
#include "calc.h"
#include "utils.h"

int main(int argc, char** argv)
{
    srand((unsigned)time(NULL));

    if (argc != 2) {
        printf("エラー：プレイヤー名を指定してください\n");
        exit(1);
    }

    printf("*** Puzzle & Monsters ***\n");

    Monster partyMonsters[] = {
        {"朱雀", 150, 150, FIRE, 25, 10},
        {"青龍", 150, 150, WIND, 15, 10},
        {"白虎", 150, 150, EARTH, 20, 5},
        {"玄武", 150, 150, WATER, 20, 15}
    };

    Party party = organizeParty(argv[1], partyMonsters, 4);

    Monster dungeonMonsters[] = {
        {"スライム", 100, 100, WATER, 10, 5},
        {"ゴブリン", 200, 200, EARTH, 20, 15},
        {"オオコウモリ", 300, 300, WIND, 30, 25},
        {"ウェアウルフ", 400, 400, WIND, 40, 30},
        {"ドラゴン", 800, 800, FIRE, 50, 40}
    };

    Dungeon dungeon = {dungeonMonsters, 5};

    int victoryCount = goDungeon(&party, &dungeon);

    if (victoryCount == dungeon.numMonsters) {
        printf("*** GAME CLEARED! ***\n");
    } else {
        printf("*** GAME OVER! ***\n");
    }

    printf("倒したモンスター数=%d\n", victoryCount);
    return 0;
}