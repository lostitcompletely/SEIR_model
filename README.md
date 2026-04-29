# SEIR Model

This project looks at 2 methods to investigate the transmission of disease through a population. The first is by solving a system of ordinary differential equations (ODEs) in Python using an available method within the SciPy library called solve_ivp. This allowed us to plot the population at various stages of infection.

The second approach was to use a monte carlo simulation, we did this by randomly distributing people or "agents" in a box and using each others neighbours and other probabilities to determine whether agents get infected or not. 

# Setting up Branches in Repo 

**We have merged the stochastic branch with the master branch**, however the stochastic branch is still available to view.

To see the names all branches use:

```bash
git branch -a
```

this command without -a will not show the stochastic branch.

When running the above command you may see something like:

```bash
* master
  remotes/origin/HEAD
  remotes/origin/stochastic
  remotes/origin/master
```

If not, skip to [here](#no-issues)


This is not a problem, to access the stochastic branch use:
```bash
git checkout -b stochastic origin/stochastic
```
or
```bash
git checkout -c stochastic origin/stochastic
```
(change origin/stochastic if the output from ```git branch -a``` is different)

Now to check it worked, use the first command ```git branch -a``` and you should see something similar to:

```bash
* stochastic
  master
  remotes/origin/stochastic
  remotes/origin/stochastic
```

If you like you can leave the repo in this state, but if you want to remove the remote tracking use:

```bash
git branch -dr origin/stochastic
git branch -dr origin/master
git branch -dr origin/HEAD
```

<a id="no-issues"></a>
Once again using ```git branch -a``` you should see:
```bash
* stochastic
  master
```

To switch branches use:

```bash
git switch master
git switch stochastic
```

when switching to the master branch you may encounter:

```bash
Your branch is based on 'origin/master', but the upstream is gone.
(use "git branch --unset-upstream" to fixup)
```

This is harmless but to ensure it doesnt pop up when switching use the command ```git branch --unset-upstream``` once you are in the master branch.

Now the repo should be fully set up if you want to use the stochastic branch for the monte carlo simulation, or the master branch to solve the ODE's.

## Viewing changes made

The command:

```bash
git log
```

will show the modifications made to the initial code (shows the commits made) along with the commit messages.

To view a specific commit use:

```bash
git show <commit-hash>
```

# Solving the SEIR Equations (master branch)

We solved the SEIR equations using Python's ordinary differential equation solver (solve_ivp) to show how an infection spreads through a population.

There are 4 stages of the model:

Susceptible - Where an agent hasn't been infected or come into contact with anyone infected.

Exposed - Where a susceptible agent has come into contact an infected agent and is now capable of turning infected.

Infected - The agent has symptoms and is now capable of infecting other agents.

Recovered - The agent is no longer infected and cannot infect anyone anymore. They have a much higher immunity to being infected.

## SEIR_model.py

The system of ODE's that define the SEIR model are:

```math
\begin{align}
\frac{ds}{dt} &= -{\beta}is \\
\frac{de}{dt} &= {\beta}is - {\sigma}e \\
\frac{di}{dt} &= {\sigma}e - {\gamma}i \\
\frac{dr}{dt} &= {\gamma}i
\end{align}
```

We used these equations in the SEIR function, this is then passed into SciPy's in-built solve_ivp method that solves ODE's. One important caveat is that we have to define a time range to solve the ODE in, we did so by creating an array of times in numpy

```Python
R0 = 10
B = 1
sig = 1
R0_in = input('Enter value of R_0 (press ENTER for default value of 10): ')
```
This defines R_0, B and sig variables where B is the rate of transition from susceptible to exposed to and sig is the rate of transition from exposed to infected. R0 is defined as R0 = B*s0/gamma where gamma is the rate of transition from infected to recovered. This is why we don't ask for user input for gamma, as we can obtain it from R0.

Each input statement has the option to enter default values, if the user wishes to change a different parameter they need to give an input for the previous one.

There is also the option to choose the starting proportions of the population:

```Python
props = input('Enter initial proportions of susceptible, exposed, infected and recovered (separated by commas, press ENTER for default values): ')      
  if props == '':
      # Uses default values for proportions if nothing passed
      eq = solve_ivp(SEIR, [0, 100], [0.99, 0.01, 0.0, 0.0], args=(R0, B, sig), t_eval=times)
```

## Running the Code

When running SEIR_model.py, the user should see the following prompts:

![Example of code running](images_for_README/SEIR_model_ex.png)

Then a plot of the solutions to the ODEs:

![Plot example](images_for_README/ODE_plot.png)

# Monte Carlo Simulation (stochastic branch)

This code simulates an infection spreading through a population, we can change the size and density of the population to see how that affects the spread of infection.

This simulation is made in C++, we use a 2D vector to represent the population within a confined space. We give each member an initial state and move all agents randomly. These states change throughout the simulation according to given probabilities.

We record the data at each time step and use Python to display the simulation, the time series of each state is also plotted. 

## person.h person.cpp

Header file and source file for the person object, all attributes except the states and reinfection status are public. There is 1 constructor and 4 functions/methods defined.


### Person()

This constructor has 4 parameters:

```C++
Person(double x, double y, int state, int cellNum);
```
x and y are the position of the agent in the box, the state is the stage of infection the agent is at (susceptible, exposed, infected, recovered) and cellNum is the number of rows/columns of cells.

This constructor also defines neighbours_x and neighbours_y vectors to store the x and y positions of neighbouring cells.


### getState()

This function has no parameters and returns the state: 

```C++
int getState();
```

### setState()

This function takes in two parameters and returns a value as a double:

```C++
void setState(int newState);
```
This function sets the state of a person object

### getReinfected()

Returns a value True, if the person can become infected after recovering

```C++
bool getReinfected();
```

### setReinfected()

```C++
void setReinfected(bool reinfect);
```
Takes in a boolean value to change whether a peron can be infected after recovering or not

## population.h population.cpp

### Population()

```C++
Population(int N, int cellNum, double s0, double e0, int seed)
```

This constructor has multiple parameters that are used to set the number of cells in the box, number of agents in the population and the starting proportions of susceptible and exposed agents. This constructor shuffles the states and people around the lattice then decides whether a susceptible person will be defined as reinfectable or not. 

A 2D vector of the person object is created where the state=0 represents an empty cell

### uniform()

```C++
double uniform(double a, double b);
```

takes in 2 parameters a and b and returns a random value of the double data type from a uniform distribution.


### checkNeighbours()

```C++
int checkNeighbours(Person &person);
```

takes in a person object as a parameter and uses the neighbours of a susceptible person to check if any infected agents are next to it, if so it returns the state 2 (exposed)

### checkEmpty()

```C++
std::vector<int> checkEmpty(Person &person);
```

This takes a person object and returns a vector of the indices of the neighbours of the neighbours that are empty

### swap()

```C++
std::vector<Person> swap(Person &person, Person &person2);
```

This takes 2 person objects and swaps their positions, neighbours, states and reinfectability, then returns a vector of the 2 updated objects.

### save()

```C++
void save(const std::string &filename, double eprob, double iprob);
```

Saves each configuration after each step and saves the positions and states to an outfile. The name of the outfile is passed as a parameter. Adds the number of agents/people, and the probabilities of going from exposed to infected and infected to recovered as comments in the first 3 lines. This is a private method and is called within the step() function

### step()

```C++
void step(int timestep, double eprob, double iprob);
```

This function takes in a timestep as the save function is called from within step. eprob is the transition probability of going from exposed to infected and iprob is the transition probability of going from infected to recovered. Loops through each cell ignoring empty ones and first updating the states using checkNeighbours(), then updating their positions using checkEmpty() and swap() functions. This updated lattice is saved to an outfile using the save method.


## main.cpp

Makes an instance of a Population object then loops over the step function (default is 1000 times). Gets user input as parameters for the simulation and uses default values if nothing is entered.

### getInput()
A function that asks for user input has also been added:
```cpp
double getInput(double default_val, string question)
```

Code was also added to ensure the confs directory is created to add the outfiles to:

```cpp
const std::filesystem::path outDir("confs");
if (!std::filesystem::exists(outDir)) {
    std::filesystem::create_directories(outDir);
}
```

### deleteDirectoryContents()

If the user decreases the timestep and does the simulation again, then files in the confs directory will cause the simulation to look inaccurate, so we made a function to remove the contents of confs every time the compiled code is run:

```cpp
void deleteDirectoryContents(const std::filesystem::path& dir)
```

### checks()

a function is made to check if user inputs are valid and throws an error if not:

```cpp
void checks(int timesteps, int N, int cellNum, double s0, double e0, double re, double eprob, double iprob, double reprob)
```

where reprob is the probability of an agent becoming susceptible after having recovered.


## Compiling C++ code

A Makefile is included, use the command:

```bash
make seir
```
to compile the code. Line 4 in the makefile can be altered if the user wants a different executable name. When using the makefile or otherwise std=c++17 is required.

For compiling without the Makefile, use:

```bash
g++ -O2 -Wall main.cpp population.cpp person.cpp -o seir
```
the -Wall command can be changed if warnings need to be removed. -O2 can also be changed to increase optimization.

Run the command (or whatever name of the executable compiled):
```bash
./seir
```

There should be a user interface as such:

![executable example](images_for_README/compiled_ex.png)

If any invalid values are passed then an error message is thrown:

![error example](images_for_README/error.png)

### User Input Explanation
Using the image of the UI above:


**number of agents**: integer only can be passed in (default value=250)

**number of cells**: integer only, cells*cells must be greater than number of agents (default value=100)

**susceptible proportion**: double only, must be between 0 and 1 (default value=0.95)

**exposed proportion**: double only, must be between 0 and 1, the susceptible + exposed proportion must be 1 (default value=0.05)

**re-infected proportion**: double only, must be between 0 and 1, is a fraction of the susceptible proportion (default value=0)

**number of timesteps**: integer only (default value=1000)

**infection rate**: double only, must be between 0 and 1 (default value=0.1)

**recovery rate**: double only, must be between 0 and 1 (defaul value=0.005)

**re-infection rate**: double only, must be between 0 and 1, this is the rate at which some recovered agents turn susceptible again (default value=0)

## view.py

Once the executable is run, there should be a confs sub-directory created with frames for each timestep of the animation. This python file plots the animation of the agents moving in the box/lattice:

![simulation](images_for_README/sim.png)

### getParams()

This function read the top 3 commented out lines of the files outputted from the simulation to obtain the number of agents and the transition probabilities.

```Python
def getParams(filename)
```

### load_frame()

Loads the positions and states of each agent at a timestep, ignoring the commented lines

```Python
def load_frame(filename)
```

### update()

Used to create the animation, by using the load_frame function to add the data to each frame.

```Python
def update(frame_index)
```

Then the proportion of agents in each state is calculated at each timestep and plotted, you should see it approximate the solutions to the differential equations solved in the master branch:

![sim plot](images_for_README/sim_plot.png)

# Limitations

## Solving the SEIR Equations

One drawback of solving the ODE's in Python using solve_ivp is that the variables that affect it such as the relative size of the population and positions of agents are not observable. The constants defined have less physical meaning than in the monte carlo simulation. The code for the user input is also not as robust, and has no checking feature. This was due to having to use the solve_ivp function that had specific requirements to work. The user cannot change the parameters of the equations without redefining other ones first which can be confusing. This approach is also quite limited, as it cannot model what happens when people can be re-infected.

## Monte Carlo Simulation

We can only start with agents being either susceptible or exposed unlike when solving the ODEs, we had more freedom with boundary conditions. It may also not be as accurate as the prior method due to random fluctuations. The executable can also take a while to run especially for larger timesteps. In hindsight it may have been more efficient to only update 1 agent per timestep.