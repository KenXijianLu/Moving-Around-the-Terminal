#include <iostream>
#include "Room.h"
#include "Player.h"
#include "Item.h"
#include "Door.h"
#include "KeyLock.h" 

using namespace std;

int main() {
    Player player(6, 3);
    Room lobby(9, 5, player);
    Room gallery(7, 5, player);

    Door door(&lobby, 8, 2, &gallery, 0, 2);
    lobby.setDoor(&door);
    gallery.setDoor(&door);

    KeyLock lock('k');
    door.setLock(&lock);

    Item keyItem('k');
    Item potion('p');
    lobby.placeItem(&keyItem, 6, 1);
    lobby.placeItem(&potion, 7, 3);

    Room* currentRoom = &lobby;
    char direction;

    cout << "Use w, a, s, d to move. Enter q to quit." << endl;
    cout << "Press Enter after each key." << endl;
    currentRoom->draw();
    player.getInventory().print();

    while (true) {
        cout << "Move: ";
        if (!(cin >> direction) || direction == 'q') {
            break;
        }

        if (!player.move(direction, *currentRoom)) {
            Room* previousRoom = currentRoom;
            Door* currentDoor = currentRoom->getDoor();

            if (currentDoor != nullptr) {
                currentRoom = currentDoor->goThrough(player, currentRoom, direction);
            }

            if (currentRoom == previousRoom) {
                cout << "You can't go that way." << endl;
            }
        }

        currentRoom->draw();
        player.getInventory().print();
    }

    return 0;
}