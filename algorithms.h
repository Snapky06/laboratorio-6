#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <vector>
#include <algorithm>

class Algorithms
{
public:
    Algorithms();
    void InsertionSort(std::vector<int> &arr);
    std::vector<int> MergeSort(std::vector<int> arr);

private:
    std::vector<int> Merge(std::vector<int> left, std::vector<int> right);
};

#endif // ALGORITHMS_H
