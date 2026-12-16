# Data Structures and Algorithms — Assignment 4

## University of Haripur
**Department of Information Technology**

### Student Information

- **Name:** Zain Hassan
- **Roll Number:** F24-0870
- **Section:** A
- **Assignment:** 4
- **Submission Date:** 18 December 2026
- **Language:** C++

## Project Title

**University/City Information and Navigation System**

## Project Description

This project demonstrates the practical implementation of hashing, Binary Search Trees (BST), graph algorithms, Dijkstra's shortest-path algorithm, and topological sorting using C++.

The application represents a university/city information and navigation system. It organizes location records, handles searching and deletion, represents road connections, finds shortest routes, and manages task dependencies.

## Personalized Parameters

The personalized values are calculated using the last two digits of the roll number.

- RR = 70
- T = 7
- U = 0

### Hash Table

Hash table size:

`m = 11 + (70 % 5) = 11`

Hash function:

`h(key) = (ASCII Sum(key) + 70) % 11`

### Binary Search Tree Keys

Formula:

`key_i = (70 + 13 × i) % 100`

Generated keys in insertion order:

`70, 83, 96, 9, 22, 35, 48, 61, 74, 87`

### Graph Parameters

- Starting Vertex = `70 % 7 = 0`
- Destination Vertex = `(70 + 3) % 7 = 3`

## Implemented Data Structures and Algorithms

### 1. Hash Table
- Separate chaining
- Linear probing
- Insertion
- Searching
- Deletion
- Collision handling
- Load factor calculation

### 2. Binary Search Tree (BST)
- Insertion
- Searching
- Deletion
- Inorder traversal
- Preorder traversal
- Postorder traversal
- Minimum and maximum key
- Tree height calculation

### 3. Graph
- Seven location vertices
- Undirected weighted graph
- Adjacency list representation
- Breadth-First Search (BFS)
- Depth-First Search (DFS)
- Road distances in kilometres

### 4. Dijkstra's Algorithm
- Array-based binary min-heap
- Heap insertion
- Extract minimum
- Shortest distance calculation
- Predecessor tracking
- Shortest path reconstruction

### 5. Topological Sorting
- Directed dependency graph
- Kahn's Algorithm
- Indegree calculation
- Topological ordering
- Cycle detection

## Compilation and Execution

Make sure that GCC/G++ is installed and configured on your computer.

Open the VS Code terminal in the project folder.

### Compile

```bash
g++ ass4.cpp -o ass4.exe
```

### Run

For Windows PowerShell:

```powershell
.\ass4.exe
```

## Project Folder Structure

```text
DSA-Assignment-4-F24-0870/
│
├── README.md
│
├── ass4.cpp
│
├── ass4.exe
│
├── Screenshots/
│   ├── Hash_Table/
│   ├── BST/
│   ├── Graph_BFS_DFS/
│   ├── Dijkstra/
│   └── Topological_Sorting/
│
└── Report/
    └── Assignment4_Report.pdf
```

## Practical Evidence

The submission should include original screenshots showing:

- Hash table chaining and linear probing.
- BST insertion, traversals, searching and deletion.
- Hand-drawn BST diagram.
- Seven selected locations and road connections.
- BFS and DFS traversal.
- Google Maps road-distance evidence.
- Dijkstra's shortest paths and min-heap states.
- Topological sorting and cycle detection.

## Important Notes

- All required data structures and algorithms must be implemented manually in C++.
- Built-in STL containers and pre-built DSA algorithms must not replace the required implementations.
- Use original screenshots of actual program execution.
- Include the final report and complete source code in the GitHub repository.
- Sign every page of the printed report.

---

**Prepared by:** Zain Hassan  
**Roll Number:** F24-0870  
**Section:** A  
**University of Haripur**
