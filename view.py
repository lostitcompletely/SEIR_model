from matplotlib.animation import FuncAnimation
import glob
from pathlib import Path
import numpy as np
import matplotlib.pyplot as plt
from matplotlib.colors import ListedColormap, BoundaryNorm

plt.style.use('bmh')

filenames = sorted(
    glob.glob("confs/c*"),
    key=lambda path: int(Path(path).stem.replace("conf", "")),
)

def load_frame(filename):
    data = np.loadtxt(filename, dtype=int)
    data = data.reshape(-1, 3)
    return data


all_x, all_y = [], []

for filename in filenames:
    frame = load_frame(filename)
    all_x.append(frame[:, 0])
    all_y.append(frame[:, 1])

all_x = np.concatenate(all_x)
all_y = np.concatenate(all_y)

min_x, max_x = all_x.min(), all_x.max()
min_y, max_y = all_y.min(), all_y.max()

margin = 0.5

fig, ax = plt.subplots()
ax.set(
    xlim=(min_x - margin, max_x + margin),
    ylim=(min_y - margin, max_y + margin),
    aspect='equal'
)
ax.set_title('Animation of agents in population')
ax.set_xlabel('x')
ax.set_ylabel('y')


cmap = ListedColormap(['blue', 'orange', 'red', 'green'])
bounds = [0.5, 1.5, 2.5, 3.5, 4.5]
norm = BoundaryNorm(bounds, cmap.N)

scatter = ax.scatter([], [], c=[], cmap=cmap, norm=norm, s=25)

colorbar = fig.colorbar(scatter, ax=ax, ticks=[1, 2, 3, 4])
colorbar.set_ticklabels(['Susceptible', 'Exposed', 'Infected', 'Recovered'])
colorbar.set_label('State')


initial_data = load_frame(filenames[0])
mask = initial_data[:, 2] != 0

scatter.set_offsets(initial_data[mask, :2])
scatter.set_array(initial_data[mask, 2])

def update(frame_index):
    data = load_frame(filenames[frame_index])
    mask = data[:, 2] != 0

    scatter.set_offsets(data[mask, :2])
    scatter.set_array(data[mask, 2])

    ax.set_title(f'Configuration animation — frame {frame_index + 1}/{len(filenames)}')
    return scatter,

ani = FuncAnimation(fig, update, frames=len(filenames), interval=100, blit=False)

plt.show()

s, e, i, r = [], [], [], []

N = 250  # total population (adjust if needed)

for f in filenames:
    data = load_frame(f)

    s.append(np.sum(data[:, 2] == 1) / N)
    e.append(np.sum(data[:, 2] == 2) / N)
    i.append(np.sum(data[:, 2] == 3) / N)
    r.append(np.sum(data[:, 2] == 4) / N)

plt.figure()

plt.plot(s, label='Susceptible', color='blue')
plt.plot(e, label='Exposed', color='orange')
plt.plot(i, label='Infected', color='red')
plt.plot(r, label='Recovered', color='green')

plt.xlabel('Time Steps')
plt.ylabel('Fraction of Population')
plt.title('Epidemic Simulation')
plt.legend()

plt.show()