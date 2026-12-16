#include "Player.h"
#include <utility>

using namespace std;

void Player::Create(unique_ptr<NPC> character) {
    currentCharacter = std::move(character);
}

unique_ptr<NPC> Player::GetCharacter() {
    return std::move(currentCharacter);
}

NPC* Player::PeekCharacter() const {
    return currentCharacter.get();
}

void Player::GetInfo() {
    currentCharacter->GetInfo();
}
