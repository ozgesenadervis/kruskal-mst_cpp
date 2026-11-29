# Kruskal and Prim Algorithms – Minimum Spanning Tree

## Project Description
This project implements two Minimum Spanning Tree (MST) algorithms, Kruskal's Algorithm and Prim's Algorithm, using C++.

The program finds the minimum total cost of connecting all vertices in a weighted undirected graph. It also compares both algorithms based on their results and execution times.

## Features
- Implementation of Kruskal's Algorithm
- Implementation of Prim's Algorithm
- Cycle detection
- Connectivity checking
- Input validation
- Selected and rejected edge reporting
- Minimum spanning tree cost calculation
- Execution time measurement
- Algorithm complexity analysis
- Comparison of both algorithms

## Languages
- C++

## Algorithm Complexity
| Algorithm | Time Complexity | Space Complexity |
|---|---|---|
| Kruskal's Algorithm | O(E log E) | O(V + E) |
| Prim's Algorithm | O(E log V) | O(V + E) |

## How to Run
1. Clone the repository.
2. Open the project in a C++ IDE or compiler.
3. Compile and run the source code.
4. Enter the number of vertices and edges.
5. Enter each edge with its start vertex, end vertex, and cost.

## Example Input
```text
Number of vertices: 4
Number of edges: 5

0 1 10
0 2 6
0 3 5
1 3 15
2 3 4
```

## Expected Result
Both algorithms should find the same Minimum Spanning Tree cost:
```text
Minimum Cost: 19
```

## Purpose
The purpose of this project is to understand and compare two different approaches to solving the Minimum Spanning Tree problem using graph algorithms.

## Screenshots
### Kruskal's Algorithm
![Kruskal](screenshots/kruskal.png)

### Prim's Algorithm
![Prim](screenshots/prim.png)

### Performance Comparison
![Performance](screenshots/performance.png)

## Author
Özge Sena Derviş
Computer Engineering Student
