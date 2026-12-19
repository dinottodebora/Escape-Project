#include "Player.h"
#include "Room.h"
#include "Inventory.h"
#include "Item.h"

Player::Player()
{
    this->x = 1;
    this->y = 1;
}

Player::~Player() {}


int Player::getX()
{
    return this->x;
}

int Player::getY()
{
    return this->y;
}

Inventory& Player:: getInventory(){
    return this->inventory;
}

bool Player::move(char direction, Room *room)
{

    if (direction == 'w')
    {
        if (room->canMove(this->x, this->y - 1))
        {
            this->y -= 1;
            return true;
        }
    }
    else if (direction == 'a')
    {
        if (room->canMove(this->x - 1, this->y))
        {
            this->x -= 1;
            return true;
        }
    }
    else if (direction == 'd')
    {
        if (room->canMove(this->x + 1, this->y))
        {
            this->x += 1;
            return true;
        }
    }
    else if (direction == 's')
    {
        if (room->canMove(this->x, this->y + 1))
        {
            this->y += 1;
            return true;
        }
    }

    return false;
}

void Player::getItem(Room * r, int x, int y){
    Item itemFromMap = r->takeItem(x,y);
    Item * item = new Item(itemFromMap.getId(),itemFromMap.getName());
    this->inventory.addItem(item);
}

void Player::printPlayerInventory(){
     inventory.printInventory();
}

void Player::placeAt(int x, int y){
    this->x = x;
    this->y = y;
}

bool Player::hasItem(char id){

    return inventory.hasItem(id);
}