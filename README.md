# Modular C++ Calculator

A command-line scientific, series, and combinatorics calculator I built in C++17 with separated header and source files and persistent calculation history stored in a CSV file.

## Project Structure

```text
include/
├── math_ops.h
└── history.h
src/
├── main.cpp
├── math_ops.cpp
└── history.cpp
data/
└── history.csv
```

- **`include/math_ops.h` & `src/math_ops.cpp`**: Core calculation logic and result formatting (`CalcResult`), keeping math operations separate from console I/O and handling edge cases such as division by zero, negative/complex roots, domain checks, and integer overflow.
- **`include/history.h` & `src/history.cpp`**: History record struct (`HistoryEntry`), CSV escaping and parsing, loading past entries on startup, appending new results, and printing history.
- **`src/main.cpp`**: Interactive menu loop, input validation, expression formatting, and coordination between math functions and CSV history logging.
- **`data/history.csv`**: Auto-generated CSV log of past calculations (`mode,expression,result`).

## Features

- **Arithmetic & Powers**: Basic operations (`+`, `-`, `*`, `/`) and exponentiation (`base^exponent`)
- **Radicals & Logarithms**: $n\text{th}$ roots (including square and odd roots with error handling) and logarithms with custom bases or `e`
- **Series & Combinatorics**: Arithmetic series, geometric series, factorials ($n!$), permutations ($nPr$), and combinations ($nCr$)
- **Persistent CSV History**: Loads existing entries from `data/history.csv` on startup, appends new calculations automatically, and displays history from the menu

## Building and Running

From the project root directory (using C++17):

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp src/math_ops.cpp src/history.cpp -o calc_app.exe
.\calc_app.exe
```
