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

    while (rows < 5)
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
    }

    Player player;
    Room room(columns, rows, &player);


    Item key('k',"key");
    bool isKeyInMap = false;

    while (isKeyInMap == false){
        int kx = 1 + rand() % (columns - 2); //generates a random number for x position inside the walls
        int ky = 1 + rand() % (rows - 2); //generates a random number for y position inside the walls
        if (!(kx == 1 && ky == 1) && room.tileAt(kx, ky) == ' '){
            room.placeItem(&key, kx, ky);
            isKeyInMap = true;
        }
    }

    Item potion('p',"potion");
    bool isPotionInMap = false;

    while (isPotionInMap == false){
        int px = 1 + rand() % (columns - 2); 
        int py = 1 + rand() % (rows - 2); 
        if (!(px == 1 && py == 1) && room.tileAt(px, py) == ' '){
            room.placeItem(&potion, px, py);
            isPotionInMap = true;
        }
    }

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
