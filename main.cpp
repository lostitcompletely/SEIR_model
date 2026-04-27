#include <iostream>
#include <string>
#include <fstream>
#include <filesystem>
#include "population.h"
#include <string>

double getInput(double default_val, std::string question) {
    // Asks user to input a value, if enter is pressed the default value is used
    std::cout << question;

    // Gets user input as a string
    std::string input;
    getline(std::cin, input);

    // Converts string to double if not empty
    if (!input.empty()) {
        default_val = stod(input);
    };

    return default_val;
};

int main(){
    // ensure output directory exists and create it if not
    const std::filesystem::path outDir("confs");
    if (!std::filesystem::exists(outDir)) {
        std::filesystem::create_directories(outDir);
    }
    
    // Default values for simulation
    double default_vals[7] = {250, 100, 0.95, 0.05, 1000, 0.1, 0.005};
    
    // Corresponding question for user input
    std::string questions[7] = {"Enter number of particles/agents for simulation (press ENTER for default): ",
                           "Enter number of cells/lattice sites (press ENTER for default): ",
                           "Enter susceptible proportion (press ENTER for default): ",
                           "Enter infected proportion (press ENTER for default): ",
                           "Enter number of time-steps (press ENTER for default): ",
                           "Enter infection rate (press ENTER for default): ",
                           "Enter recovery rate (press ENTER for default): "
                          };

    // Loops through getInput function to ask user for input for each parameter
     for (int i=0;i<7;i++) {
        default_vals[i] = getInput(default_vals[i],questions[i]);
    };
    
    // Converting number of agents, number of cells, and number of steps from double to int
    default_vals[0] = (int) default_vals[0];
    default_vals[1] = (int) default_vals[1];
    default_vals[4] = (int) default_vals[4];

    // Creating an instance of the Population class passing in the user inputs
    Population population(default_vals[0], default_vals[1], default_vals[2], default_vals[3], 1234);

    // Using user input to loop over step method of population class passing in transition probabilities
    for (int i = 0; i < default_vals[4]; i++){
        population.step(i, default_vals[5], default_vals[6]);
    }
    return 0;
}