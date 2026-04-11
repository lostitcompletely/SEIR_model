#include <iostream>
#include <string>
#include <fstream>
#include "population.h"

int main(){
    Population population(100,15,0.95,0.5,1234);
    for (int i = 0; i < 500; i++){
        population.step(0.75,0.25);
        population.save("confs/conf"+std::to_string(i));
    }
    return 0;
}