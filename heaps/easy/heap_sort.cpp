#include <iostream>

void heapify(std::vector<int> &arr, int heapSize, int root)
{
    while (true)
    {
        int largest = root;
        int left = 2 * root + 1;
        int right = 2 * root + 2;

        if (left < heapSize && arr[left] > arr[largest])
            largest = left;

        if (right < heapSize && arr[right] > arr[largest])
            largest = right;

        if (largest == root)
            break;

        std::swap(arr[root], arr[largest]);
        root = largest;
    }
}

std::vector<int> heapSort(std::vector<int> &arr)
{
    int n = arr.size();

    // Build the max heap from the lowest parent upward.
    for (int root = n / 2 - 1; root >= 0; root--)
        heapify(arr, n, root);

    for (int end = n - 1; end > 0; end--)
    {
        std::swap(arr[0], arr[end]);
        heapify(arr, end, 0);
    }

    return arr;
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
    std::vector<int> arr = {4, 10, 3, 5, 1};

    std::vector<int> sorted_arr = heapSort(arr);

    print(sorted_arr);

    return 0;
}