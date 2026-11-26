#ifndef ABRACADABRA_SPELL_H
#define ABRACADABRA_SPELL_H

#include <string>
#include "WeaponQuality.h"

using namespace std;

struct Spell {
    string name {"spell"};
    unsigned int damage {1};
    WeaponQuality quality {WeaponQuality::Common};
};

#endif //ABRACADABRA_SPELL_H
