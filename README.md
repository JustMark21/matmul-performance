# Matrix multiplication performance

Work in progress. I write matrix multiplication in C++, measure its speed, and find out what makes it slow.

## Progress

- [x] Basic triple-loop (ijk) version on a flat, row-major array
- [x] Correctness checks: a 2×2 case with a known answer, and a 256×256 random matrix times the identity
- [ ] Time it at several matrix sizes
- [ ] Profile it with HPCToolkit
- [ ] Try other loop orders and blocking
- [ ] Use all CPU cores with OpenMP

## Build and run

    g++ -O2 -std=c++17 src/matmul.cpp -o matmul
    ./matmul

## Machine

Intel Core Ultra 9 275HX (24 cores), running Linux under WSL. Full details: [results/machine.txt](results/machine.txt)
