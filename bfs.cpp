#include <iostream> // For input and output operations
#include <queue> // For using queue data structure in BFS
#include <omp.h> // OpenMP library for parallel programming

using namespace std; // To avoid writing std:: repeatedly

class Node { // Class to represent a node of binary tree
public:
    int data; // Stores value of node
    Node *left, *right; // Pointers to left and right child
};

Node* insert(Node* root, int data) { // Function to insert node into binary tree

    if (!root) { // If tree is empty, create root node
        root = new Node(); // Dynamically create new node
        root->data = data; // Assign data to node
        root->left = root->right = NULL; // Initialize children as NULL
        return root; // Return root node
    }

    queue<Node*> q; // Queue used for level order insertion

    q.push(root); // Push root into queue

    while (!q.empty()) { // Continue until queue becomes empty

        Node* temp = q.front(); // Get front node from queue

        q.pop(); // Remove front node from queue

        if (!temp->left) { // If left child does not exist

            temp->left = new Node(); // Create new left child

            temp->left->data = data; // Assign data

            temp->left->left = temp->left->right = NULL; // Initialize children as NULL

            return root; // Return updated root
        }

        else { // If left child exists
            q.push(temp->left); // Push left child into queue
        }

        if (!temp->right) { // If right child does not exist

            temp->right = new Node(); // Create new right child

            temp->right->data = data; // Assign data

            temp->right->left = temp->right->right = NULL; // Initialize children as NULL

            return root; // Return updated root
        }

        else { // If right child exists
            q.push(temp->right); // Push right child into queue
        }
    }

    return root; // Return root
}

void parallelBFS(Node* root) { // Function for Parallel BFS Traversal

    queue<Node*> q; // Queue for BFS traversal

    q.push(root); // Push root node into queue

    while (!q.empty()) { // Continue until queue becomes empty

        int size = q.size(); // Store number of nodes present at current level

        #pragma omp parallel for // Parallelize loop using OpenMP
        for (int i = 0; i < size; i++) {

            Node* curr; // Pointer for current node

            #pragma omp critical // Only one thread can execute this block at a time
            {
                curr = q.front(); // Get front node from queue

                q.pop(); // Remove node from queue

                cout << curr->data << " "; // Print current node data
            }

            #pragma omp critical // Critical section for safe queue insertion
            {
                if (curr->left) // If left child exists
                    q.push(curr->left); // Push into queue

                if (curr->right) // If right child exists
                    q.push(curr->right); // Push into queue
            }
        }
    }
}

int main() { // Main function

    Node* root = NULL; // Root pointer initialized as NULL

    int data; // Variable to store node data

    char ch; // Variable to ask user whether to continue insertion

    do { // Loop executes at least once

        cout << "Enter data: "; // Ask user for node value

        cin >> data; // Take input

        root = insert(root, data); // Insert node into tree

        cout << "Add more? (y/n): "; // Ask whether user wants to continue

        cin >> ch; // Take choice input

    } while (ch == 'y' || ch == 'Y'); // Continue if y or Y entered

    cout << "BFS Traversal: "; // Print traversal heading

    parallelBFS(root); // Call parallel BFS function

    return 0; // Return 0 indicates successful execution
}
