# Flight Management System
## Integrated Project: Modules 1, 2 and 3

### 1. Project Overview

The Flight Management System is a C++ project that combines three data structures to manage flight records, runway operations, and airport connections.

The project is developed in three modules:

1. Module 1: BST Flight Database
2. Module 2: Runway Command using Priority Queue and Max Heap
3. Module 3: Airport Network using Graph and Breadth First Search (BFS)

Each module introduces a different data structure and extends the functionality of the Flight Management System. The final implementation integrates all three modules into one program with a single main function.

### 2. Module 1: BST Flight Database

**Data Structure: Binary Search Tree (BST)**

The first module uses a Binary Search Tree to store and manage flight records.

Each flight is identified by a unique Flight ID. The BST organizes flights according to their IDs.

The left subtree contains smaller Flight IDs, while the right subtree contains greater Flight IDs.

#### Main Features

**1. Insert a Flight**

Allows the user to add a new flight record to the BST using a unique Flight ID.

**2. Search for a Flight**

Searches for a flight using its Flight ID and displays its information if found.

**3. Delete a Flight**

Removes a flight from the BST while maintaining the Binary Search Tree properties.

**4. Display Flights**

Uses inorder traversal to display flight IDs in ascending order.

**5. Update Flight Information**

Allows the user to modify supported flight information.

**6. Flight Status Management**

Manages flight statuses, including Scheduled, Delayed and Cancelled.

**7. Find Your Perfect Flight**

Allows users to search for flights according to their selected source, destination and four priority ratings:

1. Comfort
2. Safety
3. Punctuality
4. Medical Assistance

Each rating can differ from the user's selected priority by a maximum of one point.

**8. File Handling**

Saves flight records in `flights.txt` and loads them when the program starts.

Flight records are saved using preorder traversal to preserve the BST structure when the records are loaded again.

### 3. Module 2: Runway Command

**Data Structure: Priority Queue using Max Heap**

The second module extends the Flight Management System by introducing a priority based runway management system.

All flights waiting for runway operations are stored in an array based Max Heap.

The system uses flight status and delay information to calculate flight priority.

#### Priority Calculation

The priority scores are calculated as follows:

| Flight Status | Priority Score |
|---|---|
| Emergency | 300 + Delay Minutes |
| Delayed | 200 + Delay Minutes |
| Scheduled | 100 |

When two flights have equal priority scores, the system considers their departure times. The flight with the earlier departure time receives higher priority. If departure times are also equal, the flight with the lower Flight ID receives higher priority.

#### Main Features

**1. Register Flight**

Adds an existing flight from the BST to the runway priority queue.

**2. Calculate Flight Priority**

Calculates the priority score using the flight's current status and delay minutes.

**3. Max Heap Operations**

The implementation follows the standard Max Heap operations:

1. MAX HEAPIFY
2. BUILD MAX HEAP
3. HEAP MAXIMUM
4. EXTRACT MAX
5. INCREASE KEY
6. INSERT

**4. View Next Flight**

Displays the flight with the highest priority without removing it from the queue.

**5. Clear Flight**

Removes the highest priority flight from the runway queue.

**6. Declare Emergency**

Changes a flight's status to Emergency and updates the heap according to its new priority.

**7. Report Runway Delay**

Updates the flight's delay information and adjusts its priority in the heap.

**8. Display Departure Board**

Displays the waiting flights in descending priority order.

**9. Priority Queue File Handling**

Saves and loads the flights waiting in the runway queue using `priority_flights.txt`.

The priority queue stores pointers to existing BST flight records rather than creating separate copies of those records.

### 4. Module 3: Airport Network

**Data Structure: Graph**

The third module introduces a Graph to represent connections between airports.

Airports are represented as vertices, while flight connections between airports are represented as edges.

The graph allows the system to explore airport connectivity and find available routes.

#### Main Features

**1. Display Airport Network**

Displays the airport network and its connections.

**2. Find Reachable Airports**

Uses Breadth First Search (BFS) to identify airports reachable from a selected starting airport.

**3. Find Direct Routes**

Checks whether a direct flight connection exists between two selected airports and displays the corresponding flight information.

**4. Find All Routes**

Finds the available routes between two selected airports by exploring the airport network.

**5. Flight and Network Management**

Supports the network operations provided in the integrated program, including the removal of flight connections when a flight is deleted.

### 5. Flight Record Information

Each flight record contains the following information:

1. Flight ID
2. Source
3. Destination
4. Airline
5. Departure Time
6. Arrival Time
7. Flight Duration
8. Ticket Price in PKR
9. Flight Status
10. Delay Minutes
11. Comfort Rating
12. Safety Rating
13. Punctuality Rating
14. Medical Assistance Rating

### 6. Files Included

The project uses the following files:

**main.cpp**

Contains the integrated C++ implementation of all three modules, including BST operations, Max Heap operations, Graph operations, file handling and menus.

**flights.txt**

Stores all flight records maintained in the BST.

The records are stored using space separated values without commas. Text fields must be single words.

**priority_flights.txt**

Stores the flights currently waiting in the runway priority queue.

The records are stored using comma separated values. Each record contains the flight information and its saved priority score.

**README.md**

Provides an overview of the project, its modules, features, and instructions for compiling and running the program.

### 7. File Handling

The project uses two separate data files to maintain flight information.

#### flights.txt

This file stores all flight records in the BST.

When the program starts, the saved records are loaded into the BST. When flight records are saved, preorder traversal is used to preserve the original BST structure.

#### priority_flights.txt

This file stores the flights currently waiting in the runway priority queue.

When the program starts, the system reads the saved Flight IDs and searches for their corresponding records in the BST.

The priority of each loaded flight is recalculated using its current status and delay information.

Both files should be kept in the same working directory as the executable program.

### 8. Technologies and Concepts Used

**Programming Language:** C++

**Data Structures:**

1. Binary Search Tree
2. Array Based Max Heap
3. Priority Queue
4. Graph

**Algorithms:**

1. BST Insertion, Searching and Deletion
2. Inorder Traversal
3. Preorder Traversal
4. Max Heap Operations
5. Heap Sort
6. Breadth First Search (BFS)
7. Graph Traversal and Route Searching

**File Handling:**

1. Input File Streams
2. Output File Streams
3. Reading and Writing Flight Records

### 9. Repository Structure

The project repository contains the following files:

```text
flight-management-system/
│
├── main.cpp
├── flights.txt
├── priority_flights.txt
├── README.md
└── Testing_Report.pdf
```

Any additional header or source files required by the implementation should also be included.

### 10. How to Compile and Run

The project can be compiled using a C++ compiler such as GCC.

**Step 1: Open the project directory**

Open the project folder in Visual Studio Code or a terminal.

**Step 2: Compile the program**

If the complete implementation is contained in `main.cpp`, use:

```bash
g++ main.cpp -o flight_system
```

If the project uses additional source files, include them in the compilation command.

**Step 3: Run the program**

On Windows using the MinGW or MSYS2 environment:

```bash
./flight_system.exe
```

Alternatively, in a compatible terminal:

```bash
./flight_system
```

**Step 4: Use the program**

Follow the displayed menus to access the BST Flight Database, Runway Command and Airport Network operations.

Make sure that `flights.txt` and `priority_flights.txt` are present in the program's working directory before running the application.

### 11. Conclusion

The integrated Flight Management System demonstrates the practical application of three important data structures.

The Binary Search Tree manages flight records, the Max Heap handles runway priorities, and the Graph represents airport connections and supports route searching through BFS.

By combining these structures, the project provides an integrated system for managing flight information, runway operations and airport connectivity.
