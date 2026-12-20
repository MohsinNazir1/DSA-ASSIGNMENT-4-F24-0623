DSA Assignment 4 — Information & Navigation System#
Student: Mohsin Nazir | Roll: F24-0623 | University: University of Haripur
Department: Information Technology | Course: Data Structures and Algorithms

Build and run#
g++ -std=c++11 -Wall -Wextra Source_Code/Assignment4.cpp -o assignment4
./assignment4
Windows (MinGW): g++ -std=c++11 Source_Code/Assignment4.cpp -o assignment4.exe then assignment4.exe.

Included#
Hash table with separate chaining and linear probing.
Binary search tree with traversals, height, min/max, search and root deletion using inorder successor.
Weighted undirected adjacency-list graph, BFS and DFS.
Manually implemented array-based binary min-heap and lazy-insertion Dijkstra.
Kahn topological sort and cycle detection using an array queue.
Personalized values: RR=23, T=2, U=3, m=14, start=2, destination=5; BST keys 23,36,49,62,75,88,1,14,27,40.
IMPORTANT BEFORE SUBMISSION#
The graph edge weights in this starter implementation are illustrative test values, not verified Google Maps measurements. Replace them with distances you personally measure in Google Maps, keep the same travel mode, and capture three original route screenshots. The DFS/BFS implementation currently follows adjacency insertion order; sort each vertex's neighbours alphabetically by the corresponding place names before final evidence if required by your instructor. Store genuine, unedited full-screen practical screenshots in Screenshots/.
