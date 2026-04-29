from matplotlib.animation import FuncAnimation
import glob
from pathlib import Path
import numpy as np
import matplotlib.pyplot as plt
from matplotlib.colors import ListedColormap, BoundaryNorm

plt.style.use('bmh')


def getParams(filename):
    '''
    Reads the first 3 lines of the file to obtain parameters of the simulation
    '''
    # Defines empty dictionary to store parameters in
    params = {}
    
    # Opens file as read only and loops through checking for commented out lines
    with open(filename, 'r') as file:
        for line in file:
            
            # Finding commented out lines and splitting about ':' to obtain keys and values
            if line.startswith('#'):
                key, value = line[1:].split(':')
                
                # Strips whitespace and adds key and value to dictionary
                params[key.strip()] = value.strip()
            else:
                break
    return params

# Function that loads the fram info and reshapes it
def load_frame(filename):
    '''
    Uses numpy to load the data as integers and reshaped it
    so that each agent's info is in a row with columns x, y and state
    '''
    
    data = np.loadtxt(filename, comments='#', dtype=int)
    
    data = data.reshape(-1, 3)
    return data

# Updates the plot for each frame of animation
def update(frame_index):
    '''
    Uses the load_frame function to obtain data for the current frame.
    Ignores all empty states (state=0) and updates scatter plot 
    with new positions and states
    '''
    data = load_frame(filenames[frame_index])
    mask = data[:, 2] != 0

    scatter.set_offsets(data[mask, :2])
    scatter.set_array(data[mask, 2])

    ax.set_title(f'Animation Frame: {frame_index + 1}/{len(filenames)}')
    return scatter,

# Sort files by frame number if unordered
filenames = sorted(
    glob.glob("confs/c*"),
    key=lambda path: int(Path(path).stem.replace("conf", "")),
)

# Adds positions to lists 
all_x, all_y = [], []

for filename in filenames:
    frame = load_frame(filename)
    all_x.append(frame[:, 0])
    all_y.append(frame[:, 1])

# Flattens lists to find the limits for the plot
all_x = np.concatenate(all_x)
all_y = np.concatenate(all_y)

min_x, max_x = all_x.min(), all_x.max()
min_y, max_y = all_y.min(), all_y.max()

margin = 0.5

# Setting up plot with labels and limits
fig, ax = plt.subplots()
ax.set(
    xlim=(min_x - margin, max_x + margin),
    ylim=(min_y - margin, max_y + margin),
    aspect='equal'
)
ax.set_title('Animation of agents in population')
ax.set_xlabel('x')
ax.set_ylabel('y')

# Using a colourmap to show states of agents with a colourbar
cmap = ListedColormap(['blue', 'orange', 'red', 'green'])

# Setting bounds as half states are unphysical
bounds = [0.5, 1.5, 2.5, 3.5, 4.5]
norm = BoundaryNorm(bounds, cmap.N)

scatter = ax.scatter([], [], c=[], cmap=cmap, norm=norm, s=25)

# Setting labels for colourbar
colorbar = fig.colorbar(scatter, ax=ax, ticks=[1, 2, 3, 4])
colorbar.set_ticklabels(['Susceptible', 'Exposed', 'Infected', 'Recovered'])
colorbar.set_label('State')

# Setting initial frame masking out empty states
initial_data = load_frame(filenames[0])
mask = initial_data[:, 2] != 0

scatter.set_offsets(initial_data[mask, :2])
scatter.set_array(initial_data[mask, 2])

# Creating animation with 100ms between each frame
ani = FuncAnimation(fig, update, frames=len(filenames), interval=100, blit=False)

plt.show()

s, e, i, r = [], [], [], []

# Getting parameters of simulation from first outfile to use for plotting
params = getParams(filenames[0])
N = int(params['N'])

# sigma and gamma are transition probabilities
sigma = float(params['sigma'])
gamma = float(params['gamma'])

# looping through each frame to plot proportion of each state over time
for f in filenames:
    data = load_frame(f)

    s.append(np.sum(data[:, 2] == 1) / N)
    e.append(np.sum(data[:, 2] == 2) / N)
    i.append(np.sum(data[:, 2] == 3) / N)
    r.append(np.sum(data[:, 2] == 4) / N)

plt.figure()

# Plot stylings and labels
plt.plot(s, label='Susceptible', color='blue')
plt.plot(e, label='Exposed', color='orange')
plt.plot(i, label='Infected', color='red')
plt.plot(r, label='Recovered', color='green')

plt.xlabel('Time Steps')
plt.ylabel('Fraction of Population')
plt.title(f'Epidemic Simulation, $\sigma={sigma}$, $\gamma={gamma}$')
plt.legend()

plt.show()