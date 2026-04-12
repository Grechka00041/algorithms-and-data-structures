//
// Created by Irina on 19.10.2025.
//

#ifndef TIMSORT2_TIMSORT_H
#define TIMSORT2_TIMSORT_H
#include "DynamicArray.h"

class timSort {
public:
    timSort(DynamicArray& array);
    ~timSort();
    void sort();
private:
    struct Run {
        int base;
        int len;
        Run() = default;
        Run(int b, int l) : base(b), len(l) {}
    };
    DynamicArray& array;
    const int MIN_RUN = 32;
    const int MIN_GALLOP = 7;
    int minGallop = MIN_GALLOP;
    static const int INITIAL_STACK_SIZE = 40;
    Run runStack[INITIAL_STACK_SIZE];
    int stackSize = 0;
    int minRun;
    int countMinRun(int arraySize);
    void insertionSort(int left, int right);
    void mergeRuns(int start, int mid, int end);
    void timSorting();
    int gallop(int key, DynamicArray& array, int base, int len);
    void pushRun(int base, int len);
    void mergeCollapse();
    void mergeAt(int i);
    int findRunEnd(int start, int n);

};


#endif //TIMSORT2_TIMSORT_H