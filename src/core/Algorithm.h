#ifndef ALGORITHM_H
#define ALGORITHM_H

#include "Vector.h"

template <typename T>
void swapVal(T& a, T& b)
{
    T tmp = static_cast<T&&>(a);
    a = static_cast<T&&>(b);
    b = static_cast<T&&>(tmp);
}

// Hoare QuickSort voi pivot median-of-three va khu de quy duoi: O(N log N), stack O(log N)
template <typename T, typename Compare>
void quickSort(Vector<T>& arr, int low, int high, Compare nhoHon)
{
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (nhoHon(arr[mid], arr[low]))  swapVal(arr[low], arr[mid]);
        if (nhoHon(arr[high], arr[low])) swapVal(arr[low], arr[high]);
        if (nhoHon(arr[high], arr[mid])) swapVal(arr[mid], arr[high]);

        T pivot = arr[mid];
        int i = low - 1, j = high + 1;
        while (true) {
            do { i++; } while (nhoHon(arr[i], pivot));
            do { j--; } while (nhoHon(pivot, arr[j]));
            if (i >= j) break;
            swapVal(arr[i], arr[j]);
        }

        if (j - low < high - j) {
            quickSort(arr, low, j, nhoHon);
            low = j + 1;
        } else {
            quickSort(arr, j + 1, high, nhoHon);
            high = j;
        }
    }
}

template <typename T, typename Compare>
void quickSort(Vector<T>& arr, Compare nhoHon)
{
    if (arr.size() > 1) quickSort(arr, 0, arr.size() - 1, nhoHon);
}

template <typename T>
void quickSort(Vector<T>& arr)
{
    if (arr.size() > 1) {
        quickSort(arr, 0, arr.size() - 1, [](const T& a, const T& b) { return a < b; });
    }
}

// Binary Search tong quat tren doan [low, high]: cmp(item) tra ve <0 neu item < key, 0 neu bang, >0 neu lon hon
template <typename T, typename Compare3Way>
int binarySearch(const Vector<T>& arr, int low, int high, Compare3Way cmp)
{
    while (low <= high) {
        int mid = low + (high - low) / 2;
        int c = cmp(arr[mid]);
        if (c == 0) return mid;
        if (c < 0) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

template <typename T>
int binarySearch(const Vector<T>& arr, const T& target)
{
    return binarySearch(arr, 0, arr.size() - 1, [&](const T& item) {
        return (item == target) ? 0 : (item < target ? -1 : 1);
    });
}

#endif
