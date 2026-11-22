#include <iostream>
#include "Room.h"
#include "Player.h"
#include "Item.h"

using namespace std;

int main() {
    int rows;
    int columns;

    cout << "Enter the number of rows: ";
    if(!(cin >> rows) || rows < 5) {
        cout << "Enter a whole number of at least 5." << endl;
        return 1;
    }

    cout << "Enter the number of columns: ";
    if(!(cin >> columns) || columns < 5) {
        cout << "Enter a whole number of at least 5." << endl;
        return 1;
    }

    // Width is the # of columns; height is the # of rows.
    Player player(1, 1);
    Room room(columns, rows, player);

    Item keyItem('k');
    Item coin('c');
    Item gem('g');
    room.placeItem(&keyItem, 2, 1);
    room.placeItem(&coin, 3, 1);
    room.placeItem(&gem, 3, 2);
    char key;
    bool isRunning = true;

    cout << "Use w, a, s, d to move. Enter q to quit." << endl;
    cout << "Press Enter after each key." << endl;
    room.draw();

    while(isRunning) {
        cout << "Move: ";
        if(!(cin >> key)) {
            break;
        }

        if(key == 'q') {
            isRunning = false;
        } else {
            player.move(key, room);
            room.draw();
            player.getInventory().print();
        }
    }

    return 0;
}