// **************************************************************************
//  File       [sort_tool.cpp]
//  Author     [Yu-Hao Ho]
//  Synopsis   [The implementation of the SortTool Class]
//  Modify     [2020/9/15 Mu-Ting Wu]
//  Modify     [2023/9/12 Ming-Bang Fan]
//  Modify     [2024/9/2 Meng-Chen Wu]
// **************************************************************************

#include "sort_tool.h"
#include <iostream>
#include <random>
#include <cstdint>

// Constructor
SortTool::SortTool() {}

// Insertsion sort method
void SortTool::InsertionSort(vector<int>& data) {
    // Function : Insertion sort
    // TODO : Please complete insertion sort code here
    for (int i = 1; i < data.size(); i++) {
        int key = data[i]; // element to be compared, store it temporarily
        int j = i - 1;     // index of the last element in the sorted subarray

        // If the left element is larger than the current element,
        // shift the left element to the right
        while (j >= 0 && data[j] > key) {
            data[j + 1] = data[j];
            j = j - 1;
        }
        // Place key back in its correct position
        data[j + 1] = key;
    }
}

// Quick sort method
void SortTool::QuickSort(vector<int>& data,int f){
    QuickSortSubVector(data, 0, data.size() - 1, f);
}

// Sort subvector (Quick sort)
void SortTool::QuickSortSubVector(vector<int>& data, int low, int high, const int flag) {
    // Function : Quick sort subvector
    // TODO : Please complete QuickSortSubVector code here
    // Hint : recursively call itself
    //        Partition function is needed
    int pivot;
    if( low < high ){ // means we still can partition the vector
        if( flag == 1 ) // randomized QS
            pivot = RandomizedPartition(data, low, high);
        else // normal QS flag == 0
            pivot = Partition(data, low, high);

        QuickSortSubVector(data, low, pivot - 1, flag);
        QuickSortSubVector(data, pivot + 1, high, flag);
    }
    // flag == 0 -> normal QS
    // flag == 1 -> randomized QS
}


int SortTool::RandomizedPartition(vector<int>& data, int low, int high){
    // Function : RQS's Partition the vector 
    // TODO : Please complete the function
    // The following code for "random generation" is just modified from a GPT reference
    // He also told me that making it static can avoid reseeding every time
    static std::mt19937 gen(std::random_device{}());  
    std::uniform_int_distribution<> dist(low, high);  

    int i = dist(gen);
    //Now exchange it to the last (high place)
    swap(data[i], data[high]);
    return Partition(data, low, high);
}


int SortTool::Partition(vector<int>& data, int low, int high) {
    // Function : Partition the vector 
    // TODO : Please complete the function
    // 其實蠻好奇大家都看課本的code，相似度不是會爆表嗎

    // seems that I should not use the middle as pivot in this hw
    // int middle = (low + high) / 2;
    // swap(data[middle], data[high]); // use the middle element as pivot

    // After this line, the pivot is at data[high]
    int x = data[high]; // x works as pivot
    int i = low - 1;    
    // indicates the highest index of the smaller element than pivot, will work as the boundary
    
    for (int j = low; j <= high - 1; j++) { // walk through all elements except pivot
        // If current element is smaller than or equal to pivot
        if (data[j] <= x) {
            i++; // moving the boundary, then swap
            swap(data[i], data[j]);
        }
    }
    // Till here, all elements smaller than or equal to pivot are on the left side of boundary
    // Now place the pivot after the last smaller element
    swap(data[i + 1], data[high]);
    return i + 1; // to indicate the index of pivot
}

// Merge sort method
void SortTool::MergeSort(vector<int>& data){
    MergeSortSubVector(data, 0, data.size() - 1);
}

// Sort subvector (Merge sort)
void SortTool::MergeSortSubVector(vector<int>& data, int low, int high) {
    // Function : Merge sort subvector
    // TODO : Please complete MergeSortSubVector code here
    // Hint : recursively call itself
    //        Merge function is needed
    if (low < high) {                // means we can still divide the vector
        // decide the left and right subvector
        int middle1 = (low + high) / 2;         
        int middle2 = middle1 + 1;              
        // Divide and conquer
        MergeSortSubVector(data, low, middle1);    
        MergeSortSubVector(data, middle2, high);   
        Merge(data, low, middle1, middle2, high);  
    }
    
}

// Merge
void SortTool::Merge(vector<int>& data, int low, int middle1, int middle2, int high) {
    // Function : Merge two sorted subvector
    // TODO : Please complete the function
    int n_1 = middle1 - low + 1;  // length of left subvector
    int n_2 = high - middle2 + 1; // length of right subvector
    // Using vector instead of array to avoid memory leak (or new/delete)
    vector<int> Left(n_1);    // create left subvector 
    vector<int> Right(n_2);   // create right subvector 

    // Copy data to temporary subvectors Left[] and Right[]
    for (int i = 0; i < n_1; i++)
        Left[i] = data[low + i];
    for (int j = 0; j < n_2; j++)
        Right[j] = data[middle2 + j];
    
    int i = 0; // Initial index of Left subvector
    int j = 0; // Initial index of Right subvector

    // Merge the temp arrays back into data[low..high]
    // Be sure to check if any element is left in Left or Right gruop
    // afraid of super large data input, so I avoid using infinity as sentinel
    for (int k = low; k <= high; k++) {
        if (i < n_1 && (j >= n_2 || Left[i] <= Right[j])) {  
            data[k] = Left[i];
            i++;
        } else {
            data[k] = Right[j];
            j++;
        }
    }
}

// bottom-up style implementation of merge sort
void SortTool::BottomUpMergeSort(vector<int>& data) {
    //喔幹，原來作業檔案有介紹，害我搞半天原來有假扣可照抄 :(

    int n = data.size();
    // Allow merging as long as the current size is not over n - 1, 
    // After all, if current_size >= n, we are merging the whole array, which means we hve done the job.
    for (int current_size = 1; current_size <= n - 1; current_size *= 2) {
        // current_size indicates the size of each group, doulbe in each iteration
        // Now we have to derive the (p, q, q+1, r) as in the textbook to apply the Merge function.
        for (int low = 0; low < n - 1; low += 2 * current_size) {
            // Note that the index cannot exceed n - 1, otherwise it is out of range
            int mid = min(low + current_size - 1, n - 1);      // indicate q
            int high = min(low + 2 * current_size - 1, n - 1); // indicate r
            if (mid < high)                                    // to make sure there are at least two things to merge
                Merge(data, low, mid, mid + 1, high);
        }
    }

}
// ends











// Heap sort method, be aware that you are NOT required to implement heap sort in PA1
void SortTool::HeapSort(vector<int>& data) {
    // Build Max-Heap
    BuildMaxHeap(data);
    // 1. Swap data[0] which is max value and data[i] so that the max value will be in correct location
    // 2. Do max-heapify for data[0]
    for (int i = data.size() - 1; i >= 1; i--) {
        swap(data[0],data[i]);
        heapSize--;
        MaxHeapify(data,0);
    }
}

//Max heapify
void SortTool::MaxHeapify(vector<int>& data, int root) {
    // Function : Make tree with given root be a max-heap if both right and left sub-tree are max-heap
}

//Build max heap
void SortTool::BuildMaxHeap(vector<int>& data) {
    heapSize = data.size(); // initialize heap size
    // Function : Make input data become a max-heap
}
