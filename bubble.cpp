#include <iostream>
#include <omp.h> // OpenMP library for parallel execution
using namespace std;

void parallelBubbleSort(int arr[], int n) {
    for (int i = 0; i < n; i++) {

        // Even phase: compares (0,1), (2,3), (4,5) simultaneously
        #pragma omp parallel for
        for (int j = 0; j < n - 1; j += 2) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]); // Swap adjacent elements if out of order
            }
        }

        // Odd phase: compares (1,2), (3,4), (5,6) simultaneously
        #pragma omp parallel for
        for (int j = 1; j < n - 1; j += 2) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]); // Swap adjacent elements if out of order
            }
        }
    }
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    int arr[n];
    cout << "Enter elements:\n";
    for (int i = 0; i < n; i++) cin >> arr[i];

    double start = omp_get_wtime(); // Records starting execution time

    parallelBubbleSort(arr, n); // Call parallel bubble sort

    double end = omp_get_wtime(); // Records ending execution time

    cout << "Sorted array: ";
    for (int i = 0; i < n; i++) cout << arr[i] << " ";

    cout << "\nExecution Time: " << (end - start) << " seconds\n"; // Calculate total execution time

    return 0;
}
