#include <iostream>
#include "library.h"
using namespace std;

int main()
{
    Source** db = nullptr;
    int size = 0;

    while (true)
    {
        cout << "\n===== LIBRARY MENU =====\n";
        cout << "1. Add source\n";
        cout << "2. Show all\n";
        cout << "3. Delete by index\n";
        cout << "4. Save\n";
        cout << "5. Load\n";
        cout << "0. Exit\n";
        cout << "Choose: ";

        int cmd;
        cin >> cmd;
        cin.ignore();

        if (cmd == 0) break;

        if (cmd == 1) {
            Source* s = new Book; 
            edit(s);
            add(db, size, s);
        }
        else if (cmd == 2) {
            for (int i = 0; i < size; i++)
                print(db[i]);
        }
        else if (cmd == 3) {
            int index;
            cout << "Enter index: ";
            cin >> index;
            cin.ignore();
            removeAt(db, size, index);
        }
        else if (cmd == 4) {
            save(db, size);
        }
        else if (cmd == 5) {
            load(db, size);
        }
    }

    for (int i = 0; i < size; i++) delete db[i];
    delete[] db;

    return 0;
}
