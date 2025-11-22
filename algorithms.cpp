#include "algorithms.h"

Algorithms::Algorithms() {}

void Algorithms::InsertionSort(std::vector<int> &arr){
    int n = arr.size();
    for(int i = 0; i < n ; i++){
        int tmp = i;
        while(tmp > 0 && arr[tmp-1] > arr[tmp]){
            std::swap(arr[tmp], arr[tmp-1]);
            tmp--;
        }
    }
}

std::vector<int> Algorithms::Merge(std::vector<int> left, std::vector<int> right){
    std::vector<int> result;

    while(!left.empty() && !right.empty()){
        if(left.front() <= right.front()){
            result.push_back(left.front());
            left.erase(left.begin());
        } else {
            result.push_back(right.front());
            right.erase(right.begin());
        }
    }

    if(!left.empty()){
        result.insert(result.end(), left.begin(), left.end());
    }

    if(!right.empty()){
        result.insert(result.end(), right.begin(), right.end());
    }

    return result;
}

std::vector<int> Algorithms::MergeSort(std::vector<int> arr){
    if(arr.size() <= 1){
        return arr;
    }

    int mid = arr.size() / 2;

    std::vector<int> left(arr.begin(), arr.begin() + mid);
    std::vector<int> right(arr.begin() + mid, arr.end());

    left = MergeSort(left);
    right = MergeSort(right);

    return Merge(left, right);
}
