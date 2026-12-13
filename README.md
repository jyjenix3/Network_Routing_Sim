Network Routing Simulator

A console-based network routing simulation system developed using C programming. This project simulates a small computer network where routers are connected through links, packets are transmitted through the shortest available routes, and network failures can be simulated and restored.

Project Overview

The Adaptive Network Routing Simulator demonstrates how data packets can travel through a network using shortest-path routing and priority-based scheduling.

It uses graph representation, Dijkstra's Algorithm, Merge Sort, and Linked List to manage network communication.

Features
Add / Update Network Link: Connect routers or update the cost of an existing link.
Display Network Graph: View the network topology using an adjacency matrix.
Add Packets: Add packets with source, destination, and priority.
Schedule and Transmit Packets: Process higher-priority packets first and find their shortest routes.
Simulate Link Failure: Temporarily disable a network connection.
Restore Network Link: Restore a previously failed connection.
Display Routing Table: View available routes and their costs.
View Packet Logs: Display packet transmission history.
Network Performance Report: Show successful transmissions, failed transmissions, and average transmission cost.
Algorithms Used
Algorithm / Data Structure	Purpose
Dijkstra's Algorithm	Find the shortest route between routers
Merge Sort	Sort packets by priority
Adjacency Matrix	Represent the network graph
Array	Store packet information
Linked List	Maintain packet transmission logs
Project Structure
text
Adaptive-Network-Routing-Simulator/
│
├── main.c
├── t.txt
└── README.md

Requirements
C Compiler (GCC recommended)
Code::Blocks, VS Code, or any C-supported IDE
Basic knowledge of C programming
How to Run

Windows:

bash
simulator.exe

Network Data File

The project uses t.txt to store the network graph.

Example of a 5-router network:

text
5
0 2 5 0 0
2 0 1 4 0
5 1 0 2 6
0 4 2 0 3
0 0 6 3 0

The first number represents the total number of routers.
The remaining values represent the connection costs.
0 means there is no direct connection between two routers.

Keep t.txt in the same directory as main.c or the compiled program.

Time Complexity
Algorithm	Time Complexity
Dijkstra's Algorithm (Adjacency Matrix)	O(V²)
Merge Sort	O(P log P)

Here, V represents the number of routers and P represents the number of packets.

Important Notes
Network graph changes are automatically saved in t.txt.
Packet logs are stored temporarily in memory.
Failed-link restoration information is maintained during program execution.
Packet logs and temporary failure information are not preserved after closing the program.
Learning Objectives

This project demonstrates practical applications of:

Graph representation and traversal concepts
Shortest-path algorithms
Sorting algorithms
Arrays and structures
Linked Lists
File Handling
Menu-driven programming in C
