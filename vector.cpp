#include <iostream>
#include <omp.h> // OpenMP library for parallel programming
using namespace std;

int main() {
    int n;

    cout << "Enter size of vectors: ";
    cin >> n;

    int A[n], B[n], C[n]; // A and B are input vectors, C stores result

    cout << "Enter elements of vector A:\n";
    for (int i = 0; i < n; i++) cin >> A[i];

    cout << "Enter elements of vector B:\n";
    for (int i = 0; i < n; i++) cin >> B[i];

    double start = omp_get_wtime(); // Record starting execution time

    // Parallel vector addition using multiple threads
    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        C[i] = A[i] + B[i]; // Add corresponding elements of vectors
    }

    double end = omp_get_wtime(); // Record ending execution time

    cout << "Result vector:\n";
    for (int i = 0; i < n; i++) cout << C[i] << " ";

    cout << "\nExecution Time: " << (end - start) << " seconds\n"; // Display total execution time

    return 0;
}
