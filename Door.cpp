#include "Door.h"
#include "Room.h"
#include "Player.h"

Door::Door(Room* first, int firstX, int firstY,
           Room* second, int secondX, int secondY)
    : first(first), firstX(firstX), firstY(firstY),
      second(second), secondX(secondX), secondY(secondY), lock(nullptr) {
}

int Door::getX(const Room* room) const {
    if (room == first) {
        return firstX;
    }
    if (room == second) {
        return secondX;
    }
    return -1;
}

int Door::getY(const Room* room) const {
    if (room == first) {
        return firstY;
    }
    if (room == second) {
        return secondY;
    }
    return -1;
}

void Door::setLock(KeyLock* lock) {
    this->lock = lock;
}

KeyLock* Door::getLock() const {
    return lock;
}

Room* Door::goThrough(Player& player, Room* currentRoom, char direction) {
    if (currentRoom == nullptr || (currentRoom != first && currentRoom != second)) {
        return currentRoom;
    }

    int stepX = 0;
    int stepY = 0;

    if (direction == 'w') {
        stepY = -1;
    } else if (direction == 'a') {
        stepX = -1;
    } else if (direction == 's') {
        stepY = 1;
    } else if (direction == 'd') {
        stepX = 1;
    } else {
        return currentRoom;
    }

    // Check that the player is trying to step into this door.
    if (player.getX() + stepX != getX(currentRoom) ||
        player.getY() + stepY != getY(currentRoom)) {
        return currentRoom;
    }

    if (lock != nullptr && !lock->isUnlocked()) {
        char keyId = lock->getKeyId();
        if (player.hasItem(keyId)) {
            lock->tryKey(keyId);
        }
        if (!lock->isUnlocked()) {
            return currentRoom;
        }
    }

    // Land one step inside the other room.
    Room* otherRoom = (currentRoom == first) ? second : first;
    int nextX = getX(otherRoom) + stepX;
    int nextY = getY(otherRoom) + stepY;
    if (otherRoom == nullptr || !otherRoom->canMove(nextX, nextY)) {
        return currentRoom;
    }

    player.placeAt(nextX, nextY);
    return otherRoom;
}