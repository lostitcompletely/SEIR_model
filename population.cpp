#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
#include "population.h"
#include "person.h"

Population::Population(int N, int cellNum, double s0, double e0, int seed){
    this ->  dist = std::uniform_real_distribution<double>(0, 1);
    gen = std::mt19937(seed);
    this -> N = N;
    this -> s0 = s0;
    this -> e0 = e0;
    const int Beta = 1;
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

    std::shuffle(states.begin(), states.end(), gen);

    this -> cells.resize(cellNum, std::vector<Person>());
    for (int i = 0; i < cellNum; i++){
        this -> cells[i].resize(cellNum, Person(0, 0, 0, cellNum));
        for (int j=0; j<cellNum;j++){
            this -> cells[i][j] = Person(i, j, states[i*cellNum+j],cellNum);
        }
    }

    this -> cellNum = cellNum;

}

int Population::checkNeighbours(Person &person){
    int count = 0;
    int length = person.neighbours_x.size();
    for (int i=0;i<length;i++){
        Person person2 = cells[person.neighbours_x[i]][person.neighbours_y[i]];
        if (person2.getState() == 3){
            count += 1;
        }
    };
    if (count > 0){
        return 2;
    } else {
        return 1;
    }
};

int Population::uniform(int a, int b){
    return std::uniform_int_distribution<int>(a, b)(gen);
};

std::vector<int> Population::checkEmpty(Person &person){
    std::vector<int> empty_pos;
    for (int i=0; i<person.neighbours_x.size(); i++){
        Person person2 = cells[person.neighbours_x[i]][person.neighbours_y[i]];
        if (person2.getState() == 0){
            empty_pos.push_back(i);
        }
    }
    return empty_pos;
};

std::vector<Person> Population::swap(Person &person1, Person &person2){
    std::vector<Person> res;
    int x = person1.x;
    int y = person1.y;
    person1.x = person2.x;
    person1.y = person2.y;
    person2.x = x;
    person2.y = y;
    std::vector<int> nx = person1.neighbours_x;
    std::vector<int> ny = person1.neighbours_y;
    person1.neighbours_x = person2.neighbours_x;
    person1.neighbours_y = person2.neighbours_y;
    person2.neighbours_x = nx;
    person2.neighbours_y = ny;
    res.push_back(person1);
    res.push_back(person2);
    return res;
};

void Population::step(double eprob, double iprob){
    
    std::vector<std::vector<int>> newStates(cellNum, std::vector<int>(cellNum));

    for (int i=0;i<cellNum;i++){
        for (int j=0;j<cellNum;j++){

            Person &person = cells[i][j];
            int s = person.getState();

            if (s == 1){
                newStates[i][j] = checkNeighbours(person);
            }
            else if (s == 2){
                double rand = dist(gen);
                newStates[i][j] = (rand < eprob) ? 3 : 2;
            }
            else if (s == 3){
                double rand = dist(gen);
                newStates[i][j] = (rand < iprob) ? 4 : 3;
            }
            else {
                newStates[i][j] = s;
            }
        }
    }

    for (int i=0;i<cellNum;i++){
        for (int j=0;j<cellNum;j++){
            cells[i][j].setState(newStates[i][j]);
        }
    }

    for (int i=0;i<cellNum;i++){
        for (int j=0;j<cellNum;j++){

            Person person = cells[i][j];

            std::vector<int> emptycells = checkEmpty(person);

            if (emptycells.size() > 0 && person.getState() != 0){

                int index = uniform(0, emptycells.size()-1);

                std::vector<Person> swapped =
                    swap(cells[i][j],
                         cells[person.neighbours_x[emptycells[index]]]
                              [person.neighbours_y[emptycells[index]]]);

                cells[person.neighbours_x[emptycells[index]]]
                     [person.neighbours_y[emptycells[index]]] = swapped[0];

                cells[i][j] = swapped[1];
            }
        }
    }
};

void Population::save(const std::string &filename){
    std::ofstream file(filename);
    for (int i=0;i<cellNum;i++){
        for (int j=0;j<cellNum;j++){
            file << cells[i][j].x << " " << cells[i][j].y << " " << cells[i][j].getState() << " ";
        }
        file << "\n";
    }
    file.close();
};