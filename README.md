# Matrix multiplication performance

## Result

I made matrix multiplication in C++ about 8.5 times faster by changing only the order of the loops. For two 1024 x 1024 matrices the time went from 2.67 seconds to 0.31 seconds. The math and the compiler flags are the same in both versions.

## My computer

I ran everything on an Intel Core Ultra 9 275HX with 24 cores and 36 MB of L3 cache. It runs Linux under WSL, and my program uses only one core. Full details are in [results/machine.txt](results/machine.txt).

## How to run it

You need Linux and g++. The first command builds the program, the second one runs the correctness tests, and the third one measures one loop order at one matrix size.

```
g++ -O2 -std=c++17 src/matmul.cpp -o matmul
./matmul
./matmul ikj 1024
```

It prints the loop order, the matrix size, the time in seconds and the speed in GFLOP/s. You can replace `ikj` with `ijk`, `jik`, `jki`, `kij` or `kji`.

## What I measured

Matrix multiplication has three loops, i, j and k, and they can go in six different orders. I ran each order three times with 1024 x 1024 matrices and kept the fastest time. The chart shows the speed in GFLOP/s, which is billions of math operations per second, so higher is better.

![Loop orders](results/orders.png)

## Why the loop order matters

When the CPU reads a number from memory, it also gets the neighbors of that number and keeps them in the cache. In ikj the inner loop moves through numbers that are right next to each other, so the next value is usually already there. In ijk the inner loop jumps a whole row ahead in matrix B every time, so the CPU has to wait for memory much more.

## What HPCToolkit showed

HPCToolkit is a profiler that shows where a program spends its time. In the ijk version 99.8% of the time was in the inner loop, 7.93 out of 7.94 seconds for all three runs. In the ikj version the inner loop still takes most of the time, but it went down to 0.99 seconds.

The ijk version:

![HPCToolkit profile of ijk](results/Initial_test.png)

The ikj version:

![HPCToolkit profile of ikj](results/second_test.png)

## What I learned

I learned that the inner loop should move through the numbers that are right next to the current value. I also tested this on a simpler program that sums a 4096 x 4096 matrix, and going row by row was about 20 times faster than column by column. Additionally, compiler flags matter, because changing `-O2` to `-O3` took ikj from 0.31 to 0.18 seconds.
