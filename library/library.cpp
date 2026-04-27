#include "library.h"
#include <fstream>
void print(Source* s)
{
    cout << "\n========== ";
    if (s->type == 1) cout << "BOOK";
    if (s->type == 2) cout << "MAGAZINE";
    if (s->type == 3) cout << "NEWSPAPER";
    cout << " ==========\n";

    cout << "Title: " << s->title << endl;

    if (s->type == 1) {
        Book* b = (Book*)s;
        cout << "Author: " << b->author << endl;
        cout << "Category: " << b->category << endl;
    }
    else if (s->type == 2) {
        Magazine* m = (Magazine*)s;
        cout << "Year: " << m->year << endl;
    }
    else if (s->type == 3) {
        Newspaper* n = (Newspaper*)s;
        cout << "Year: " << n->year << endl;
    }
}

void edit(Source*& s)
{
    cout << "Enter type (1-book, 2-magazine, 3-newspaper): ";
    cin >> s->type;
    cin.ignore();

    cout << "Enter title: ";
    cin.getline(s->title, SIZE);

    if (s->type == 1) {
        Book* b = (Book*)s;
        cout << "Enter author: ";
        cin.getline(b->author, SIZE);
        cout << "Enter category: ";
        cin.getline(b->category, SIZE);
    }
    else if (s->type == 2) {
        Magazine* m = (Magazine*)s;
        cout << "Enter year: ";
        cin >> m->year;
        cin.ignore();
    }
    else if (s->type == 3) {
        Newspaper* n = (Newspaper*)s;
        cout << "Enter year: ";
        cin >> n->year;
        cin.ignore();
    }
}

void add(Source**& db, int& size, Source* item)
{
    Source** newArr = new Source * [size + 1];

    for (int i = 0; i < size; i++)
        newArr[i] = db[i];

    newArr[size] = item;

    delete[] db;
    db = newArr;
    size++;
}

void removeAt(Source**& db, int& size, int index)
{
    if (index < 0 || index >= size) return;

    delete db[index];

    Source** newArr = new Source * [size - 1];

    for (int i = 0, j = 0; i < size; i++)
        if (i != index) newArr[j++] = db[i];

    delete[] db;
    db = newArr;
    size--;
}

void save(Source** db, int size)
{
    ofstream f("library.txt");

    for (int i = 0; i < size; i++) {
        f << db[i]->type << endl;
        f << db[i]->title << endl;

        if (db[i]->type == 1) {
            Book* b = (Book*)db[i];
            f << b->author << endl;
            f << b->category << endl;
        }
        else if (db[i]->type == 2) {
            Magazine* m = (Magazine*)db[i];
            f << m->year << endl;
        }
        else if (db[i]->type == 3) {
            Newspaper* n = (Newspaper*)db[i];
            f << n->year << endl;
        }
    }

    f.close();
    cout << "Saved!\n";
}

void load(Source**& db, int& size)
{
    ifstream f("library.txt");
    if (!f) {
        cout << "File not found!\n";
        return;
    }

    size = 0;
    delete[] db;
    db = nullptr;

    while (!f.eof()) {
        int type;
        f >> type;
        if (f.eof()) break;
        f.ignore();

        Source* s = nullptr;

        if (type == 1) s = new Book;
        else if (type == 2) s = new Magazine;
        else if (type == 3) s = new Newspaper;

        s->type = type;

        f.getline(s->title, SIZE);

        if (type == 1) {
            Book* b = (Book*)s;
            f.getline(b->author, SIZE);
            f.getline(b->category, SIZE);
        }
        else if (type == 2) {
            Magazine* m = (Magazine*)s;
            f >> m->year;
            f.ignore();
        }
        else if (type == 3) {
            Newspaper* n = (Newspaper*)s;
            f >> n->year;
            f.ignore();
        }

        add(db, size, s);
    }

    f.close();
    cout << "Loaded!\n";
}



