#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include "Inventory.h"

class Room;

class Player
{
private:
    int x;
    int y;
    Room *room;
    Inventory inventory;
    

public:
    Player();
    ~Player();
    int getX();
    int getY();
    Inventory& getInventory();
    bool move(char direction, Room * room);
    void getItem(Room * r, int x,int y);
    void printPlayerInventory();
    void placeAt(int x, int y);
    bool hasItem(char id);
};

#endif