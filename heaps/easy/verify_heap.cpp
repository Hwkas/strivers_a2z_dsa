#include <iostream>

bool isMinHeap(std::vector<int> &arr)
{
    for (int i = arr.size() - 1; i > 0; i--)
    {
        int parent = (i - 1) / 2;

        if (arr[parent] > arr[i])
            return false;
    }

    return true;
}

bool isMaxHeap(std::vector<int> &arr)
{
    for (int i = arr.size() - 1; i > 0; i--)
    {
        int parent = (i - 1) / 2;

        if (arr[parent] < arr[i])
            return false;
    }

    return true;
}

int main()
{
    std::vector<int> arr = {1, 3, 5, 4, 6, 13, 10, 9, 8, 15, 17};

    std::cout << "Is Min Heap: " << isMinHeap(arr) << std::endl;
    std::cout << "Is Max Heap: " << isMaxHeap(arr) << std::endl;

    return 0;
}
