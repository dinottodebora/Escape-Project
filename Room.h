#ifndef ROOM_H
#define ROOM_H

#include "Player.h"
#include "Item.h"

class Door;

class Room
{
private:
    Player *player;
    char **map; // map is a variable that holds the memory address of a set of lists that hold char in it
    int width;
    int height;
    Door* door;

public:
    Room(int width, int height, Player *player);
    ~Room();
    void draw();
    bool canMove(int x, int y);
    char tileAt(int x,int y);
    void placeItem(Item * i, int x, int y);
    Item takeItem(int x, int y);
    void setDoor(Door* door);
    Door* getDoor() const;
};

#endif
