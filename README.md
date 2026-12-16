# advent-of-code-cpp
My first attempt to participate in Advent of Code without LLM-assistance as practice for C++ and Data structures and algorithms.
When a sophisticated, hard-to-maintain optimization competes with readable, clean code, choose the clean code. Optimize freely when it doesn't cost readability.

Compiled with `g++ 15.2.0`: `g++ main.cpp -std=c++20 -Wall -Werror -Weffc++ -Wextra -Wconversion -Wsign-conversion -O2 -o main`.

## Completed problems
Execution time is measured on a laptop with Ubuntu 26.04.1 LTS, AMD Ryzen 7 5825U, 16GB RAM (plugged in). Input parsing time is included in the measured time.
Each solution is run 3 times and the best time is reported.
|Problem|Complexity|Execution time, ms| Comment |
|:---:|:---:|:---:|:-:|
| 1-I | O(n) | 0.171862 | |
| 1-II | O(n) | 0.155882 | |
| 2-I | O(n) | 0.023594 | |
| 2-II | O(n) | 0.012553 | |
| 3-I | O(height*width) | 0.250921 | |
| 3-II | O(height^3*width^3) | 371.891 | |
| 4-I | O(n^2) | 0.807694 | |
| 4-II | O(n^2) | 571.9 | |
| 5-I | O(n^3 * log n) | 0.030928 | |
| 5-II | O(max * n) | 2.43006 | |
| 6-I | O(n) | 0.648074 | Complexity is assumed given the input with unique IDs (as provided). If hash collission takes place then worst-case is O(n^2). Version gased on GridMap replaced with `std::array<int>` will provide O(n) |
| 6-II | O(n) | 0.629839 | Complexity is assumed given the input with unique IDs (as provided). If hash collission takes place then worst-case is O(n^2). Version gased on GridMap replaced with `std::array<int>` will provide O(n) |
