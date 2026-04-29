#pragma once

#include <iostream>
#include <vector>
#include <random>
#include "person.h"

class Population{
    // Definitions of public methods and attributes in the Population class
    public:
        // Defining constructor for Population class
        Population(int N, int cellNum, double s0, double e0, double re, int seed);

        // Defining attributes including transition probabilities and number of agents + cells
        double s0;
        double e0;
        double re;
        int N;
        int cellNum;

        // Defining attributes for generating random numbers for movement and state switches
        std::uniform_real_distribution<double> dist;
        std::mt19937 gen;

        // Defining method to generate a random integer between a and b
        int uniform(int a, int b);

        // Defining method to check the neighbours of a person object and potentially change their state
        int checkNeighbours(Person &person);

        // Defining method to see if there are empty cells to move to
        std::vector<int> checkEmpty(Person &person);
        
        // Defining method to swap a person with another in a neighbouring cell
        std::vector<Person> swap(Person &person1, Person &person2);

        // Defining method to update the the positions and states of each person
        void step(int timestep, double eprob, double iprob, double reprob);

    // Definitions of private methods and attributes in Population class
    private:
        // Defining 2D vector of person objects to represent the population
        std::vector<std::vector<Person>> cells;

        // Defining method that saves the configuration of agents and their states
        void save(const std::string &filename, double eprob, double iprob);
};