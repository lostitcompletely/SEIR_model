#ifndef PERSON_H
#define PERSON_H

#include <iostream>

class Person{
    public:
        Person(int x, int y, int state, int cellNum);
        void setState(int newState);
        int getState();
        void move(int newx, int newy);
        int x;
        int y;
    private:
        int state;
        //std::vector<int> neighbours_x;
        //std::vector<int> neighbours_y;
        std::vector<std::vector<int>> neighbours;
};

#endif