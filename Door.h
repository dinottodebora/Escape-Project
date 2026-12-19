#ifndef DOOR_H
#define DOOR_H
#include "KeyLock.h"

class Room;
class Player;


class Door{
    private:
        Room* firstRoom;
        int firstX;
        int firstY;

        Room* secondRoom;
        int secondX;
        int secondY;

        KeyLock* lock;

    public:
        Door (Room* first, int firstX, int firstY, Room* second, int secondX, int secondY);
        int getX(const Room* room) const;
        int getY(const Room* room) const;
        Room* goThrough(Player& player, Room* currentRoom, char direction);
        void setLock(KeyLock* lock);
        KeyLock* getLock() const;
};

#endif
