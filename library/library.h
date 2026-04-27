#pragma once
#include <iostream>
using namespace std;

const int SIZE = 50;


struct Source {
    int type;              
    char title[SIZE]{};
};

struct Book : Source {
    char author[SIZE]{};
    char category[SIZE]{};
};

struct Magazine : Source {
    int year{};
};

struct Newspaper : Source {
    int year{};
};



void print(Source* s);
void edit(Source*& s);

void add(Source**& db, int& size, Source* item);
void removeAt(Source**& db, int& size, int index);

void save(Source** db, int size);
void load(Source**& db, int& size);

