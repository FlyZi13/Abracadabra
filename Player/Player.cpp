#include "Player/Player.h"
#include <utility>
#include <fstream>
#include "Characters/CharacterFactory.h"

using namespace std;

void Player::Create(unique_ptr<NPC> character)
{
    currentCharacter = std::move(character);
}

unique_ptr<NPC> Player::GetCharacter()
{
    return std::move(currentCharacter);
}

NPC* Player::PeekCharacter() const
{
    return currentCharacter.get();
}

void Player::GetInfo()
{
    if (currentCharacter)
        currentCharacter->GetInfo();
}

bool Player::Save(const std::string& filename) const
{
    if (!currentCharacter)
        return false;

    std::ofstream file(filename, std::ios::trunc);
    if (!file)
        return false;

    file << "ABRACADABRA_SAVE_V1\n" << static_cast<int>(currentCharacter->GetCharacterClass()) << '\n';
    currentCharacter->Save(file);
    file.close();
    return static_cast<bool>(file);
}

bool Player::Load(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file)
        return false;

    std::string version;
    int type = -1;
    if (!(file >> version >> type) || version != "ABRACADABRA_SAVE_V1" || type < 0 || type > 2)
        return false;

    auto character = CreateCharacter(type, "");
    if (!character || !character->Load(file))
        return false;

    currentCharacter = std::move(character);
    return true;
}
