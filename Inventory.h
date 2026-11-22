#ifndef INVENTORY_H
#define INVENTORY_H

class Item;

class Inventory {
    private:
        Item** items;
        int count;
        int capacity;

    public:
        Inventory();
        ~Inventory();

        Inventory(const Inventory&) = delete;
        Inventory& operator=(const Inventory&) = delete;

        void addItem(Item* item);
        void removeItem(char id);
        bool contains(char id) const;
        void print() const;
};

#endif