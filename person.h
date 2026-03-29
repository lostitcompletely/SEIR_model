#ifndef PERSON_H
#define PERSON_H

#include <iostream>

class Person{
    public:
        Person(int x, int y, int state);
        void setState();
        int getState();
        bool checkNeighbours();
        void move();
        int x;
        int y;
    private:
        int state;
};

#endif