import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle

def read_rects_file(fpath):
    coordinates = []
    widths = []
    heights = []

    max_x = None
    max_y = None

    with open(fpath) as file:    
        for line in file:
            line = line.strip().split(",")

            x = float(line[0])
            y = float(line[1])
            width = float(line[2])
            height = float(line[3])   

            coordinates.append((x,y))
            widths.append(width)
            heights.append(height)

            if not max_x or x + width > max_x:
                max_x = x + width

            if not max_y or y + height > max_y:
                max_y = y + height

    return coordinates, heights, widths, max_x, max_y

def read_footprints_file(fpath):
    footprints = []

    with open(fpath) as file:
        for line in file:
            footprints.append(float(line))

    return footprints

def plot_rectangles(ax, coordinates, heights, widths, max_x, max_y, legend_text=None, title = None):
    # Adding all rectangles to the plot
    for i in range(len(coordinates)):
        ax.add_patch(Rectangle(coordinates[i], widths[i], heights[i],
                edgecolor = 'black',
                fill=True,
                lw = -0.5,))

    # Plotting dashed line to view footprint
    min_x = min([c[0] for c in coordinates])
    min_y = min([c[1] for c in coordinates])

    ax.add_patch(Rectangle((min_x, min_y), max_x-min_x, max_y-min_y,
                edgecolor = 'black',
                fill=False,
                lw=1,
                ls="--",
                label = legend_text))

    # Setting limits, labels etc.  
    ax.set_xlabel("x", fontsize = 12)
    ax.set_ylabel("y", fontsize = 12)

    if legend_text:
        ax.legend(loc="upper right")
    if title:
        ax.set_title(title)

    return ax

def set_limits(ax, coords, max_x, max_y):
    min_x = min(coords, key=lambda x: x[0])[0]
    min_y = min(coords, key=lambda x: x[1])[1]

    recs_xlim = (min_x - 5, max_x + 5)
    recs_ylim = (min_y - 5, max_y + 15)
    plt.setp(ax, xlim=recs_xlim, ylim=recs_ylim, aspect=1)



def plot_footprints(footprints):
    fig, ax = plt.subplots(figsize=(8,6))
    sim_steps = range(1, len(footprints) + 1)

    ax.plot(sim_steps, footprints)
    ax.set_yscale("log")
    ax.set_xlim(1, len(footprints))
    ax.set_xlabel("Simulation step", fontsize=12)
    ax.set_ylabel("Footprint", fontsize=12)

    return fig


# Reading data
init_data = read_rects_file(r"../run/init_config.dat")
final_data = read_rects_file(r"../run/final_config.dat")

fps_data = read_footprints_file(r"../run/footprints.dat")
init_fp = fps_data[0]
final_fp = fps_data[-1]

# Plotting rectangle configurations
fig_rec_configs, (ax1, ax2) = plt.subplots(1,2, figsize=(10,7), layout="tight")

plot_rectangles(ax1, *init_data, legend_text=f"Footprint: {init_fp:.2f}", title = "Initial configuration")
plot_rectangles(ax2, *final_data, legend_text=f"Footprint: {final_fp:.2f}", title = "Final configuration")
set_limits(ax1, init_data[0], init_data[-2], init_data[-1])
set_limits(ax2, final_data[0], final_data[-2],final_data[-1])

# Plotting footprint against simulation step
fig_fps = plot_footprints(fps_data)

fig_rec_configs.savefig(r"../run/rectangle_configs.svg")
fig_fps.savefig(r"../run/footprints.svg")

