#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Room.h"
#include "Player.h"
#include "Inventory.h"
#include "Item.h"
#include "Door.h"
#include "KeyLock.h"

using namespace std;

int main()
{

    srand(time(0));

    //int rows = 0;
    //int columns = 0;

    cout << "Controls: " << endl;
    cout << "w : up " << endl;
    cout << "a : left " << endl;
    cout << "s : down " << endl;
    cout << "d : right " << endl;
    cout << endl;

    /*while (rows < 5)
    {
        cout << "Enter the number of rows: ";
        cin >> rows;
        cout << endl;

        if (rows < 5)
        {
            cout << "The map requires minimum of 5 rows. Try again. " << endl;
        }
    }

    while (columns < 5)
    {
        cout << "Enter the number of columns: ";
        cin >> columns;

        if (columns < 5)
        {
            cout << "The map requires minimum of 5 columns. Try again. " << endl;
        }
    }*/

    Player player;
    //Room room(columns, rows, &player);

    Room lobby(9, 5, &player);
    Room gallery(7, 5, &player);
    Door door(&lobby, 8, 2, &gallery, 0, 2);
    KeyLock doorLock('k');
    door.setLock(&doorLock);
    lobby.setDoor(&door);
    gallery.setDoor(&door);


    Room* currentRoom = &lobby;

    Item key('k',"key");
    bool isKeyInMap = false;

    while (isKeyInMap == false){
        int kx = 1 + rand() % 7;
        int ky = 1 + rand() % 3;
        if (!(kx == 1 && ky == 1) && lobby.tileAt(kx, ky) == ' '){
            lobby.placeItem(&key, kx, ky);
            isKeyInMap = true;
        }
    }

    Item potion('p',"potion");
    bool isPotionInMap = false;

    while (isPotionInMap == false){
        int px = 1 + rand() % 7;
        int py = 1 + rand() % 3;
        if (!(px == 1 && py == 1) && lobby.tileAt(px, py) == ' '){
            lobby.placeItem(&potion, px, py);
            isPotionInMap = true;
        }
    }

    bool isRunning = true;

    cout << endl;


    while (isRunning)
    {
        currentRoom->draw();
        
        char input;

        cout << endl
             << endl
             << "Type a key to move or q to quit: ";
        cin >> input;

        cout << endl;
        cout << endl;

        if (input == 'q')
        {   cout << " Done! ";
            isRunning = false;
        }
        else
        {
            bool playerMoved = player.move(input, currentRoom);

            if (playerMoved == false)
            {
                Door* door = currentRoom->getDoor();
                Room* nextRoom = currentRoom;

                if (door != nullptr)
                {
                    nextRoom = door->goThrough(player, currentRoom, input);
                }

                if (nextRoom == currentRoom)
                {
                    cout << "You can't go that way." << endl;
                }
                else
                {
                    currentRoom = nextRoom;
                }
            }

            // player and item overlap on the tile before the item get picked up, so getX and getY from player class also returns the item location
            if (currentRoom->tileAt(player.getX(), player.getY()) == 'k' || currentRoom->tileAt(player.getX(), player.getY()) == 'p')
            {
                player.getItem(currentRoom, player.getX(), player.getY());
                cout << "New item added!" << endl;
                // getItem adds item into the inventory
            }

            cout << "Inventory :";
            cout << endl;
            player.printPlayerInventory();

            cout << endl;
            cout << endl;
        }
    }
}