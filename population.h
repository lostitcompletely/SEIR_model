#ifndef POPULATION_H
#define POPULATION_H

#include <iostream>
#include <vector>
#include <random>
#include "person.h"

class Population{
    public:
        Population(int N, int cellNum, double s0, double e0, double boxSize, double eprob, double iprob, int seed);
        double s0;
        double e0;
        double eprob;
        double iprob;
        double boxSize;
        int N;
        int cellNum;
        std::uniform_real_distribution<double> dist;
        std::mt19937 gen;
        void enforceBoundaries();
        int uniform(int a, int b);
        bool checkNeighbours(Person &person);
        std::vector<int> checkEmpty(Person &person);
        void step();
        void save(const std::string &filename);
    private:
        std::vector<int> prob;
        std::vector<std::vector<Person>> cells;
};

#endif