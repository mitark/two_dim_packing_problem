# Compilation

Compile instructions are in the src/ folder's [README.md](/src/README.md).

By following those instructions, you end up with a build/ folder, that has an executable generated from a Makefile.

# Run

First go to the build/ folder:
```bash
cd two_dim_packing_problem/build/
```

If you haven't already, compile the executable:
```bash
make
```

Run that with: 
```bash
./run_sim.exe
```

The executable will prompt the user for the parameters. For example:
```bash
Give a value for parameter amount of rectangles: 100
Give a value for parameter c: 100
Give a value for parameter c_min: 0.001
Give a value for parameter alpha: 0.99
```

Finally, plot the results of the simulation by running the Python script:

```bash
cd ../src
# Activate a venv if needed
python plot.py
# or
python3 plot.py
```

The plots of the results (`rectangle_configs.svg` and `footprints.svg`) will be saved in the run folder as well as the data from the simulation (`init_config.dat`, `final_config.dat` and `footprints.dat`).