#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <vector>

class Person{
    // Definitions of public methods and attributes in the Person class
    public:
        // Defining constructor for Person class
        Person(int x, int y, int state, int cellNum);

        // Get and set methods for private attribute state to access and modify state attribute
        void setState(int newState);
        int getState();

        // Defining position attributes
        int x;
        int y;

        // Defining vectors to store the neighbours of a person according to their position in grid
        std::vector<int> neighbours_x;
        std::vector<int> neighbours_y;

    private:
        // Defining private attribute state of dtype int (0=empty, 1=susceptible, 2=exposed, 3=infected, 4=recovered) 
        int state;
};

#endif