#ifndef ABRACADABRA_WEAPON_H
#define ABRACADABRA_WEAPON_H

#include <string>
#include "WeaponQuality.h"

using namespace std;

struct Weapon {
    string name {"weapon"};
    unsigned int damage {1};
    WeaponQuality quality {WeaponQuality::Common};
};

#endif //ABRACADABRA_WEAPON_H
