#include <iostream>
#include <omp.h> // OpenMP library for parallel programming
using namespace std;

void merge(int arr[], int l, int m, int r) {
    int i = l, j = m + 1, k = 0; // i for left subarray, j for right subarray, k for temp array
    int temp[r - l + 1]; // Temporary array to store merged elements

    while (i <= m && j <= r) { // Compare elements from both subarrays
        if (arr[i] < arr[j]) temp[k++] = arr[i++]; // Copy smaller element from left subarray
        else temp[k++] = arr[j++]; // Copy smaller element from right subarray
    }

    while (i <= m) temp[k++] = arr[i++]; // Copy remaining elements from left subarray
    while (j <= r) temp[k++] = arr[j++]; // Copy remaining elements from right subarray

    for (int i = l; i <= r; i++) // Copy merged elements back to original array
        arr[i] = temp[i - l];
}

void parallelMergeSort(int arr[], int l, int r) {
    if (l < r) { // Continue dividing until subarray size becomes 1
        int m = (l + r) / 2; // Find middle index

        #pragma omp parallel sections // Execute sections in parallel
        {
            #pragma omp section // First thread handles left half
            parallelMergeSort(arr, l, m);

            #pragma omp section // Second thread handles right half
            parallelMergeSort(arr, m + 1, r);
        }

        merge(arr, l, m, r); // Merge sorted halves
    }
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    int arr[n];
    cout << "Enter elements:\n";
    for (int i = 0; i < n; i++) cin >> arr[i];

    double start = omp_get_wtime(); // Record starting execution time

    parallelMergeSort(arr, 0, n - 1); // Call parallel merge sort

    double end = omp_get_wtime(); // Record ending execution time

    cout << "Sorted array: ";
    for (int i = 0; i < n; i++) cout << arr[i] << " ";

    cout << "\nExecution Time: " << (end - start) << " seconds\n"; // Display total execution time

    return 0;
}
