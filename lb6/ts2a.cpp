#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void countingSort(int arr[], int N, int exp) 
{
    int output[N];
    int count[10] = {0}; 

    // подсчёт кол-ва чисел разных разрядов
    for (int i = 0; i < N; i++) {
        count[(arr[i] / exp) % 10]++;
    }

    // кумулятивный подсчёт, нахождение границ зон разных разрядов
    for (int i = 1; i < 10; i++) {
        count[i] += count[i - 1];
    }

    // запись чисел в их зоны значений разрядов
    for (int i = N - 1; i >= 0; i--) {
        output[--count[(arr[i] / exp) % 10]] = arr[i];
    }

    // перепись изначального массива
    for (int i = 0; i < N; i++) {
        arr[i] = output[i];
    }
}


void radixSort(int arr[], int N) 
{
    int maxVal = *max_element(arr, arr + N);

    for (int exp = 1; maxVal / exp > 0; exp *= 10) {
        countingSort(arr, N, exp);
    }
}

void printArray(int arr[], int N) {
    for (int i = 0; i < N; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

void printArrayPreview(int arr[], int N) {
    cout << "First 10 elements: ";
    for (int i = 0; i < min(10, N); i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
    
    if (N > 10) {
        cout << "Last 10 elements: ";
        for (int i = max(10, N - 10); i < N; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
}

int main() {
    // Test with a small array first
    int smallArr[] = {170, 45, 75, 90, 2, 802, 24, 66};
    int N = sizeof(smallArr) / sizeof(smallArr[0]);

    cout << "Original small array: ";
    printArray(smallArr, N);
    
    radixSort(smallArr, N);
    
    cout << "Sorted small array: ";
    printArray(smallArr, N);
    cout << endl;
    
    // Test with larger array
    int arr[10000];
    N = sizeof(arr) / sizeof(arr[0]);
    // Generate random numbers
    srand(time(0));
    for (int i = 0; i < 10000; i++) {
        arr[i] = rand() % 100000;  // Random numbers 0-99,999
    }
    
    cout << "Original large array:" << endl;
    printArrayPreview(arr, N);
    
    radixSort(arr, N);
    
    cout << "\nSorted large array:" << endl;
    printArrayPreview(arr, N);
    
    // Verify it's sorted
    bool isSorted = true;
    for (int i = 1; i < N; i++) {
        if (arr[i] < arr[i-1]) {
            isSorted = false;
            break;
        }
    }
    
    cout << "\nArray is " << (isSorted ? "correctly sorted!" : "NOT sorted!") << endl;
    
    return 0;
}