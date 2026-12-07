#include <iostream>

// Max Heap
void siftDown(std::vector<int> &arr, std::size_t n, std::size_t i)
{
    std::size_t left = 2 * i + 1;
    std::size_t right = left + 1;
    std::size_t largest = i;

    if (left < n && arr[left] > arr[largest])
        largest = left;
    if (right < n && arr[right] > arr[largest])
        largest = right;
    if (largest == i)
        return;

    std::swap(arr[i], arr[largest]);
    siftDown(arr, n, largest);
}

void heapify(std::vector<int> &arr)
{
    std::size_t n = arr.size();
    for (std::size_t i = n / 2; i-- > 0;)
        siftDown(arr, n, i);
}

void print(const std::vector<int> &arr)
{
    std::cout << '[';
    for (std::size_t i = 0; i < arr.size(); i++)
    {
        if (i != 0)
            std::cout << ", ";
        std::cout << arr[i];
    }
    std::cout << "]\n";
}

int main()
{
    std::vector<int> arr = {1, 3, 5, 4, 6, 13, 10, 9, 8, 15, 17};

    heapify(arr);

    print(arr);

    return 0;
}

// https://www.naukri.com/code360/problems/build-heap_975375?leftPanelTabValue=PROBLEM