#include <iostream>

void deleteRootMaxHeap(std::vector<int> &max_heap)
{
    if (max_heap.empty())
        return;

    max_heap[0] = max_heap.back();
    max_heap.pop_back();

    std::size_t n = max_heap.size();
    std::size_t parent = 0;

    while (true)
    {
        std::size_t left = 2 * parent + 1;
        std::size_t right = left + 1;
        std::size_t largest = parent;

        if (left < n && max_heap[left] > max_heap[largest])
            largest = left;
        if (right < n && max_heap[right] > max_heap[largest])
            largest = right;

        if (largest == parent)
            break;

        std::swap(max_heap[parent], max_heap[largest]);
        parent = largest;
    }
}

void deleteRootMinHeap(std::vector<int> &min_heap)
{
    if (min_heap.empty())
        return;

    min_heap[0] = min_heap.back();
    min_heap.pop_back();

    std::size_t n = min_heap.size();
    std::size_t parent = 0;

    while (true)
    {
        std::size_t left = 2 * parent + 1;
        std::size_t right = left + 1;
        std::size_t smallest = parent;

        if (left < n && min_heap[left] < min_heap[smallest])
            smallest = left;
        if (right < n && min_heap[right] < min_heap[smallest])
            smallest = right;

        if (smallest == parent)
            break;

        std::swap(min_heap[parent], min_heap[smallest]);
        parent = smallest;
    }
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
    std::vector<int> max_heap = {17, 15, 10, 8, 13, 3, 6, 1, 5, 4, 9};
    std::vector<int> min_heap = {1, 3, 5, 4, 6, 13, 10, 9, 8, 15, 17};

    deleteRootMaxHeap(max_heap);
    print(max_heap);

    deleteRootMinHeap(min_heap);
    print(min_heap);

    return 0;
}