#include "Item.h"

Item::Item(char id) {
    this->id = id;
    this->name = getNameFromId(id);
}

char Item::getId() const {
    return this->id;
}

const std::string& Item::getName() const {
    return this->name;
}

std::string Item::getNameFromId(char id) {
    if(id == 'k') {
        return "key";
    }
    if(id == 'c') {
        return "coin";
    }
    if(id == 'g') {
        return "gem";
    }
    if (id == 'p') {
        return "potion";
    }

    return std::string(1, id);
}