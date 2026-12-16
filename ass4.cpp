
#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;

// ============================================================
// DATA STRUCTURES AND ALGORITHMS - ASSIGNMENT 4
// Student: Zain Hassan
// Roll No: F24-0870
// Section: A
// ============================================================

const int RR = 70;
const int T = 7;
const int U = 0;
const int TABLE_SIZE = 11;
const int V = 7;

// -------------------- PROGRAM BANNER -------------------------

void showBanner() {
    time_t now = time(0);

    cout << "\n====================================================\n";
    cout << "          DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                  ASSIGNMENT 4\n";
    cout << "====================================================\n";
    cout << "Student Name : Zain Hassan\n";
    cout << "Roll Number  : F24-0870\n";
    cout << "Section      : A\n";
    cout << "Date and Time: " << ctime(&now);
    cout << "====================================================\n";
}

// ============================================================
// PART 1: HASH TABLE USING SEPARATE CHAINING
// ============================================================

struct HashNode {
    string key;
    HashNode* next;

    HashNode(string value) {
        key = value;
        next = NULL;
    }
};

class ChainingHash {
private:
    HashNode* table[TABLE_SIZE];
    int count;

    int hashFunction(string key) {
        int sum = 0;

        for (int i = 0; i < (int)key.length(); i++) {
            sum += (int)key[i];
        }

        return (sum + RR) % TABLE_SIZE;
    }

public:
    ChainingHash() {
        count = 0;

        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i] = NULL;
        }
    }

    void insert(string key) {
        int index = hashFunction(key);

        HashNode* current = table[index];

        while (current != NULL) {
            if (current->key == key) {
                cout << "Duplicate key ignored: " << key << endl;
                return;
            }
            current = current->next;
        }

        HashNode* newNode = new HashNode(key);
        newNode->next = table[index];
        table[index] = newNode;

        count++;

        cout << "Inserted: " << key
             << " | Hash Index: " << index << endl;
    }

    bool search(string key) {
        int index = hashFunction(key);
        HashNode* current = table[index];

        while (current != NULL) {
            if (current->key == key) {
                return true;
            }
            current = current->next;
        }

        return false;
    }

    void deleteKey(string key) {
        int index = hashFunction(key);

        HashNode* current = table[index];
        HashNode* previous = NULL;

        while (current != NULL) {
            if (current->key == key) {
                if (previous == NULL) {
                    table[index] = current->next;
                } else {
                    previous->next = current->next;
                }

                delete current;
                count--;

                cout << "Deleted successfully: " << key << endl;
                return;
            }

            previous = current;
            current = current->next;
        }

        cout << "Key not found for deletion.\n";
    }

    void display() {
        cout << "\nHASH TABLE - SEPARATE CHAINING\n";

        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "[" << i << "] ";

            HashNode* current = table[i];

            if (current == NULL) {
                cout << "EMPTY";
            }

            while (current != NULL) {
                cout << current->key;

                if (current->next != NULL) {
                    cout << " -> ";
                }

                current = current->next;
            }

            cout << endl;
        }

        cout << "Load Factor = " << count
             << " / " << TABLE_SIZE
             << " = " << fixed << setprecision(2)
             << (double)count / TABLE_SIZE << endl;
    }

    ~ChainingHash() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashNode* current = table[i];

            while (current != NULL) {
                HashNode* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }
};

// -------------------- LINEAR PROBING -------------------------

class LinearProbingHash {
private:
    string table[TABLE_SIZE];
    int collisions;

    int hashFunction(string key) {
        int sum = 0;

        for (int i = 0; i < (int)key.length(); i++) {
            sum += (int)key[i];
        }

        return (sum + RR) % TABLE_SIZE;
    }

public:
    LinearProbingHash() {
        collisions = 0;

        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i] = "";
        }
    }

    void insert(string key) {
        int index = hashFunction(key);
        int originalIndex = index;
        int probes = 0;

        while (table[index] != "" && table[index] != key) {
            collisions++;
            probes++;

            index = (index + 1) % TABLE_SIZE;

            if (probes >= TABLE_SIZE) {
                cout << "Hash table is full!\n";
                return;
            }
        }

        if (table[index] == key) {
            cout << "Duplicate key ignored: " << key << endl;
            return;
        }

        table[index] = key;

        cout << "Inserted: " << key
             << " | Hash Index: " << originalIndex
             << " | Final Index: " << index
             << " | Collisions: " << probes << endl;
    }

    bool search(string key) {
        int index = hashFunction(key);
        int start = index;

        while (table[index] != "") {
            if (table[index] == key) {
                return true;
            }

            index = (index + 1) % TABLE_SIZE;

            if (index == start) {
                break;
            }
        }

        return false;
    }

    void display() {
        cout << "\nHASH TABLE - LINEAR PROBING\n";

        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "[" << i << "] ";

            if (table[i] == "") {
                cout << "EMPTY";
            } else {
                cout << table[i];
            }

            cout << endl;
        }

        cout << "Total insertion collisions: "
             << collisions << endl;
    }
};

void runHashing() {
    cout << "\n========== PART 1: HASHING ==========\n";

    cout << "RR = " << RR << endl;
    cout << "Hash Table Size = 11 + (70 mod 5) = "
         << TABLE_SIZE << endl;

    cout << "Hash Function: (ASCII Sum(key) + RR) mod 11\n";

    string keys[10] = {
        "Home of Zain Hassan",
        "University of Haripur",
        "DHQ Hospital Haripur",
        "Haripur Main Bazaar",
        "Haripur General Bus Stand",
        "Haripur Railway Station",
        "TMA Park Haripur",
        "Khalabat Township",
        "Khanpur Dam",
        "Mang Haripur"
    };

    ChainingHash chaining;

    cout << "\n--- INSERTING USING CHAINING ---\n";

    for (int i = 0; i < 10; i++) {
        chaining.insert(keys[i]);
    }

    chaining.display();

    cout << "\n--- SEARCHING USING CHAINING ---\n";

    cout << "University of Haripur: "
         << (chaining.search("University of Haripur")
             ? "FOUND" : "NOT FOUND") << endl;

    cout << "Unknown Place Haripur: "
         << (chaining.search("Unknown Place Haripur")
             ? "FOUND" : "NOT FOUND") << endl;

    cout << "\n--- DELETION USING CHAINING ---\n";

    chaining.deleteKey("Haripur Railway Station");
    chaining.display();

    LinearProbingHash linear;

    cout << "\n--- INSERTING USING LINEAR PROBING ---\n";

    for (int i = 0; i < 10; i++) {
        linear.insert(keys[i]);
    }

    linear.display();

    cout << "\n--- SEARCHING USING LINEAR PROBING ---\n";

    cout << "University of Haripur: "
         << (linear.search("University of Haripur")
             ? "FOUND" : "NOT FOUND") << endl;

    cout << "Unknown Place Haripur: "
         << (linear.search("Unknown Place Haripur")
             ? "FOUND" : "NOT FOUND") << endl;

    cout << "\nComparison:\n";
    cout << "Chaining stores colliding keys in linked lists.\n";
    cout << "Linear probing searches the next available array position.\n";
    cout << "The collision count depends on the selected keys and hash indices.\n";
}

// ============================================================
// PART 2: BINARY SEARCH TREE
// ============================================================

struct TreeNode {
    int data;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int value) {
        data = value;
        left = NULL;
        right = NULL;
    }
};

class BST {
private:
    TreeNode* root;

    TreeNode* insertNode(TreeNode* node, int value) {
        if (node == NULL) {
            return new TreeNode(value);
        }

        if (value < node->data) {
            node->left = insertNode(node->left, value);
        } else if (value > node->data) {
            node->right = insertNode(node->right, value);
        }

        return node;
    }

    void inorder(TreeNode* node) {
        if (node == NULL) return;

        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    void preorder(TreeNode* node) {
        if (node == NULL) return;

        cout << node->data << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void postorder(TreeNode* node) {
        if (node == NULL) return;

        postorder(node->left);
        postorder(node->right);
        cout << node->data << " ";
    }

    int height(TreeNode* node) {
        if (node == NULL) return -1;

        int leftHeight = height(node->left);
        int rightHeight = height(node->right);

        return 1 + (leftHeight > rightHeight
                    ? leftHeight : rightHeight);
    }

    TreeNode* minimum(TreeNode* node) {
        while (node != NULL && node->left != NULL) {
            node = node->left;
        }

        return node;
    }

    TreeNode* maximum(TreeNode* node) {
        while (node != NULL && node->right != NULL) {
            node = node->right;
        }

        return node;
    }

    TreeNode* searchNode(TreeNode* node, int value) {
        if (node == NULL || node->data == value) {
            return node;
        }

        if (value < node->data) {
            return searchNode(node->left, value);
        }

        return searchNode(node->right, value);
    }

    TreeNode* deleteNode(TreeNode* node, int value) {
        if (node == NULL) return NULL;

        if (value < node->data) {
            node->left = deleteNode(node->left, value);
        } else if (value > node->data) {
            node->right = deleteNode(node->right, value);
        } else {
            if (node->left == NULL) {
                TreeNode* temp = node->right;
                delete node;
                return temp;
            }

            if (node->right == NULL) {
                TreeNode* temp = node->left;
                delete node;
                return temp;
            }

            TreeNode* successor = minimum(node->right);
            node->data = successor->data;
            node->right = deleteNode(node->right,
                                     successor->data);
        }

        return node;
    }

    void displayTree(TreeNode* node, int space) {
        if (node == NULL) return;

        space += 5;

        displayTree(node->right, space);

        cout << endl;

        for (int i = 5; i < space; i++) {
            cout << " ";
        }

        cout << node->data << endl;

        displayTree(node->left, space);
    }

    void destroy(TreeNode* node) {
        if (node == NULL) return;

        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() {
        root = NULL;
    }

    void insert(int value) {
        root = insertNode(root, value);
    }

    void showInorder() {
        inorder(root);
        cout << endl;
    }

    void showPreorder() {
        preorder(root);
        cout << endl;
    }

    void showPostorder() {
        postorder(root);
        cout << endl;
    }

    void showHeight() {
        cout << height(root) << endl;
    }

    void showMinimumMaximum() {
        TreeNode* low = minimum(root);
        TreeNode* high = maximum(root);

        if (low != NULL && high != NULL) {
            cout << "Smallest key: " << low->data << endl;
            cout << "Largest key : " << high->data << endl;
        }
    }

    void search(int value) {
        cout << "Searching " << value << ": ";

        if (searchNode(root, value) != NULL) {
            cout << "FOUND\n";
        } else {
            cout << "NOT FOUND\n";
        }
    }

    void deleteKey(int value) {
        root = deleteNode(root, value);
    }

    void display() {
        displayTree(root, 0);
        cout << endl;
    }

    ~BST() {
        destroy(root);
    }
};

void runBST() {
    cout << "\n========== PART 2: BINARY SEARCH TREE ==========\n";

    int keys[10];

    cout << "Generated BST keys:\n";

    for (int i = 0; i < 10; i++) {
        keys[i] = (RR + 13 * i) % 100;
        cout << keys[i] << " ";
    }

    cout << "\n\nInserting keys in required order...\n";

    BST tree;

    for (int i = 0; i < 10; i++) {
        tree.insert(keys[i]);
        cout << "Inserted: " << keys[i] << endl;
    }

    cout << "\nBST Structure:\n";
    tree.display();

    cout << "\nInorder Traversal: ";
    tree.showInorder();

    cout << "Preorder Traversal: ";
    tree.showPreorder();

    cout << "Postorder Traversal: ";
    tree.showPostorder();

    cout << "Tree Height (edges): ";
    tree.showHeight();

    tree.showMinimumMaximum();

    int searchKey = keys[5];

    cout << "\nSearch key_5 = " << searchKey << endl;
    tree.search(searchKey);

    cout << "\nDeleting root key_0 = " << keys[0] << endl;
    tree.deleteKey(keys[0]);

    cout << "\nUpdated BST:\n";
    tree.display();

    cout << "Updated Inorder Traversal: ";
    tree.showInorder();
}

// ============================================================
// PART 3: GRAPH, ADJACENCY MATRIX, BFS AND DFS
// ============================================================

string locations[V] = {
    "University of Haripur",
    "DHQ Hospital Haripur",
    "Haripur Main Bazaar",
    "General Bus Stand Haripur",
    "Haripur Railway Station",
    "TMA Park Haripur",
    "Khalabat Township"
};

int graph[V][V] = {0};

void addRoad(int a, int b, int distance) {
    graph[a][b] = distance;
    graph[b][a] = distance;
}

void sortNeighbours(int neighbours[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (locations[neighbours[j]] >
                locations[neighbours[j + 1]]) {

                int temp = neighbours[j];
                neighbours[j] = neighbours[j + 1];
                neighbours[j + 1] = temp;
            }
        }
    }
}

void displayGraph() {
    cout << "\nLOCATION TABLE\n";

    for (int i = 0; i < V; i++) {
        cout << i << " : " << locations[i] << endl;
    }

    cout << "\nADJACENCY LIST WITH DISTANCES\n";

    for (int i = 0; i < V; i++) {
        cout << locations[i] << " -> ";

        for (int j = 0; j < V; j++) {
            if (graph[i][j] > 0) {
                cout << locations[j] << " ("
                     << graph[i][j] << " km), ";
            }
        }

        cout << endl;
    }
}

void BFS(int start) {
    bool visited[V] = {false};
    int queue[V];
    int front = 0, rear = 0;

    int neighbours[V];

    visited[start] = true;
    queue[rear++] = start;

    cout << "\nBFS Traversal:\n";

    while (front < rear) {
        int current = queue[front++];

        cout << locations[current] << endl;

        int count = 0;

        for (int i = 0; i < V; i++) {
            if (graph[current][i] > 0 && !visited[i]) {
                neighbours[count++] = i;
            }
        }

        sortNeighbours(neighbours, count);

        for (int i = 0; i < count; i++) {
            int next = neighbours[i];

            if (!visited[next]) {
                visited[next] = true;
                queue[rear++] = next;
            }
        }
    }
}

void DFS_Visit(int current, bool visited[]) {
    visited[current] = true;

    cout << locations[current] << endl;

    int neighbours[V];
    int count = 0;

    for (int i = 0; i < V; i++) {
        if (graph[current][i] > 0 && !visited[i]) {
            neighbours[count++] = i;
        }
    }

    sortNeighbours(neighbours, count);

    for (int i = 0; i < count; i++) {
        int next = neighbours[i];

        if (!visited[next]) {
            DFS_Visit(next, visited);
        }
    }
}

void DFS(int start) {
    bool visited[V] = {false};

    cout << "\nDFS Traversal:\n";

    DFS_Visit(start, visited);
}

void buildGraph() {
    // IMPORTANT:
    // These are sample distances for demonstrating the code.
    // Verify every road distance using Google Maps and replace
    // these values with your own measured distances in km.

    addRoad(0, 1, 4);
    addRoad(0, 2, 3);
    addRoad(0, 3, 5);
    addRoad(1, 2, 2);
    addRoad(1, 4, 6);
    addRoad(2, 3, 2);
    addRoad(2, 5, 4);
    addRoad(3, 4, 3);
    addRoad(3, 6, 7);
    addRoad(4, 5, 5);
    addRoad(5, 6, 6);
}

void runGraph() {
    cout << "\n========== PART 3: GRAPH ==========\n";

    cout << "Personalized starting vertex = "
         << RR << " mod 7 = 0\n";

    cout << "Personalized destination vertex = "
         << "(70 + 3) mod 7 = 3\n";

    buildGraph();

    displayGraph();

    BFS(0);
    DFS(0);
}

// ============================================================
// PART 4: DIJKSTRA USING OWN BINARY MIN-HEAP
// ============================================================

struct HeapNode {
    int distance;
    int vertex;
};

class MinHeap {
private:
    HeapNode heap[200];
    int size;
    int operationCount;

    bool smaller(HeapNode a, HeapNode b) {
        if (a.distance != b.distance) {
            return a.distance < b.distance;
        }

        return a.vertex < b.vertex;
    }

    void swapNodes(int a, int b) {
        HeapNode temp = heap[a];
        heap[a] = heap[b];
        heap[b] = temp;
    }

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;

            if (smaller(heap[index], heap[parent])) {
                swapNodes(index, parent);
                index = parent;
            } else {
                break;
            }
        }
    }

    void heapifyDown(int index) {
        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int smallest = index;

            if (left < size &&
                smaller(heap[left], heap[smallest])) {
                smallest = left;
            }

            if (right < size &&
                smaller(heap[right], heap[smallest])) {
                smallest = right;
            }

            if (smallest != index) {
                swapNodes(index, smallest);
                index = smallest;
            } else {
                break;
            }
        }
    }

    void displayAfterOperation(string operation) {
        operationCount++;

        if (operationCount <= 5) {
            cout << "\nHeap Operation "
                 << operationCount << ": "
                 << operation << endl;

            cout << "Heap Array: ";

            for (int i = 0; i < size; i++) {
                cout << "(" << heap[i].vertex
                     << "," << heap[i].distance << ") ";
            }

            if (size == 0) cout << "EMPTY";

            cout << endl;
        }
    }

public:
    MinHeap() {
        size = 0;
        operationCount = 0;
    }

    bool isEmpty() {
        return size == 0;
    }

    void insert(int distance, int vertex) {
        if (size >= 200) return;

        heap[size].distance = distance;
        heap[size].vertex = vertex;

        heapifyUp(size);
        size++;

        displayAfterOperation("INSERT");
    }

    HeapNode extractMin() {
        HeapNode result = heap[0];

        heap[0] = heap[size - 1];
        size--;

        if (size > 0) {
            heapifyDown(0);
        }

        displayAfterOperation("EXTRACT MIN");

        return result;
    }
};

void dijkstra(int start, int destination) {
    cout << "\nDIJKSTRA SHORTEST PATH\n";

    const int INF = 1000000;

    int distance[V];
    int predecessor[V];

    for (int i = 0; i < V; i++) {
        distance[i] = INF;
        predecessor[i] = -1;
    }

    MinHeap minHeap;

    distance[start] = 0;
    minHeap.insert(0, start);

    while (!minHeap.isEmpty()) {
        HeapNode current = minHeap.extractMin();

        int u = current.vertex;
        int currentDistance = current.distance;

        // Ignore old entries using lazy insertion.
        if (currentDistance > distance[u]) {
            continue;
        }

        for (int v = 0; v < V; v++) {
            if (graph[u][v] > 0) {
                int newDistance =
                    distance[u] + graph[u][v];

                if (newDistance < distance[v]) {
                    distance[v] = newDistance;
                    predecessor[v] = u;

                    minHeap.insert(newDistance, v);
                }
            }
        }
    }

    cout << "\nSHORTEST DISTANCES FROM "
         << locations[start] << endl;

    for (int i = 0; i < V; i++) {
        cout << i << " - " << locations[i] << " : ";

        if (distance[i] == INF) {
            cout << "UNREACHABLE\n";
        } else {
            cout << distance[i] << " km\n";
        }
    }

    cout << "\nShortest path to destination:\n";

    if (distance[destination] == INF) {
        cout << "No path exists.\n";
        return;
    }

    int path[V];
    int pathSize = 0;
    int current = destination;

    while (current != -1 && pathSize < V) {
        path[pathSize++] = current;
        current = predecessor[current];
    }

    for (int i = pathSize - 1; i >= 0; i--) {
        cout << locations[path[i]];

        if (i > 0) {
            cout << " -> ";
        }
    }

    cout << "\nTotal shortest distance: "
         << distance[destination] << " km\n";
}

void runDijkstra() {
    cout << "\n========== PART 4: DIJKSTRA ==========\n";

    cout << "Starting vertex: 0\n";
    cout << "Destination vertex: 3\n";

    dijkstra(0, 3);
}

// ============================================================
// PART 5: TOPOLOGICAL SORTING AND CYCLE DETECTION
// ============================================================

const int COURSES = 6;

string courseNames[COURSES] = {
    "Programming Fundamentals",
    "Object Oriented Programming",
    "Data Structures",
    "Algorithms",
    "Database Systems",
    "Software Engineering"
};

int dependency[COURSES][COURSES] = {0};

void addDependency(int from, int to) {
    dependency[from][to] = 1;
}

bool topologicalSort() {
    int indegree[COURSES] = {0};

    for (int i = 0; i < COURSES; i++) {
        for (int j = 0; j < COURSES; j++) {
            if (dependency[i][j] == 1) {
                indegree[j]++;
            }
        }
    }

    int queue[COURSES];
    int front = 0;
    int rear = 0;

    for (int i = 0; i < COURSES; i++) {
        if (indegree[i] == 0) {
            queue[rear++] = i;
        }
    }

    int processed = 0;

    cout << "\nTopological Ordering:\n";

    while (front < rear) {
        int current = queue[front++];

        cout << courseNames[current] << endl;
        processed++;

        for (int i = 0; i < COURSES; i++) {
            if (dependency[current][i] == 1) {
                indegree[i]--;

                if (indegree[i] == 0) {
                    queue[rear++] = i;
                }
            }
        }
    }

    if (processed != COURSES) {
        cout << "CYCLE DETECTED! No valid topological ordering.\n";
        return false;
    }

    cout << "All " << COURSES
         << " courses processed successfully.\n";

    return true;
}

void runTopologicalSort() {
    cout << "\n========== PART 5: TOPOLOGICAL SORT ==========\n";

    // Six courses and at least six dependencies.
    addDependency(0, 1);
    addDependency(0, 2);
    addDependency(1, 2);
    addDependency(1, 4);
    addDependency(2, 3);
    addDependency(3, 5);
    addDependency(4, 5);

    cout << "\nInitial dependency graph:\n";

    for (int i = 0; i < COURSES; i++) {
        for (int j = 0; j < COURSES; j++) {
            if (dependency[i][j] == 1) {
                cout << courseNames[i] << " -> "
                     << courseNames[j] << endl;
            }
        }
    }

    cout << "\n--- TOPOLOGICAL SORT WITHOUT CYCLE ---\n";
    topologicalSort();

    cout << "\n--- ADDING REVERSE EDGE TO CREATE CYCLE ---\n";

    // Existing edge: Programming Fundamentals -> OOP
    // Reverse edge creates a cycle.
    addDependency(1, 0);

    cout << "Added reverse edge: "
         << courseNames[1] << " -> "
         << courseNames[0] << endl;

    cout << "\n--- CYCLE DETECTION ---\n";
    topologicalSort();
}

// ============================================================
// MAIN FUNCTION
// ============================================================

int main() {
    showBanner();

    cout << "\nPERSONALIZED PARAMETERS\n";
    cout << "RR = " << RR << endl;
    cout << "T = " << T << endl;
    cout << "U = " << U << endl;

    cout << "Hash table size = 11 + (70 mod 5) = "
         << TABLE_SIZE << endl;

    cout << "BST formula: (70 + 13 * i) mod 100\n";

    cout << "Graph start vertex = "
         << RR % 7 << endl;

    cout << "Graph destination vertex = "
         << (RR + 3) % 7 << endl;

    runHashing();

    runBST();

    runGraph();

 runDijkstra();

    runTopologicalSort();

    cout << "\n====================================================\n";
    cout << "             ASSIGNMENT 4 COMPLETED\n";
    cout << "====================================================\n";

    return 0;
}
