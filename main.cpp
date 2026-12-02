#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Room.h"
#include "Player.h"
#include "Inventory.h"
#include "Item.h"

using namespace std;

int main()
{

    srand(time(0));

    int rows = 0;
    int columns = 0;

    cout << "Controls: " << endl;
    cout << "w : up " << endl;
    cout << "a : left " << endl;
    cout << "s : down " << endl;
    cout << "d : right " << endl;
    cout << endl;

    while (rows < 3)
    {
        cout << "Enter the number of rows: ";
        cin >> rows;
        cout << endl;

        if (rows < 3)
        {
            cout << "The map requires minimum of 3 rows. Try again. " << endl;
        }
    }

    while (columns < 3)
    {
        cout << "Enter the number of columns: ";
        cin >> columns;

        if (columns < 3)
        {
            cout << "The map requires minimum of 3 columns. Try again. " << endl;
        }
    }

    Player player;
    Room room(columns, rows, &player);


    Item key('k',"key");
    room.placeItem(&key,2,2);

    Item potion('p',"potion");
    room.placeItem(&potion,4,4);

    bool isRunning = true;

    cout << endl;

    while (isRunning)
    {
        room.draw();
        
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
            player.move(input, &room);
            //player and item overlap on the tile before the item get picked up, so getX and getY from player class also returns the item location
            if (room.tileAt(player.getX(),player.getY()) == 'k'|| room.tileAt(player.getX(),player.getY()) == 'p' ){
                player.getItem(&room, player.getX(), player.getY());
                cout << "New item added!" << endl;
                //getItem adds item into the inventory
            }
            cout << "Inventory :" ;
            cout << endl;
            player.printPlayerInventory();
            
        
            cout << endl;
            cout << endl;
        }
    }

    return 0;
}
