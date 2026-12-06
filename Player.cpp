#include "Player.h"
#include "Room.h"
#include "Item.h"

Player::Player(int x, int y) {
    this->x = x;
    this->y = y;
}

int Player::getX() const {
    return this->x;
}

int Player::getY() const {
    return this->y;
}

bool Player::move(char key, Room& room) {
    int nextX = this->x;
    int nextY = this->y;

    if(key == 'w') {
        nextY--;
    } else if(key == 'a') {
        nextX--;
    } else if(key == 's') {
        nextY++;
    } else if(key == 'd') {
        nextX++;
    } else {
        return false;
    }

    // Keep current position if next space is a wall.
    if(room.isWall(nextX, nextY)) {
        return false;
    }

    this->x = nextX;
    this->y = nextY;

    char id = room.takeItem(this->x, this->y);
    if(id != 0) {
        this->inventory.addItem(new Item(id));
    }

    return true;
}

const Inventory& Player::getInventory() const {
    return this->inventory;
}

void Player::placeAt(int x, int y) {
    this->x = x;
    this->y = y;
}

bool Player::hasItem(char id) const {
    return this->inventory.contains(id);
}