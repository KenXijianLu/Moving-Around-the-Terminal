#ifndef PLAYER_H
#define PLAYER_H
#include "Inventory.h"

class Room;

class Player {
    private:
        int x;
        int y;
        Inventory inventory;
    public:
        Player(int x, int y);
        int getX() const;
        int getY() const;
        void placeAt(int x, int y);
        bool hasItem(char id) const;
        bool move(char key, Room& room);
        const Inventory& getInventory() const;
};

#endif
