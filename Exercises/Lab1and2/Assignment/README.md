# analyzeData

## Compile

From this folder, run:

```
make
```

This builds the `analyzeData` program. To remove the built files, run `make clean`.

## Run

From this folder, run:

```
./analyzeData
```

The program reads `../input2D_float.txt` and `../error2D_float.txt`, so run it from this folder.

Pick an option from the menu:

1. Print the first N lines of data
2. Print the magnitude of every data point
3. Fit a straight line (least squares) and compute chi^2/NDOF
4. Print x^round(y) for each data point

Each result is shown in the terminal and saved to a file in this folder:

- Option 1: `first_N_data_points.txt`
- Option 2: `magnitudes.txt`
- Option 3: `straight_line_fit.txt`
- Option 4: `x_to_round_y_powers.txt`

After each action you can answer `y` to choose another action or `n` to exit.
