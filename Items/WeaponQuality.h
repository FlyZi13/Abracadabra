#pragma once

#include <iterator>

enum class WeaponQuality
{
    Common,
    Uncommon,
    Rare,
    Epic,
    Legendary
};

inline constexpr const char* qualityNames[] = {"Обычное", "Необычное", "Редкое", "Эпическое", "Легендарное"};

inline const char* QualityName(WeaponQuality quality)
{
    auto index = static_cast<unsigned int>(quality);
    return index < std::size(qualityNames) ? qualityNames[index] : "Неизвестно";
}

inline unsigned int QualityBonus(WeaponQuality quality)
{
    switch (quality)
    {
    case WeaponQuality::Uncommon:
        return 2;
    case WeaponQuality::Rare:
        return 5;
    case WeaponQuality::Epic:
        return 10;
    case WeaponQuality::Legendary:
        return 20;
    case WeaponQuality::Common:
        return 0;
    }
    return 0;
}
