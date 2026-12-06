#ifndef ROOM_H
#define ROOM_H

class Item;
class Player;
class Door;


class Room {
    private:
        int width;
        int height;
        char ** map;
        const Player* player;
        Door* door;

    public:
        Room(int x, int y, const Player& player);
        ~Room();
        void placeItem(Item* item, int x, int y);
        char takeItem(int x, int y);
        void draw() const;
        bool isWall(int x, int y) const;
        bool canMove(int x, int y) const;
        void setDoor(Door* door);
        Door* getDoor() const;
};

#endif