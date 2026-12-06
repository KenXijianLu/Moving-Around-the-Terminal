#include "Room.h"
#include <iostream>
#include "Player.h"
#include "Item.h"
#include "Door.h"

using namespace std;

Room::Room(int x, int y, const Player& player) {
    this->player = &player;
    this->door = nullptr;
    this->width = x;
    this->height = y;

    // Allocates the row pointers then each row of characters.
    this->map = new char*[this->height];

    for(int outerCounter = 0; outerCounter < this->height; outerCounter++) {
        this->map[outerCounter] = new char[this->width];

        for(int innerCounter = 0; innerCounter < this->width; innerCounter++) {
            if(outerCounter == 0 || outerCounter == this->height - 1 ||
               innerCounter == 0 || innerCounter == this->width - 1) {
                this->map[outerCounter][innerCounter] = '#';
            } else {
                this->map[outerCounter][innerCounter] = ' ';
            }
        }
    }

    // Adds inner walls, leaving open paths and the starting space.
    for(int outerCounter = 2; outerCounter < this->height - 1; outerCounter += 2) {
        for(int innerCounter = 2; innerCounter < this->width - 1; innerCounter += 3) {
            this->map[outerCounter][innerCounter] = '#';
        }
    }
}

Room::~Room() {
    // Delete the rows before deleting the array of row pointers.
    for(int outerCounter = 0; outerCounter < this->height; outerCounter++) {
        delete[] this->map[outerCounter];
    }

    delete[] this->map;
}

bool Room::isWall(int x, int y) const {
    if (x < 0 || x >= this->width || y < 0 || y >= this->height) {
        return true;
    }

    if (this->door != nullptr &&
        this->door->getX(this) == x && this->door->getY(this) == y) {
        return true;
    }

    return this->map[y][x] == '#';
}

bool Room::canMove(int x, int y) const {
    return !this->isWall(x, y);
}

void Room::setDoor(Door* door) {
    this->door = door;
}

Door* Room::getDoor() const {
    return this->door;
}

void Room::placeItem(Item* item, int x, int y) {
    if(item != nullptr && !this->isWall(x, y) && this->map[y][x] == ' ') {
        this->map[y][x] = item->getId();
    }
}

char Room::takeItem(int x, int y) {
    if(this->isWall(x, y)) {
        return 0;
    }

    char id = this->map[y][x];
    if(id < 'a' || id > 'z') {
        return 0;
    }

    this->map[y][x] = ' ';
    return id;
}

void Room::draw() const {
    int playerX = this->player->getX();
    int playerY = this->player->getY();
    cout << endl;

    for(int outerCounter = 0; outerCounter < this->height; outerCounter++) {
        for(int innerCounter = 0; innerCounter < this->width; innerCounter++) {
            if (this->door != nullptr &&
                this->door->getX(this) == innerCounter &&
                this->door->getY(this) == outerCounter) {
                cout << '+';
            } else if (innerCounter == playerX && outerCounter == playerY) {
                cout << '@';
            } else {
                cout << this->map[outerCounter][innerCounter];
            }
        }

        cout << endl;
    }
}