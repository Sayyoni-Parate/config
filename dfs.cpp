#include <iostream> // For input and output
#include <vector> // For using vector container
#include <stack> // For using stack in DFS
#include <omp.h> // OpenMP library for parallel programming
using namespace std; // Avoid using std:: repeatedly

const int MAX = 100; // Maximum number of nodes
vector<int> graph[MAX]; // Adjacency list representation of graph
bool visited[MAX]; // Array to track visited nodes

// Parallel DFS
void dfs(int start) {
    stack<int> s; // Stack used for DFS traversal
    s.push(start); // Push starting node into stack

    while (!s.empty()) { // Continue until stack becomes empty
        int node = s.top(); // Get top element from stack
        s.pop(); // Remove top element from stack

        if (!visited[node]) { // Check if node is not visited
            visited[node] = true; // Mark node as visited
            cout << node << " "; // Print current node

            #pragma omp parallel for // Parallelize neighbor traversal
            for (int i = 0; i < graph[node].size(); i++) { // Traverse all adjacent nodes
                int adj = graph[node][i]; // Get adjacent node
                if (!visited[adj]) { // Check if adjacent node is unvisited
                    #pragma omp critical // Allow only one thread at a time
                    s.push(adj); // Push adjacent node into stack
                }
            }
        }
    }
}

int main() {
    int n, m, start; // n = nodes, m = edges, start = starting node
    cout << "Enter nodes, edges, start node: "; // Prompt user
    cin >> n >> m >> start; // Take graph details input

    cout << "Enter edges (u v):\n"; // Prompt for edges
    for (int i = 0; i < m; i++) { // Loop for all edges
        int u, v; // Variables for edge vertices
        cin >> u >> v; // Input edge
        graph[u].push_back(v); // Add edge u -> v
        graph[v].push_back(u); // Add edge v -> u (undirected graph)
    }

    #pragma omp parallel for // Parallel initialization of visited array
    for (int i = 0; i < n; i++) { // Traverse all nodes
        visited[i] = false; // Mark all nodes initially unvisited
    }

    cout << "DFS Traversal: "; // Print heading
    dfs(start); // Call DFS function

    return 0; // Successful execution
}
