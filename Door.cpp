#include "Player.h"
#include "Room.h"
#include "Door.h"


Door::Door(Room* first, int firstX, int firstY, Room* second, int secondX, int secondY):
    firstRoom(first), firstX(firstX), firstY(firstY), secondRoom(second), secondX(secondX), secondY(secondY), lock(nullptr) {}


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

Room* Door::goThrough(Player& player, Room* currentRoom, char direction)
{
    if (currentRoom == nullptr)
    {
        return currentRoom; // avoids crashing
    }

    // location of the door in the map
    int doorX = getX(currentRoom);
    int doorY = getY(currentRoom);

    if (doorX == -1 || doorY == -1)
    {
        return currentRoom;
    }

    int stepX = 0;
    int stepY = 0;

    if (direction == 'w')
    {
        stepY = -1;
    }
    else if (direction == 'a')
    {
        stepX = -1;
    }
    else if (direction == 's')
    {
        stepY = 1;
    }
    else if (direction == 'd')
    {
        stepX = 1;
    }
    else
    {
        return currentRoom;
    }

    int targetX = player.getX() + stepX; // current x plus a step
    int targetY = player.getY() + stepY; // current y plus a step

    if (targetX != doorX || targetY != doorY)
    {
        return currentRoom;
    }

    Room* otherRoom = nullptr;


    if (currentRoom == this->firstRoom)
    {
        otherRoom = this->secondRoom;
    }
    else if (currentRoom == this->secondRoom)
    {
        otherRoom = this->firstRoom;
    }
    else
    {
        return currentRoom;
    }

    if (otherRoom == nullptr)
    {
        return currentRoom;
    }

    if (lock != nullptr && !lock->isUnlocked())
    {
        if (player.hasItem(lock->getKeyId()))
        {
            lock->tryKey(lock->getKeyId());
        }

        if (!lock->isUnlocked())
        {
            return currentRoom;
        }
    }

    int exitDoorX = getX(otherRoom);
    int exitDoorY = getY(otherRoom);

    if (exitDoorX == -1 || exitDoorY == -1)
    {
        return currentRoom;
    }

    player.placeAt(exitDoorX + stepX, exitDoorY + stepY);
    
    return otherRoom;
}

void Door::setLock(KeyLock* lock)
{
    this->lock = lock;
}

KeyLock* Door::getLock() const
{
    return this->lock;
}