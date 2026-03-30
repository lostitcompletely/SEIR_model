#include <iostream>
#include <vector>
#include "person.h"

Person::Person(int x, int y, int state, int cellNum){
    this -> x = x;
    this -> y = y;
    this -> state = state;

    std::vector<int> neighbours_x;
    std::vector<int> neighbours_y;
    std::vector<std::vector<int>> neighbours;

    neighbours_x = {x-1,x-1,x-1,
                    x,x,x+1,
                    x+1,x+1};

    neighbours_y = {y-1,y,y+1,
                    y-1,y+1,y-1,
                    y,y+1};

    for (int i=0;i<8;i++){
        if (neighbours_x[i] == -1 || neighbours_y[i] == -1){
            neighbours_x.erase(neighbours_x.begin()+i);
            neighbours_y.erase(neighbours_y.begin()+i);
        } else if (neighbours_x[i] == cellNum || neighbours_y[i] == cellNum) {
            neighbours_x.erase(neighbours_x.begin()+i);
            neighbours_y.erase(neighbours_y.begin()+i);
        };
    };

    neighbours = {neighbours_x, neighbours_y};
    this -> neighbours = neighbours;
};

int Person::getState(){
    return state;
};

void Person::setState(int newState){
    state = newState; 
};

void Person::move(int newx, int newy){
    x = newx;
    y = newy;
};