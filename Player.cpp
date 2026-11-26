#include "Player.h"

using namespace std;

void Player::Create(unique_ptr<NPC> character) {
    currentCharacter = move(character);
}

unique_ptr<NPC> Player::GetCharacter() {
    return move(currentCharacter);
}

NPC* Player::PeekCharacter() const {
    return currentCharacter.get();
}

void Player::GetInfo() {
    currentCharacter->GetInfo();
}
