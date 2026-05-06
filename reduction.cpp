#include <iostream>
#include <omp.h> // OpenMP library for parallel programming
using namespace std;

//Reduction : It allows you to combine values from different threads into a single result without the overhead of manual synchronization or mutexes.
int main() {
    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    int arr[n];
    cout << "Enter elements:\n";
    for (int i = 0; i < n; i++) cin >> arr[i];

    int sum = 0;
    int min_val = arr[0]; // Initialize minimum with first element
    int max_val = arr[0]; // Initialize maximum with first element

    double start = omp_get_wtime(); // Record starting execution time

    // Parallel reduction for sum calculation
    #pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }

    // Parallel reduction for minimum element
    #pragma omp parallel for reduction(min:min_val)
    for (int i = 0; i < n; i++) {
        if (arr[i] < min_val)
            min_val = arr[i];
    }

    // Parallel reduction for maximum element
    #pragma omp parallel for reduction(max:max_val)
    for (int i = 0; i < n; i++) {
        if (arr[i] > max_val)
            max_val = arr[i];
    }

    double end = omp_get_wtime(); // Record ending execution time

    double avg = (double)sum / n; // Calculate average

    cout << "Sum: " << sum << endl;
    cout << "Minimum: " << min_val << endl;
    cout << "Maximum: " << max_val << endl;
    cout << "Average: " << avg << endl;

    cout << "Execution Time: " << (end - start) << " seconds\n"; // Display total execution time

    return 0;
}
