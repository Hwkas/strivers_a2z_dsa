#include <iostream>

// Max Heap
// https://www.naukri.com/code360/problems/build-heap_975375?leftPanelTabValue=PROBLEM
std::vector<int> buildHeap(std::vector<int> arr, int n)
{
    std::vector<int> max_heap(n);

    for (int i = 0; i < n; i++)
    {
        max_heap[i] = arr[i];

        int child_idx = i;

        while (child_idx > 0)
        {
            int parent_idx = (child_idx - 1) / 2;

            if (max_heap[parent_idx] >= max_heap[child_idx])
            {
                break;
            }

            std::swap(max_heap[parent_idx], max_heap[child_idx]);
            child_idx = parent_idx;
        }
    }

    return max_heap;
}

// Min Heap
// https://www.naukri.com/code360/problems/build-min-heap_1171167
std::vector<int> buildMinHeap(std::vector<int> arr)
{
    int n = arr.size();

    std::vector<int> min_heap(n);

    for (int i = 0; i < n; i++)
    {
        min_heap[i] = arr[i];

        int child_idx = i;

        while (child_idx > 0)
        {
            int parent_idx = (child_idx - 1) / 2;

            if (min_heap[parent_idx] <= min_heap[child_idx])
            {
                break;
            }

            std::swap(min_heap[parent_idx], min_heap[child_idx]);
            child_idx = parent_idx;
        }
    }

    return min_heap;
}

void print(std::vector<int> &arr)
{
    int size = arr.size();

    std::cout << "[";
    for (int i = 0; i < size; i++)
    {
        std::cout << arr[i] << ((i == (size - 1)) ? "" : ", ");
    }
    std::cout << "] " << std::endl;
}

int main()
{
    std::vector<int> arr = {1, 3, 5, 4, 6, 13, 10, 9, 8, 15, 17};

    std::vector<int> max_heap = buildHeap(arr, 11);

    print(max_heap);

    std::vector<int> min_heap = buildMinHeap(arr);

    print(min_heap);

    return 0;
}