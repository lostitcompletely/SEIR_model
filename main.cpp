#include <iostream>
#include <string>
#include <fstream>
#include <filesystem>
#include <stdexcept>
#include "population.h"


// Deletes files in given directory
void deleteDirectoryContents(const std::filesystem::path& dir) {
    for (const auto& entry : std::filesystem::directory_iterator(dir)) 
        std::filesystem::remove_all(entry.path());
}

double getInput(double default_val, std::string question) {
    // Asks user to input a value, if enter is pressed the default value is used
    std::cout << question;

    // Gets user input as a string
    std::string input;
    std::getline(std::cin, input);

    // Uses default value if input is empty
    if (input.empty()) {
        return default_val;
    }

    try {
        // Converts string to double and checks if string is a valid number
        size_t pos;
        double val = std::stod(input, &pos);

        // Throws an error if input has non-numeric characters
        if (pos != input.size()) {
            throw std::runtime_error("Invalid input (contains non-numeric characters): \"" + input + "\"");
        }

        return val;
    }
    // Catches exceptions for inputs like "hello" or "%"
    catch (const std::invalid_argument&) {
        throw std::runtime_error("Invalid numeric input: \"" + input + "\"");
    }

    // Catches exceptions for numbers that are too large or small ie 1.5e+500 or 1.5e-500
    catch (const std::out_of_range&) {
        throw std::runtime_error("Number out of range: \"" + input + "\"");
    }
}

// Checks if user inputs are valid for the defined parameters
void checks(int timesteps, int N, int cellNum, double s0, double e0, double re, double eprob, double iprob, double reprob) {

    // If statements to check all possible invalid cases
    if (N <= 0 || cellNum <= 0 || s0 < 0 || e0 < 0 || re < 0 || eprob < 0 || iprob < 0 || reprob < 0 || s0 + e0 > 1) {
        throw std::invalid_argument("Invalid simulation parameters");
    }
    else if ((cellNum * cellNum) < N || eprob > 1 || iprob > 1 || re > 1 || reprob > 1 || timesteps <= 0) {
        throw std::invalid_argument("Invalid simulation parameters");
    }
}

int main() {
    try {
        // Ensure output directory exists and create it if not
        const std::filesystem::path outDir("confs");

        if (!std::filesystem::exists(outDir)) {
            std::filesystem::create_directories(outDir);
        }
        else {
            // Remove existing files so the simulation does not use old results for larger timesteps
            deleteDirectoryContents(outDir);
        }

        // Default values for simulation
        // Indices:
        // [0]=N, [1]=cellNum, [2]=s0, [3]=e0, [4]=re,
        // [5]=timesteps, [6]=eprob, [7]=iprob, [8]=reprob
        double default_vals[9] = {250, 100, 0.95, 0.05, 0.05, 1000, 0.1, 0.005, 0.75};

        // Corresponding question for user input
        std::string questions[9] = {
            "Enter number of particles/agents for simulation (press ENTER for default): ",
            "Enter number of cells/lattice sites (press ENTER for default): ",
            "Enter susceptible proportion (press ENTER for default): ",
            "Enter infected proportion (press ENTER for default): ",
            "Enter proportion of susceptible that can be re-infected (press ENTER for default): ",
            "Enter number of time-steps (press ENTER for default): ",
            "Enter infection rate (press ENTER for default): ",
            "Enter recovery rate (press ENTER for default): ",
            "Enter re-infection rate (press ENTER for default): "
        };

        // Loops through getInput function to ask user for input for each parameter
        for (int i = 0; i < 9; i++) {
            default_vals[i] = getInput(default_vals[i], questions[i]);
        }

        // Converting number of agents, number of cells, and number of steps from double to int
        int N = static_cast<int>(default_vals[0]);
        int cellNum = static_cast<int>(default_vals[1]);
        int timesteps = static_cast<int>(default_vals[5]); // FIXED INDEX

        // Validating simulation parameters
        checks(timesteps, N, cellNum,
               default_vals[2], default_vals[3], default_vals[4],
               default_vals[6], default_vals[7], default_vals[8]);

        // Creating an instance of the Population class passing in the user inputs
        Population population(N, cellNum, default_vals[2], default_vals[3], default_vals[4], 1234);

        // Using user input to loop over step method of population class
        // passing in transition probabilities
        for (int i = 0; i < timesteps; i++) {
            population.step(i, default_vals[6], default_vals[7], default_vals[8]);
        }

    }

    // Prints error message if any exceptions thrown
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}