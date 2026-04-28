# Setting up Branches in Repo 

To see the names all branches use:

```bash
git branch -a
```

this command without -a will not show the corrupt branch.

When running the above command you may see something like:

```bash
* master
  remotes/origin/stochastic
  remotes/origin/master
```

If not, skip to [here](#no-issues)


This is not a problem, to access the corrupt branch use:
```bash
git checkout -b stochastic origin/stochastic
```
or
```bash
git checkout -c stochastic origin/stochastic
```
(change origin/corrupt if the output from ```git branch -a``` is different)

Now to check it worked, use the first command ```git branch -a``` and you should see something similar to:

```bash
* corrupt
  master
  remotes/origin/stochastic
  remotes/origin/stochastic
```

If you like you can leave the repo in this state, but if you want to remove the remote use:

```bash
git branch -dr origin/stochastic
git branch -dr origin/master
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

Now the repo should be fully set up if you want to compare changes to the original code on the corrupt branch. If not then, you dont have to do any of this, just stay on the master branch.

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

To see the difference in directories of each branch use either:

```bash
git ls-files
git ls-tree -r master --name-only
```

the first command will list the files in the current branch but the second can list files in the other branch.

To quit processes such as vieing specific commits, press q and scroll down to view more commits/changes.


# Solving the SEIR Equations (master branch)

We solved the SEIR equations using Python's ordinary differential equation solver (solve_ivp) to show how an infection spreads through a population.

There are 4 stages of the model:

Susceptible - Where an agent hasn't been infected or come into contact with anyone infected.

Exposed - Where a susceptible agent has come into contact an infected agent and is now capable of turning infected.

Infected - The agent has symptoms and is now capable of infecting other agents.

Recovered - The agent is no longer infected and cannot infect anyone anymore. They have a much higher immunity to being infected.

## SEIR_model.py

```Python
R0 = 10
B = 1
sig = 1
R0_in = input('Enter value of R_0 (press ENTER for default value): ')
```
This defines R_0, B and sig variables where B is the rate of transition from susceptible to exposed to and sig is the rate of transition from exposed to infected. R0 is defined as R0 = B*s0/gamma where gamma is the rate of transition from infected to recovered. This is why we don't ask for user input for gamma, as we can obtain it from R0.

# Monte Carlo Simulation (stochastic branch)

This code simulates an infection spreading through a population, we can change the size and density of the population to see how that affects the spread of infection.

This simulation is made in C++, we use a 2D vector to represent the population within a confined space. We give each member an initial state and move all agents randomly. These states change throughout the simulation according to given probabilities.

We record the data at each time step and use Python to display the simulation, the time series of each state is also plotted. 

## person.h person.cpp

Header file and source file for the person object, all attributes except the states are public. There is 1 constructor and 2 functions/methods defined.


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



## population.h population.cpp

### Population()

```C++
Population(int N, int cellNum, double s0, double e0, int seed)
```

This constructor has multiple parameters that are used to set the number of cells in the box, number of agents in the population and the starting proportions of susceptible and exposed agents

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

This takes 2 person objects and swaps their positions and neighbours, then returns a vector of the 2 updated objects.

### save()

```C++
void save(const std::string &filename);
```

Saves each configuration after each step and saves the positions and states to an outfile. The name of the outfile is passed as a parameter.

### step()

```C++
void step(int timestep, double eprob, double iprob);
```

This function takes in a timestep as the save function is called from within step. eprob is the transition probability of going from exposed to infected and iprob is the transition probability of going from infected to recovered.




## main.cpp

Makes an instance of a Population object then loops over the step function (default is 1000 times). Gets user input as parameters for the simulation and uses default values if nothing is entered.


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

then run the command:
```bash
./seir
```

the -Wall command can be changed if warnings need to be removed. -O2 can also be changed to increase optimization.


## view.py

Once the executable is run, there should be a confs sub-directory created with frames for each timestep of the animation. This python file plots the animation of the agents moving in the box/lattice. 

Then matplolib is used to draw the box, and reads the data from each outfile at each timestep to make an animation.

Then the proportion of agents in each state is calculated at each timestep and plotted, you should see it approximate the solutions to the differential equations solved in the master branch.
