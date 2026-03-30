#include <iostream>
#include <vector>
#include "population.h"
#include "person.h"

Population::Population(int N, int cellNum, double s0, double e0, double boxSize, std::vector<int> prob, int seed){
    this -> boxSize = boxSize;
    this ->  dist = std::uniform_real_distribution<double>(0, 1);
    gen = std::mt19937(seed);
    this -> N = N;
    this -> s0 = s0;
    this -> e0 = e0;
    const int Beta = 1;
    std::vector<std::vector<Person>> cells;
    std::vector<int> states;
    int susceptible = s0 * N;
    int exposed = e0 * N;

    for (int k = 0; k < susceptible; k++){
        states.push_back(1);
    }

    for (int k = 0; k < exposed; k++){
        states.push_back(2);
    }

    for (int k = 0; k<(cellNum*cellNum)-N; k++){
        states.push_back(0);
    }

    shuffle(states.begin(), states.end(), gen);

    for (int i = 0; i < cellNum; i++){
        for (int j = 0; j < cellNum; j++){
            cells[i][j] = Person(i, j, states[i*cellNum + j],cellNum);
        }
    }

    this -> cells = cells;

}

bool Population::checkNeighbours(Person &person){
    int count = 0;
    int length = person.neighbours_x.size();
    for (int i=0;i<length;i++){
        Person person2 = cells[person.neighbours_x[i]][person.neighbours_y[i]];
        if (person2.getState() == 3){
            count += 1;
        }
    };
    if (count > 0){
        person.setState(2);
        return true;
    } else {
        return false;
    }
};