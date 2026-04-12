//
// Created by Irina on 19.10.2025.
//

#include "timSort.h"

timSort::timSort(DynamicArray& arr) : array(arr), runStack{}, stackSize(0) {
}

timSort::~timSort() = default;
int timSort::countMinRun(int arraySize) {
    int r = 0;
    while (arraySize >= MIN_RUN) {
        r |= arraySize & 1;
        arraySize >>=1;
    }
    return arraySize + r;

}

void timSort::insertionSort(int left, int right) {
    for (int i = left + 1; i <= right; i++){
        int key = array.get(i);
        int j = i - 1;
        while (j >= left && array.get(j) > key) {
            array.set(j+1, array.get(j));
            j--;
        }
        array.set(j+1, key);
    }
}
void timSort::mergeRuns(int start, int mid, int end) {
    int leftLen = mid - start + 1;
    int rightLen = end - mid;

    DynamicArray left(leftLen);
    DynamicArray right(rightLen);

    left.copyOfRange(array, start, 0, leftLen);
    right.copyOfRange(array, mid + 1, 0, rightLen);

    int i = 0, j = 0;
    int k = start;

    const int MIN_GALLOP = 7;
    int leftWin = 0;
    int rightWin = 0;

    while (i < leftLen && j < rightLen) {
        if (left.get(i) <= right.get(j)) {
            array.set(k++, left.get(i++));
            leftWin++;
            rightWin = 0;
        } else {
            array.set(k++, right.get(j++));
            rightWin++;
            leftWin = 0;
        }

        if (leftWin >= MIN_GALLOP || rightWin >= MIN_GALLOP) {
            if (k > start) {
                i--;
                j--;
                k--;
            }

            if (j < rightLen) {
                int n1 = gallop(right.get(j), left, i, leftLen - i);
                for (int m = 0; m < n1 && i < leftLen; ++m) {
                    array.set(k++, left.get(i++));
                }
            }

            if (i < leftLen) {
                int n2 = gallop(left.get(i), right, j, rightLen - j);
                for (int m = 0; m < n2 && j < rightLen; ++m) {
                    array.set(k++, right.get(j++));
                }
            }

            leftWin = 0;
            rightWin = 0;
        }
    }

    while (i < leftLen) {
        array.set(k++, left.get(i++));
    }
    while (j < rightLen) {
        array.set(k++, right.get(j++));
    }
}

void timSort::sort() {
    if (array.isEmpty() || array.getSize() <= 1) {
        return;
    }
    int n = array.getSize();
    if (n <= MIN_RUN) {
        insertionSort(0, n - 1);
        return;
    }
    timSorting();
}

void timSort::timSorting() {
    int n = array.getSize();
    minRun = countMinRun(n);
    int runStart = 0;
    while (runStart < n) {
        int runEnd = findRunEnd(runStart, n);
        int runLen = runEnd - runStart;

        if (runLen < minRun) {
            int force = std::min(minRun, n - runStart);
            insertionSort(runStart, runStart + force - 1);
            runLen = force;
        }

        pushRun(runStart, runLen);
        mergeCollapse();
        runStart += runLen;
    }
    while (stackSize > 1) {
        mergeAt(stackSize - 2);
    }

}

int timSort::gallop(int key, DynamicArray& arr, int base, int len) {
    int low = 0;
    int high = len;
    while (low < high) {
        int mid = (low + high) / 2;
        if (arr.get(base + mid) < key) {
            low = mid + 1;
        }else {
            high = mid;
        }
    }
    return low;
}

void timSort::pushRun(int base, int len) {
    if (stackSize >= INITIAL_STACK_SIZE) {
        throw std::runtime_error("Stack overflow");
    }
    runStack[stackSize] = Run(base, len);
}

void timSort::mergeCollapse() {
    while (stackSize > 1) {
        int n = stackSize - 2;
        if (n > 0 && runStack[n-1].len <= runStack[n].len + runStack[n+1].len) {
            if (runStack[n-1].len < runStack[n+1].len) {
                n--;
            }
            mergeAt(n);
        }else if (runStack[n].len <= runStack[n+1].len) {
            mergeAt(n);
        }else {
            break;
        }
    }
}
void timSort::mergeAt(int i) {
    Run& run1 = runStack[i];
    Run& run2 = runStack[i+1];
    run1.len += run2.len;
    stackSize--;

    for (int j = i + 1; j < stackSize; j++) {
        runStack[j] = runStack[j+1];
    }

    mergeRuns(run1.base, run1.base + run1.len - run2.len - 1, run1.base + run1.len - 1);

}

int timSort::findRunEnd(int start, int n) {
    if (start >= n - 1) return n;
    int end = start + 2;
    if (array.get(start) > array.get(start + 1)) {
        while (end < n && array.get(end - 1) >= array.get(end)) {
            end++;
        }
        array.reverse(start, end - 1);
    } else {
        while (end < n && array.get(end - 1) <= array.get(end)) {
            end++;
        }
    }

    return end;
}






