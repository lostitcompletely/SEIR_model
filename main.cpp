#include <iostream>
#include "population.h"

int main(){
    Population population(300,500,0.95,0.5,1234);
    for (int i = 0; i < 1000; i++){
        population.step(0.75,0.75);
    }
    return 0;
}