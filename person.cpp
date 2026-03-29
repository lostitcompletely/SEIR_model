#include <iostream>
#include <vector>
#include "person.h"

Person::Person(int x, int y, int state){
    this -> x = x;
    this -> y = y;
    this -> state = state;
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