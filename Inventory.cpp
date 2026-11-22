#include "Inventory.h"
#include "Item.h"
#include <iostream>

using namespace std;

Inventory::Inventory() {
    this->capacity = 2;
    this->count = 0;
    this->items = new Item*[this->capacity];
}

Inventory::~Inventory() {
    for(int i = 0; i < this->count; i++) {
        delete this->items[i];
    }
    delete[] this->items;
}

void Inventory::addItem(Item* item) {
    if(this->count == this->capacity) {
        int newCapacity = this->capacity * 2;
        Item** newItems = new Item*[newCapacity];

        for(int i = 0; i < this->count; i++) {
            newItems[i] = this->items[i];
        }

        delete[] this->items;
        this->items = newItems;
        this->capacity = newCapacity;
    }

    this->items[this->count] = item;
    this->count++;
}

void Inventory::removeItem(char id) {
    for(int i = 0; i < this->count; i++) {
        if(this->items[i]->getId() == id) {
            delete this->items[i];

            for(int j = i; j < this->count - 1; j++) {
                this->items[j] = this->items[j + 1];
            }

            this->count--;
            return;
        }
    }
}

bool Inventory::contains(char id) const {
    for(int i = 0; i < this->count; i++) {
        if(this->items[i]->getId() == id) {
            return true;
        }
    }

    return false;
}

void Inventory::print() const {
    cout << "Carrying: ";

    if(this->count == 0) {
        cout << "nothing";
    }

    for(int i = 0; i < this->count; i++) {
        if(i > 0) {
            cout << ", ";
        }
        cout << this->items[i]->getName();
    }

    cout << endl;
}