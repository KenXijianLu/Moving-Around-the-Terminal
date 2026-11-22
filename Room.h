#ifndef ROOM_H
#define ROOM_H

class Item;
class Player;


class Room {
    private:
        int width;
        int height;
        char ** map;
        const Player* player;

    public:
        Room(int x, int y, const Player& player);
        void placeItem(Item* item, int x, int y);
        char takeItem(int x, int y);
        void draw() const;
        bool isWall(int x, int y) const;
};

#endif