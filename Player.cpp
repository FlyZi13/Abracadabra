#include "Player.h"

using namespace std;

void Player::Create(unique_ptr<NPC> character) {
    currentCharacter = move(character);
    currentCharacter->Create();
}

unique_ptr<NPC> Player::GetCharacter() {
    return move(currentCharacter);
}

void Player::GetInfo() {
    currentCharacter->GetInfo();
}
