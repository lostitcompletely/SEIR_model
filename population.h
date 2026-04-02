#pragma once

#include <iostream>
#include <vector>
#include <random>
#include "person.h"

class Population{
    public:
        Population(int N, int cellNum, double s0, double e0, int seed);
        double s0;
        double e0;
        int N;
        int cellNum;
        std::uniform_real_distribution<double> dist;
        std::mt19937 gen;
        int uniform(int a, int b);
        bool checkNeighbours(Person &person);
        std::vector<int> checkEmpty(Person &person);
        std::vector<Person> swap(Person &person1, Person &person2);
        void step(double eprob, double iprob);
        void save(const std::string &filename);
    private:
        std::vector<std::vector<Person>> cells;
};