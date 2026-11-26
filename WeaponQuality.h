#ifndef ABRACADABRA_WEAPONQUALITY_H
#define ABRACADABRA_WEAPONQUALITY_H

enum class WeaponQuality
{
    Common,
    Uncommon,
    Rare,
    Epic,
    Legendary
};

inline unsigned int QualityBonus(WeaponQuality quality)
{
    switch (quality)
    {
    case WeaponQuality::Uncommon: return 2;
    case WeaponQuality::Rare: return 5;
    case WeaponQuality::Epic: return 10;
    case WeaponQuality::Legendary: return 20;
    case WeaponQuality::Common: return 0;
    }
    return 0;
}

#endif
