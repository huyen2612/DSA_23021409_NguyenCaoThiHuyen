#include <iostream>
using namespace std;

void swap(int &x, int &y)
{
    int temp = x;
    x = y;
    y = temp;
}

void printArray(int arr[], int size)
{
    for (int i=0; i < size; i++)
        cout<<arr[i]<<" ";
}

void selectionSort(int arr[], int n)
{
    int i, j, min_idx;
    for (i = 0; i < n-1; i++)
    {
        min_idx = i;
        for (j = i+1; j < n; j++)
            if (arr[j] < arr[min_idx])
                min_idx = j;
        swap(arr[min_idx], arr[i]);
    }
}

void bubbleSort(int arr[], int n)
{
    int i, j;
    bool haveSwap = false;
    for (i = 0; i < n-1; i++){
        haveSwap = false;
        for (j = 0; j < n-i-1; j++){
            if (arr[j] > arr[j+1]){
                swap(arr[j], arr[j+1]);
                haveSwap = true;
            }
        }
        if(haveSwap == false){
            break;
        }
    }
}

void insertionSort(int arr[], int n)
{
    int i, key, j;
    for (i = 1; i < n; i++)
    {
        key = arr[i];
        j = i-1;
        while (j >= 0 && arr[j] > key)
        {
            arr[j+1] = arr[j];
            j = j-1;
        }
        arr[j+1] = key;
    }
}

int binarySearch(int arr[], int l, int r, int x) {
  if (r >= l) {
    int mid = l + (r - l) / 2;

    if (arr[mid] == x)
      return mid;

    if (arr[mid] > x)
      return binarySearch(arr, l, mid - 1, x);

    return binarySearch(arr, mid + 1, r, x);
  }

  return -1;
}

struct Item {
    int key;
};
void printItem(Item A[], int n) {
    for (int i = 0; i < n; i++)
        cout << A[i].key << " ";
    cout << endl;
}

void swapItem(Item &x, Item &y)
{
    Item temp = x;
    x = y;
    y = temp;
}

void Merge(Item A[], int a, int c, int b) {
    int i = a;
    int j = c + 1;
    int k = 0;
    int n = b - a + 1;

    Item* B = new Item[n];

    while (i < c + 1 && j < b + 1) {
        if (A[i].key < A[j].key)
            B[k++] = A[i++];
        else
            B[k++] = A[j++];
    }

    while (i < c + 1)
        B[k++] = A[i++];

    while (j < b + 1)
        B[k++] = A[j++];

    i = a;
    for (k = 0; k < n; k++)
        A[i++] = B[k];

    delete[] B;
}

void MergeSort(Item A[], int a, int b)
{
    if (a<b){
        int c = (a+b)/2;
        MergeSort(A, a, c);
        MergeSort(A, c+1, b);
        Merge(A, a, c, b);
    }
}

// O[nlogn]
void Partition(Item A[], int a, int b, int &k) {
    int pivot = A[a].key;
    int left = a + 1;
    int right = b;

    do {
        while ((left <= right) && (A[left].key <= pivot))
            left++;
        while ((left <= right) && (A[right].key > pivot))
            right--;
        if (left < right) {
            swapItem(A[left], A[right]);
            left++;
            right--;
        }
    } while (left <= right);

    swapItem(A[a], A[right]);
    k = right;
}

void QuickSort(Item A[], int a, int b) {
    if (a < b) {
        int k;
        Partition(A, a, b, k);
        if (a <= k - 1)
            QuickSort(A, a, k - 1);
        if (k + 1 <= b)
            QuickSort(A, k + 1, b);
    }
}


// O[nlogn]
void ShiftDown(Item A[], int a, int b)
{
    int i = a;
    int j = 2 * i + 1;
    while (j <= b)
    {
        int k = j + 1;
        if (k <= b && A[k].key < A[j].key)
            j = k;
        if (A[i].key > A[j].key)
        {
            swapItem(A[i], A[j]);
            i = j;
            j = 2 * i + 1;
        }
        else break;
    }
}

void HeapSort(Item A[], int n)
{
    for (int i = n / 2 - 1; i >= 0; i--)
        ShiftDown(A, i, n - 1);
    for (int i = n - 1; i >= 1; i--)
    {
        swapItem(A[0], A[i]);
        ShiftDown(A, 0, i - 1);
    }
}


int main() {
    int arr[] = {64, 25, 12, 22, 11};
    int n = sizeof(arr)/sizeof(arr[0]);

    cout << "Mang ban dau: ";
    printArray(arr, n); cout<<endl;
    int arr1[5] = {64, 25, 12, 22, 11};
    selectionSort(arr1, n);
    cout << "Sau Selection Sort: ";
    printArray(arr1, n); cout<<endl;
    int arr2[5] = {64, 25, 12, 22, 11};
    bubbleSort(arr2, n);
    cout << "Sau Bubble Sort: ";
    printArray(arr2, n); cout<<endl;
    int arr3[5] = {64, 25, 12, 22, 11};
    insertionSort(arr3, n);
    cout << "Sau Insertion Sort: ";
    printArray(arr3, n); cout<<endl;
    int x = 22;
    int result = binarySearch(arr3, 0, n - 1, x);
    cout << "Ket qua Binary Search (" << x << "): ";
    if (result != -1)
        cout << "Tim thay tai chi so " << result << endl;
    else
        cout << "Khong tim thay" << endl;

    int arr_big_keys[] = {45, 12, 7, 23, 89, 34, 2, 17};
    int n_big = sizeof(arr_big_keys) / sizeof(arr_big_keys[0]);

    Item A1[100], A2[100], A3[100];
    for (int i = 0; i < n_big; i++) {
        A1[i].key = arr_big_keys[i];
        A2[i].key = arr_big_keys[i];
        A3[i].key = arr_big_keys[i];
    }

    cout << "\n----------------------------------------" << endl;
    cout << "Mang ban dau (Test Item): ";
    printItem(A1, n_big);

    // Merge Sort
    MergeSort(A1, 0, n_big - 1);
    cout << "Sau Merge Sort: ";
    printItem(A1, n_big);

    // Quick Sort
    QuickSort(A2, 0, n_big - 1);
    cout << "Sau Quick Sort: ";
    printItem(A2, n_big);

    // Heap Sort
    HeapSort(A3, n_big);
    cout << "Sau Heap Sort: ";
    printItem(A3, n_big);

    return 0;
}
