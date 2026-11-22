#ifndef ITEM_H
#define ITEM_H

#include <string>

class Item {
    private:
        char id;
        std::string name;

    public:
        Item(char id);
        char getId() const;
        const std::string& getName() const;
        static std::string getNameFromId(char id);
};

#endif