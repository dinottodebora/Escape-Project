#include "Player.h"
#include "Room.h"
#include "Door.h"


Door::Door(Room* first, int firstX, int firstY, Room* second, int secondX, int secondY):
    firstRoom(first),firstX(firstX),firstY(firstY),secondRoom(second),secondX(secondX),secondY(secondY) {}


int Door::getX(const Room* room) const {
    if (room == firstRoom){
        return firstX;
    }
    if (room == secondRoom){
        return secondX;
    }
    return -1;
}

int Door::getY(const Room* room) const {
    if (room == firstRoom){
        return firstY;
    }
    if (room == secondRoom){
        return secondY;
    }
    return -1;
}

