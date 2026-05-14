#include <iostream>
using namespace std;

int findMaxIndex(int arr[], int size, int index, int maxIndex)
{
    if (index == size)
        return maxIndex;

    if (arr[index] > arr[maxIndex])
        maxIndex = index;

    return findMaxIndex(arr, size, index + 1, maxIndex);
}

bool subsetSum(int arr[], int size, int target, int index)
{
    if (target == 0)
        return true;

    if (index == size || target < 0)
        return false;

    bool include =
        subsetSum(arr, size, target - arr[index], index + 1);

    bool exclude =
        subsetSum(arr, size, target, index + 1);

    return include || exclude;
}

void copyArray(int oldArr[], int newArr[], int size, int skip, int index, int j)
{
    if (index == size)
        return;

    if (index != skip)
    {
        newArr[j] = oldArr[index];
        copyArray(oldArr, newArr, size, skip, index + 1, j + 1);
    }
    else
    {
        copyArray(oldArr, newArr, size, skip, index + 1, j);
    }
}

int magicNumber(int arr[], int size)
{
    if (size == 0)
        return -1;

    int maxIndex = findMaxIndex(arr, size, 0, 0);

    int largest = arr[maxIndex];

    int* newArr = new int[size - 1];

    copyArray(arr, newArr, size, maxIndex, 0, 0);

    if (subsetSum(newArr, size - 1, largest, 0))
    {
        delete[] newArr;
        return largest;
    }

    int result = magicNumber(newArr, size - 1);

    delete[] newArr;

    return result;
}

int main()
{
    int arr[] = { 2, 3, 5, 8, 13 };

    cout << magicNumber(arr, 5);

    return 0;
}