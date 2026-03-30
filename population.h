#ifndef POPULATION_H
#define POPULATION_H

#include <iostream>
#include <vector>
#include <random>
#include "person.h"

class Population{
    public:
        Population(int N, int cellNum, double s0, double e0, double boxSize, std::vector<int> prob, int seed);
        double s0;
        double e0;
        double boxSize;
        int N;
        std::uniform_real_distribution<double> dist;
        std::mt19937 gen;
        void enforceBoundaries();
        double uniform(double a, double b);
        bool checkNeighbours(Person & person);
        void step();
        void save(const std::string &filename);
    private:
        std::vector<int> prob;
        std::vector<std::vector<Person>> cells;
};

#endif