# flightPathDijkstra
Assignment 1 (C) for CS21003 - Multi-Paradigm Programming

NOTE: Starter files were used. Only adj_list.c, adj_matrix.c, dijkstra.c and roi.c were edited/created by me

## Task Description
A commercial airline company has employed you as a member of their software development team
to help them maximise their return on investment (ROI) by optimising their flight schedule. Part of
the process involves helping them decide on the routes that reduce their flight time because this
would, in turn, reduce their expenditure on aviation fuel. It has been decided that the best way to
represent the flight routes will be to use a GRAPH data structure, where the nodes on the graph will
represent the arrival/departure cities on the flight schedule, and the edges on the graph will
represent the paths that connect the different cities together.

## Guide to Compile
``` shell
# Clone this repo

# Open command prompt

# Navigate to this folder e.g.
cd flightPathDijkstra

# Compile using gcc
gcc tester.c my_malloc.c adj_matrix.c dijkstra.c adj_list.c
```