# Kruskal's Minimum Spanning Tree (MST)
A C++ implementation of Kruskal's Algorithm to find the Minimum Spanning Tree (MST) of a weighted graph.

## Project Description
This project implements Kruskal's Algorithm to generate a Minimum Spanning Tree (MST) for a weighted graph.
The project models a fiber optic cable network, where nodes represent network points and edges represent possible connections with associated costs.

The goal is to determine the minimum-cost network that connects all nodes without forming cycles. Kruskal's Algorithm achieves this by selecting the lowest-cost edges while maintaining connectivity.

## Concepts and Data Structures Used
Graph Data Structure
Disjoint Set Union (DSU / Union-Find)
Path Compression
Union by Rank
Greedy Algorithm

The Disjoint Set Union structure is used to track connected components and prevent cycle formation while building the Minimum Spanning Tree.

## Algorithm Steps
1. Sort all edges in ascending order based on their weights.
2. Initially place each vertex in its own set.
3. Process the edges one by one, starting with the lowest weight.
4. If an edge connects two different sets, add it to the MST.
5. Merge the sets using the Union-Find structure.
6. Continue until V - 1 edges have been selected.

## Programming Language
C++

## Project Visualization
![Minimum Spanning Tree](kruskal-mst-output.png)
![Minimum Spanning Tree](kruskal-mst-visualization.png)

## Author
Özge Sena Derviş
Computer Engineering Student
