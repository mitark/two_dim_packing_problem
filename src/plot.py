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

def plot_rectangles(coordinates, heights, widths, max_x, max_y, title = None):
    fig, ax = plt.subplots()

    # Adding all rectangles to the plot
    for i in range(len(coordinates)):
        ax.add_patch(Rectangle(coordinates[i], widths[i], heights[i],
                edgecolor = 'black',
                fill=False,
                lw=1))

    # Plotting dashed line to view footprint
    min_x = min([c[0] for c in coordinates])
    min_y = min([c[1] for c in coordinates])

    ax.add_patch(Rectangle((min_x, min_y), max_x-min_x, max_y-min_y,
                edgecolor = 'black',
                fill=False,
                lw=1,
                ls="--"))

    # Setting limits, labels etc.  
    ax.set_xlim(min_x - 3, max_x + 3)
    ax.set_ylim(min_y - 3, max_y + 3)
    ax.set_xlabel("x")
    ax.set_ylabel("y")

    if title:
        ax.set_title(title)

    return fig

def plot_footprints(footprints):
    fig, ax = plt.subplots()
    sim_steps = range(1, len(footprints) + 1)

    ax.plot(sim_steps, footprints)
    ax.set_xlim(1, len(footprints))
    ax.set_xlabel("Simulation step")
    ax.set_ylabel("Footprint")

    return fig

init_data = read_rects_file(r"../run/init_config.dat")
final_data = read_rects_file(r"../run/final_config.dat")
fps_data = read_footprints_file(r"../run/footprints.dat")

fig_init = plot_rectangles(*init_data, title = "Initial configuration")
fig_final= plot_rectangles(*final_data, title = "Final configuration")
fig_fps = plot_footprints(fps_data)

fig_init.savefig(r"../run/init_config.png")
fig_final.savefig(r"../run/final_config.png")
fig_fps.savefig(r"../run/footprints.png")
