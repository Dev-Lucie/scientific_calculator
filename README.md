# Modular C++ Calculator

A modular command-line scientific calculator in C++17 featuring a two-column terminal interface, a live readout of the latest calculation or conversion, unit conversions across temperature, length, and volume, and persistent calculation history stored in CSV format.

## Features

- **Core Math & Combinatorics (`math_ops`)**:
  - `[A]` **Arithmetic**: Addition, subtraction, multiplication, and division (with division-by-zero checks).
  - `[B]` **Exponent**: Power calculations (`base^exponent`) with overflow and domain validation.
  - `[C]` **Radical**: $n\text{th}$ roots (including odd negative roots and imaginary output for square roots of negative numbers).
  - `[D]` **Logarithm**: Arbitrary positive base or natural base `e`.
  - `[E]` **Arithmetic Series**: Sum of an arithmetic progression.
  - `[F]` **Geometric Series**: Sum of a finite geometric progression.
  - `[G]` **Geometric Finite Sequence**: Generates the sequence terms for a finite geometric progression.
  - `[H]` **Factorial**: Iterative calculation with `long long` overflow checks.
  - `[I]` **Permutations (`nPr`)**: Ordered arrangements with overflow protection.
  - `[J]` **Combinations (`nCr`)**: Unordered selections with overflow protection.
- **Unit Conversions (`conversions`)**:
  - Accessible via `[K] Unit Conversions` with its own sub-menu:
    - **Temperature**: Celsius to Fahrenheit (`C -> F`), Fahrenheit to Celsius (`F -> C`)
    - **Length**: Meters to Feet (`m -> ft`), Feet to Meters (`ft -> m`), Miles to Kilometers (`mi -> km`), Kilometers to Miles (`km -> mi`), Centimeters to Inches (`cm -> in`), Inches to Centimeters (`in -> cm`)
    - **Volume**: Cubic Meters to Liters (`m^3 -> L`), Liters to Cubic Meters (`L -> m^3`)
- **Persistent CSV History (`history`)**:
  - Automatically loads prior entries from `data/history.csv` on startup and appends new results with proper CSV escaping.
  - View recorded entries anytime via `[L] View CSV History`.
- **Calculator-Style Terminal UI (`main`)**:
  - Uses ANSI escape sequences (`\033[2J\033[3J\033[H`) to clear the screen cleanly between menus and prompts.
  - Displays the latest calculation or conversion at the top of the screen, pre-seeded from the last entry in `data/history.csv`.
  - Two-column menu grid (`[A]`–`[L]`) with standalone `[M] Exit`.

## Project Structure

```text
calculator/
├── include/
│   ├── conversions.h
│   ├── history.h
│   └── math_ops.h
├── src/
│   ├── conversions.cpp
│   ├── history.cpp
│   ├── main.cpp
│   └── math_ops.cpp
├── data/
│   └── history.csv
└── README.md
```

## Build & Run

From the `calculator/` directory:

```powershell
g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp src/math_ops.cpp src/conversions.cpp src/history.cpp -o calc_app.exe
.\calc_app.exe
```