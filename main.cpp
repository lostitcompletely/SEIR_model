#include <iostream>
#include <string>
#include <fstream>
#include "population.h"

int main(){
    Population population(250,100,0.95,0.05,1234);
    for (int i = 0; i < 1000; i++){
        population.step(0.1,0.005);
        population.save("confs/conf"+std::to_string(i));
    }
    return 0;
}