#ifndef PARTY_H
#define PARTY_H

typedef struct PARTY Party;
typedef struct MONSTER Monster;

typedef struct PARTY {
    char* playerName;
    Monster* monsters;
    const int numMonsters;
    const int maxHp;
    int hp;
    const int defense;
} Party;

Party organizeParty(char* playerName, Monster* monsters, int numMonsters);
void showParty(Party* pParty);

#endif