#include <iostream>
#include <omp.h>
#include <random>
using namespace std;

int partition(int arr[], int low, int high) {
    int pivot = arr[high]; 
    int i = low;      

    for (int j = low; j <= high - 1; j++) 
    {        
        if (arr[j] <= pivot) {
            swap(arr[i], arr[j]);
            i++; 
        }
    }
    swap(arr[i], arr[high]);
    return i;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        #pragma omp task shared(arr)
        {
            quickSort(arr, low, pi - 1);
        }
        
        #pragma omp task shared(arr)
        {
            quickSort(arr, pi + 1, high);
        }
        
        #pragma omp taskwait
    }
}

void parallelQuickSort(int arr[], int low, int high) {
    #pragma omp parallel
    {
        #pragma omp single
        {
            quickSort(arr, low, high);
        }
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << "\n\n";
}

int main() {
    const int N = 1000000;
    int arr[N];
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dis(1, 100000);
    for (int i = 0; i < N; i++) {
        arr[i] = dis(gen);
    }

    cout << "Original array: " << endl;
    printArray(arr, 100);

    parallelQuickSort(arr, 0, N - 1);

    cout << "Sorted array: " << endl;
    printArray(arr, 100);

    return 0;
}