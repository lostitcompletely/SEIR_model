#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
#include <string>
#include "population.h"
#include "person.h"

// Completing definition of constructor to initialize attributes and create the initial configuration
Population::Population(int N, int cellNum, double s0, double e0, double re,int seed){
    // Making random number generator for state transitions and movement
    this ->  dist = std::uniform_real_distribution<double>(0, 1);
    gen = std::mt19937(seed);

    // Defining attributes for number of agents and transition probabilities
    this -> N = N;
    this -> s0 = s0;
    this -> e0 = e0;
    this -> re = re;

    // Creating initial configuration of agents by randomizing the distribution of states
    std::vector<int> states;
    int susceptible = s0 * N;
    int exposed = e0 * N;
    
    // Defining reinfectable agents to be a proportion of the originally susceptible
    int reinfected = re * susceptible;

    // Adding proportions of each state to state vector
    for (int k = 0; k < susceptible-reinfected; k++){
        states.push_back(1);
    }
    
    // Using a separate state to identify reinfectable agents
    for (int k = 0; k < reinfected; k++){
        states.push_back(5);
    }

    for (int k = 0; k < exposed; k++){
        states.push_back(2);
    }

    for (int k = 0; k<(cellNum*cellNum)-N; k++){
        states.push_back(0);
    }
    
    // Randomizing positions of states
    std::shuffle(states.begin(), states.end(), gen);

    // Defining cells attribute as 2D vector of person objects
    this -> cells.resize(cellNum, std::vector<Person>());

    // Adding person objects to each cell in the grid with their corresponding positions and states
    for (int i = 0; i < cellNum; i++){
        // Defining empty cells to be replaced with actual person objects
        this -> cells[i].resize(cellNum, Person(0, 0, 0, cellNum, false));
        
        for (int j=0; j<cellNum;j++){
            // Using state vector to set state of each person object
            if (states[i*cellNum+j] == 5){
                // Makes person reinfectable
                this -> cells[i][j] = Person(i, j, 1, cellNum, true);
            } else {
                this -> cells[i][j] = Person(i, j, states[(i*cellNum+j)], cellNum, false);
            }
        }
    }

    this -> cellNum = cellNum;

}

// Completing method to check states of neighbours of a person object in the lattice
int Population::checkNeighbours(Person &person){
    int count = 0;
    int length = person.neighbours_x.size();

    // Looping through a person objects neighbours and counting how many are infected
    for (int i=0;i<length;i++){
        Person person2 = cells[person.neighbours_x[i]][person.neighbours_y[i]];
        if (person2.getState() == 3){
            count += 1;
        }
    };

    // Turns the agent exposed if they have at least 1 infected neighbour
    if (count > 0){
        // Returns the new state of the person object
        return 2;
    } else {
        return 1;
    }
};

// Completing method to generate a random integer between a and b
int Population::uniform(int a, int b){
    return std::uniform_int_distribution<int>(a, b)(gen);
};

// Completing method to check if there are empty cells for a person object to move to
std::vector<int> Population::checkEmpty(Person &person){
    // Looping through neighbours to check if any are empty (state=0)
    std::vector<int> empty_pos;

    for (int i=0; i<person.neighbours_x.size(); i++){
        Person person2 = cells[person.neighbours_x[i]][person.neighbours_y[i]];

        // Adding index of neighbouring cell to vector of empty positions if state=0
        if (person2.getState() == 0){
            empty_pos.push_back(i);
        }
    }

    // Returns vector of indices of empty cells
    return empty_pos;
};


// Completing method to swap a person object with another in a neighbouring cell
std::vector<Person> Population::swap(Person &person1, Person &person2){
    std::vector<Person> res;
    // Storing the positions of person 1 before the swap
    int x = person1.x;
    int y = person1.y;

    // Setting postion of person 1 to person 2
    person1.x = person2.x;
    person1.y = person2.y;

    // Setting position of person 2 to person 1's previous position
    person2.x = x;
    person2.y = y;

    // Storing the neighbours of person 1 before the swap
    std::vector<int> nx = person1.neighbours_x;
    std::vector<int> ny = person1.neighbours_y;

    // Setting neighbours of person 1 to person 2's neighbours
    person1.neighbours_x = person2.neighbours_x;
    person1.neighbours_y = person2.neighbours_y;

    // Setting neighbours of person 2 to person 1's previous neighbours
    person2.neighbours_x = nx;
    person2.neighbours_y = ny;

    // Storing reinfection status before the swap
    bool reInfect1 = person1.getReInfection();
    bool reInfect2 = person2.getReInfection();

    // Setting reinfection status of person 1 to person 2's and vice-versa
    person1.setReInfection(reInfect2);
    person2.setReInfection(reInfect1);

    // Returning the swapped person objects in a vector
    res.push_back(person1);
    res.push_back(person2);
    return res;
};

// Completing method to update the states and positions of each agent
void Population::step(int timestep, double eprob, double iprob, double reprob){
    // Creating a 2D vector to temporarily store the updated person objects
    // This ensures all state and position updates for each agent happen simultaneously
    std::vector<std::vector<int>> newStates(cellNum, std::vector<int>(cellNum));

    // Looping through all cells in grid to add updates to dummy lattice
    for (int i=0;i<cellNum;i++){
        for (int j=0;j<cellNum;j++){
            // Gets the state of the person object
            Person &person = cells[i][j];
            int s = person.getState();
            
            // Only checks neighbours for infected if the person is susceptible
            if (s == 1){
                newStates[i][j] = checkNeighbours(person);
            }

            // Using transition probability eprob to determine 
            // if the state changes from exposed to infected
            else if (s == 2){
                double rand = dist(gen);
                newStates[i][j] = (rand < eprob) ? 3 : 2;
            }

            // Using transition probability iprob to determine 
            // if the state changes from infected to recovered
            else if (s == 3){
                double rand = dist(gen);
                newStates[i][j] = (rand < iprob) ? 4 : 3;
            }
            
            // Using transition probability reprob to determine
            // if the recovered agent will become reinfected
            else if (s==4 && person.getReInfection()){
                double rand = dist(gen);
                newStates[i][j] = (rand < reprob) ? 1 : 4;
            }
            // Doesn't change state if person is already recovered
            else {
                newStates[i][j] = s;
            }
        }
    }

    // Looping through grid again to update states before swapping positions
    for (int i=0;i<cellNum;i++){
        for (int j=0;j<cellNum;j++){
            cells[i][j].setState(newStates[i][j]);
        }
    }
    
    // Looping through grid again to check for empty neighbouring cells
    for (int i=0;i<cellNum;i++){
        for (int j=0;j<cellNum;j++){

            Person person = cells[i][j];

            std::vector<int> emptycells = checkEmpty(person);
            
            // Only switch if there is space and the current cell is not empty
            if (emptycells.size() > 0 && person.getState() != 0){
                // Choosing a random neighbouring cell to move to
                int index = uniform(0, emptycells.size()-1);

                // Swapping out properties of person 1 and 2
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

    // Saving current configuration of lattice
    save("confs/conf"+std::to_string(timestep), eprob, iprob);
};

// Completing method to save configuration of lattice at each timestep
void Population::save(const std::string &filename, double eprob, double iprob){
    std::ofstream file(filename);
    // Adding parameters as commented out lines at the top of outfile
    file << "# N: " << N << "\n";
    file << "# sigma: " << eprob << "\n";
    file << "# gamma: " << iprob << "\n";
    // Adding the position and state of each person object on each line
    for (int i=0;i<cellNum;i++){
        for (int j=0;j<cellNum;j++){
            file << cells[i][j].x << " " << cells[i][j].y << " " << cells[i][j].getState() << " ";
        }
        file << "\n";
    }
    file.close();
};