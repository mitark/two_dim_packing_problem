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

def plot_rectangles(coordinates, heights, widths, max_x, max_y):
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

    # Setting limits    
    ax.set_xlim(min_x - 3, max_x + 3)
    ax.set_ylim(min_y - 3, max_y + 3)

    return fig


init_data = read_rects_file(r"../build/init_config.dat")
final_data = read_rects_file(r"../build/final_config.dat")

fig_init = plot_rectangles(*init_data)
fig_final = plot_rectangles(*final_data)


plt.show()