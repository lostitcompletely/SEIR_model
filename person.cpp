#include <iostream>
#include <vector>
#include "person.h"

// Completing definition of constructor from header file to initialize attributes of class
Person::Person(int x, int y, int state, int cellNum, bool reinfected){
    // Initializing positions and states of a person
    this -> x = x;
    this -> y = y;
    this -> state = state;
    this -> reinfected = reinfected;
    
    // Creating empty vectors to store positions of neighbours
    std::vector<int> neighbours_x;
    std::vector<int> neighbours_y;
    std::vector<std::vector<int>> neighbours;
    
    // Defining positions of a neighbour not at any edges of grid
    neighbours_x = {x-1,x-1,x-1,
                    x,x,x+1,
                    x+1,x+1};

    neighbours_y = {y-1,y,y+1,
                    y-1,y+1,y-1,
                    y,y+1};

    // Removing positions of neighbours that are outside grid
    for (int i=neighbours_x.size()-1; i>=0; i--){
        if (neighbours_x[i] == -1 || neighbours_y[i] == -1){
            neighbours_x.erase(neighbours_x.begin()+i);
            neighbours_y.erase(neighbours_y.begin()+i);
        } else if (neighbours_x[i] == cellNum || neighbours_y[i] == cellNum) {
            neighbours_x.erase(neighbours_x.begin()+i);
            neighbours_y.erase(neighbours_y.begin()+i);
        };
    };

    // Initializing the neighbours attributes
    this -> neighbours_x = neighbours_x;
    this -> neighbours_y = neighbours_y;
};

// Completing get method to return the private attribute state
int Person::getState(){
    return state;
};

// Completing set method to change private attribute state
void Person::setState(int newState){
    state = newState; 
};

// Completing get method to return the private attribute reinfected
bool Person::getReInfection(){
    return reinfected;
};

// Completing set method to change private attribute reinfected
void Person::setReInfection(bool newReinfected){
    reinfected = newReinfected;
};