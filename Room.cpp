#include <iostream>
#include <cstdlib>
#include "Room.h"
#include "Player.h"
#include "Item.h"
#include "Door.h"
using namespace std;

Room::Room(int width, int height, Player *player)
{ // Player * player tracks the player

    // x is the number of rows, y is the number of columns
  
    this->player = player;
    this->width = width;
    this->height = height;
    this->map = new char *[height];
    this->door = nullptr;

    for (int outerCounter = 0; outerCounter < height; outerCounter++)
    {
        this->map[outerCounter] = new char[width]; 
        for (int innerCounter = 0; innerCounter < width; innerCounter++)
        { 
            if (outerCounter == 0 || outerCounter == (height - 1) || innerCounter == 0 || innerCounter == (width - 1))
            {
                this->map[outerCounter][innerCounter] = '#';
            }
            else if (rand() % 8 == 0 && outerCounter > 1 && outerCounter < (height - 2) && innerCounter > 1 && innerCounter < (width - 2))
            { // create inside walls randonly
                this->map[outerCounter][innerCounter] = '#';
            }
            else
            {
                this->map[outerCounter][innerCounter] = ' ';
            }
        }
    }
}

Room::~Room()
{
    for (int outerCounter = 0; outerCounter < height; outerCounter++)
    {
        delete[] this->map[outerCounter];
    }
    delete[] this->map;
}

bool Room::canMove(int x, int y)
{   
    if ( x < 0 || x >= this->width || y < 0 || y >= height || map[y][x] == '#'){
        return false;
    }
    if (this->door != nullptr && x == this->door->getX(this) && y == this->door->getY(this))
    {
        return false;
    }
    return true;
}

void Room::draw()
{
    for (int outerCounter = 0; outerCounter < height; outerCounter++)
    {
        for (int innerCounter = 0; innerCounter < width; innerCounter++)
        {
            if (this->player->getX() == innerCounter && this->player->getY() == outerCounter)
            {
                cout << '@';
            }
            else if (this->door != nullptr &&
                     innerCounter == this->door->getX(this) &&
                     outerCounter == this->door->getY(this))
            {
                cout << '+';
            }
            else
            {
                cout << this->map[outerCounter][innerCounter];
            }
        }
        cout << endl;
    }
}


void Room::placeItem(Item *i, int x, int y)
{
    this->map[y][x] = i->getId();
}

Item Room::takeItem(int x, int y)
{
    Item newItem(this->map[y][x], Item::getNameFromId(this->map[y][x]));
    this->map[y][x] = ' ';
    return newItem;
}

char Room::tileAt(int x, int y)
{
    return this->map[y][x];
}

void Room::setDoor(Door* door){
    this->door = door;
}

Door* Room::getDoor() const {
    return this->door;
}
