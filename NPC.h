#ifndef ABRACADABRA_NPC_H
#define ABRACADABRA_NPC_H

#include <memory>
#include <string>

using namespace std;

class NPC {
protected:
    string name {"npc"};
    unsigned int damage {2};
    unsigned int health {10};
    short lvl = 1;
    unsigned int armor = 5;

private:
    bool isEnemy = true;

public:
    unsigned int GetDamage();
    unsigned int GetHealth();
    void SetHealth(unsigned int health);
    virtual void GetInfo();
    virtual void Create();
    virtual void SayDeath();
    void LvlUp();
    void Recalculate();

    friend void takeDamage(unique_ptr<NPC> npc, unsigned int damage);

    virtual ~NPC();
};

void takeDamage(unique_ptr<NPC> npc, unsigned int damage);

#endif //ABRACADABRA_NPC_H
