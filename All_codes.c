/*
DSA Practicals: Pseudocode, Algorithm and C Code

Notes from the PDF:
- Your index skips Practical 12, so it is not included here. Send me its title and I'll add it.
- Where a question was ambiguous (2A, 4B, 5B, 9), the assumption is stated at the top of that practical.
- Every program is complete and compiles with gcc file.c -o file.

Each practical is an independent C program. Copy the desired program into a separate file to run it.
*/

/* ==========================================================================
Practical 1A: Smallest subarray with sum > k
Assumption: array elements are positive integers (sliding window). Returns 0 if no such subarray exists.

Pseudocode
FUNCTION smallestSubarray(arr, n, k)
    minLen <- n + 1
    sum <- 0
    start <- 0
    FOR end <- 0 TO n-1
        sum <- sum + arr[end]
        WHILE sum > k AND start <= end
            minLen <- MIN(minLen, end - start + 1)
            sum <- sum - arr[start]
            start <- start + 1
        END WHILE
    END FOR
    IF minLen = n + 1 THEN RETURN 0
    RETURN minLen
END FUNCTION

Algorithm
1. Take two pointers start and end (both at index 0), sum = 0, minLen = n+1.
2. Move end right one element at a time and add arr[end] to sum.
3. While sum > k, record the window length end-start+1 if it is smaller than minLen, then subtract arr[start] and move start right (shrinking the window).
4. Repeat until end reaches the last element.
5. If minLen is still n+1, no valid subarray exists, so return 0. Otherwise return minLen.
Time complexity O(n), space O(1).
========================================================================== */
#include <stdio.h>

int smallestSubarray(int arr[], int n, int k) {
    int minLen = n + 1, sum = 0, start = 0;
    for (int end = 0; end < n; end++) {
        sum += arr[end];
        while (sum > k && start <= end) {
            if (end - start + 1 < minLen)
                minLen = end - start + 1;
            sum -= arr[start];
            start++;
        }
    }
    return (minLen == n + 1) ? 0 : minLen;
}

int main() {
    int n, k;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    int arr[n];
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);
    printf("Enter k: ");
    scanf("%d", &k);

    int len = smallestSubarray(arr, n, k);
    if (len == 0)
        printf("No subarray with sum greater than %d\n", k);
    else
        printf("Length of smallest subarray with sum > %d = %d\n", k, len);
    return 0;
}

/* ==========================================================================
Practical 1B: Longest bitonic subarray
A bitonic subarray strictly increases and then strictly decreases (either part may be a single element).

Pseudocode
FUNCTION longestBitonic(arr, n)
    inc[0] <- 1
    FOR i <- 1 TO n-1
        IF arr[i] > arr[i-1] THEN inc[i] <- inc[i-1] + 1
        ELSE inc[i] <- 1
    dec[n-1] <- 1
    FOR i <- n-2 DOWNTO 0
        IF arr[i] > arr[i+1] THEN dec[i] <- dec[i+1] + 1
        ELSE dec[i] <- 1
    maxLen <- 1
    FOR i <- 0 TO n-1
        maxLen <- MAX(maxLen, inc[i] + dec[i] - 1)
    RETURN maxLen
END FUNCTION

Algorithm
1. Create inc[i] = length of the longest strictly increasing run ending at i (scan left to right).
2. Create dec[i] = length of the longest strictly decreasing run starting at i (scan right to left).
3. Element i is a peak of a bitonic subarray of length inc[i] + dec[i] - 1 (the peak is counted twice, so subtract 1).
4. The answer is the maximum of this value over all i.
Time complexity O(n), space O(n).
========================================================================== */
#include <stdio.h>

int longestBitonic(int arr[], int n) {
    int inc[n], dec[n];

    inc[0] = 1;
    for (int i = 1; i < n; i++)
        inc[i] = (arr[i] > arr[i - 1]) ? inc[i - 1] + 1 : 1;

    dec[n - 1] = 1;
    for (int i = n - 2; i >= 0; i--)
        dec[i] = (arr[i] > arr[i + 1]) ? dec[i + 1] + 1 : 1;

    int maxLen = 1;
    for (int i = 0; i < n; i++)
        if (inc[i] + dec[i] - 1 > maxLen)
            maxLen = inc[i] + dec[i] - 1;
    return maxLen;
}

int main() {
    int n;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    int arr[n];
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    printf("Length of longest bitonic subarray = %d\n", longestBitonic(arr, n));
    return 0;
}

/* ==========================================================================
Practical 2A: Linear search with step size k + frequency using binary search
Assumption: the array is sorted. Linear search checks only indices 0, k, 2k, 3k, ... for the key. The frequency of the key in the whole array is then found with binary search (last occurrence minus first occurrence plus 1).

Pseudocode
FUNCTION linearSearchStep(arr, n, key, k)
    FOR i <- 0 TO n-1 STEP k
        IF arr[i] = key THEN RETURN i
    RETURN -1
END FUNCTION

FUNCTION firstOccurrence(arr, n, key)
    low <- 0; high <- n-1; res <- -1
    WHILE low <= high
        mid <- (low + high) / 2
        IF arr[mid] = key THEN res <- mid; high <- mid - 1
        ELSE IF arr[mid] < key THEN low <- mid + 1
        ELSE high <- mid - 1
    RETURN res

FUNCTION lastOccurrence(arr, n, key)    // same, but on a match: low <- mid + 1

FUNCTION frequency(arr, n, key)
    f <- firstOccurrence(arr, n, key)
    IF f = -1 THEN RETURN 0
    RETURN lastOccurrence(arr, n, key) - f + 1

Algorithm
1. Read the sorted array, the key and the step size k.
2. Start at index 0 and jump by k each time, comparing arr[i] with the key. If equal, report the index; if the end is reached, report "not found at step positions".
3. To count frequency, binary search for the first occurrence (on a match, record it and keep searching left).
4. Binary search for the last occurrence (on a match, record it and keep searching right).
5. Frequency = last - first + 1 (0 if the key is absent).
========================================================================== */
#include <stdio.h>

int linearSearchStep(int arr[], int n, int key, int k) {
    for (int i = 0; i < n; i += k)
        if (arr[i] == key)
            return i;
    return -1;
}

int firstOccurrence(int arr[], int n, int key) {
    int low = 0, high = n - 1, res = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == key) { res = mid; high = mid - 1; }
        else if (arr[mid] < key) low = mid + 1;
        else high = mid - 1;
    }
    return res;
}

int lastOccurrence(int arr[], int n, int key) {
    int low = 0, high = n - 1, res = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == key) { res = mid; low = mid + 1; }
        else if (arr[mid] < key) low = mid + 1;
        else high = mid - 1;
    }
    return res;
}

int frequency(int arr[], int n, int key) {
    int f = firstOccurrence(arr, n, key);
    if (f == -1) return 0;
    return lastOccurrence(arr, n, key) - f + 1;
}

int main() {
    int n, key, k;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    int arr[n];
    printf("Enter %d elements in sorted order: ", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);
    printf("Enter key to search: ");
    scanf("%d", &key);
    printf("Enter step size k: ");
    scanf("%d", &k);

    int pos = linearSearchStep(arr, n, key, k);
    if (pos == -1)
        printf("Key %d not found at positions 0, %d, %d, ...\n", key, k, 2 * k);
    else
        printf("Key %d found at index %d (step search)\n", key, pos);

    printf("Frequency of %d in the array = %d\n", key, frequency(arr, n, key));
    return 0;
}

/* ==========================================================================
Practical 2B: Binary search to count occurrences of k in a sorted array

Pseudocode
FUNCTION countOccurrences(arr, n, k)
    first <- findFirst(arr, n, k)
    IF first = -1 THEN RETURN 0
    last <- findLast(arr, n, k)
    RETURN last - first + 1
END FUNCTION

FUNCTION findFirst(arr, n, k)
    low <- 0; high <- n-1; res <- -1
    WHILE low <= high
        mid <- (low + high) / 2
        IF arr[mid] = k THEN res <- mid; high <- mid - 1
        ELSE IF arr[mid] < k THEN low <- mid + 1
        ELSE high <- mid - 1
    RETURN res

FUNCTION findLast(arr, n, k)    // identical, but on a match: low <- mid + 1

Algorithm
1. Binary search the sorted array. When arr[mid] == k, store mid as a candidate and continue left (high = mid-1) to find an earlier occurrence. This gives the first index.
2. Repeat, but continue right (low = mid+1) on a match. This gives the last index.
3. If the first index is -1, the key is absent, so the count is 0.
4. Otherwise count = last - first + 1.
Time complexity O(log n).
========================================================================== */
#include <stdio.h>

int findFirst(int arr[], int n, int k) {
    int low = 0, high = n - 1, res = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == k) { res = mid; high = mid - 1; }
        else if (arr[mid] < k) low = mid + 1;
        else high = mid - 1;
    }
    return res;
}

int findLast(int arr[], int n, int k) {
    int low = 0, high = n - 1, res = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == k) { res = mid; low = mid + 1; }
        else if (arr[mid] < k) low = mid + 1;
        else high = mid - 1;
    }
    return res;
}

int countOccurrences(int arr[], int n, int k) {
    int first = findFirst(arr, n, k);
    if (first == -1) return 0;
    return findLast(arr, n, k) - first + 1;
}

int main() {
    int n, k;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    int arr[n];
    printf("Enter %d elements in sorted order: ", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);
    printf("Enter k: ");
    scanf("%d", &k);

    int first = findFirst(arr, n, k);
    int last = findLast(arr, n, k);
    printf("First occurrence index = %d\n", first);
    printf("Last occurrence index  = %d\n", last);
    printf("%d appears %d time(s)\n", k, countOccurrences(arr, n, k));
    return 0;
}

/* ==========================================================================
Practical 3A: Modified bubble sort on even indices
Only the elements at even indices (0, 2, 4, ...) are sorted in ascending order. Elements at odd indices stay in place.

Pseudocode
PROCEDURE bubbleSortEven(arr, n)
    FOR i <- 0 TO n-1 STEP 2
        swapped <- false
        FOR j <- 0 WHILE j + 2 < n - i STEP 2
            IF arr[j] > arr[j+2] THEN
                SWAP(arr[j], arr[j+2])
                swapped <- true
        IF swapped = false THEN BREAK
END PROCEDURE

Algorithm
1. Treat indices 0, 2, 4, ... as one logical list.
2. In each pass, compare arr[j] with arr[j+2] (the next even-index element) and swap if out of order.
3. After every pass the largest remaining even-index element reaches its place, so the inner loop's limit shrinks by 2.
4. Stop early if a pass makes no swap.
5. Odd-index elements are never touched.
========================================================================== */
#include <stdio.h>

void bubbleSortEven(int arr[], int n) {
    for (int i = 0; i < n; i += 2) {
        int swapped = 0;
        for (int j = 0; j + 2 < n - i; j += 2) {
            if (arr[j] > arr[j + 2]) {
                int t = arr[j];
                arr[j] = arr[j + 2];
                arr[j + 2] = t;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}

int main() {
    int n;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    int arr[n];
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    bubbleSortEven(arr, n);

    printf("Array after sorting even indices: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
    return 0;
}

/* ==========================================================================
Practical 3B: Insertion sort, count the number of shifts

Pseudocode
FUNCTION insertionSortShifts(arr, n)
    shifts <- 0
    FOR i <- 1 TO n-1
        key <- arr[i]
        j <- i - 1
        WHILE j >= 0 AND arr[j] > key
            arr[j+1] <- arr[j]
            shifts <- shifts + 1
            j <- j - 1
        arr[j+1] <- key
    RETURN shifts
END FUNCTION

Algorithm
1. Start with shifts = 0. Treat arr[0] as the sorted part.
2. For each next element key = arr[i], look at the sorted part on its left.
3. While the element on the left is greater than key, move it one position right and increase shifts by 1 (comparisons are not counted).
4. Place key in the gap that remains.
5. After the last element, shifts is the answer.
========================================================================== */
#include <stdio.h>

int insertionSortShifts(int arr[], int n) {
    int shifts = 0;
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            shifts++;
            j--;
        }
        arr[j + 1] = key;
    }
    return shifts;
}

int main() {
    int n;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    int arr[n];
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    int shifts = insertionSortShifts(arr, n);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\nTotal shifts = %d\n", shifts);
    return 0;
}

/* ==========================================================================
Practical 4A: Merge sort, count inversions
An inversion is a pair (i, j) with i < j and arr[i] > arr[j].

Pseudocode
FUNCTION mergeSortCount(arr, temp, left, right)
    count <- 0
    IF left < right THEN
        mid <- (left + right) / 2
        count <- count + mergeSortCount(arr, temp, left, mid)
        count <- count + mergeSortCount(arr, temp, mid+1, right)
        count <- count + mergeCount(arr, temp, left, mid, right)
    RETURN count

FUNCTION mergeCount(arr, temp, left, mid, right)
    i <- left; j <- mid+1; k <- left; inv <- 0
    WHILE i <= mid AND j <= right
        IF arr[i] <= arr[j] THEN temp[k++] <- arr[i++]
        ELSE
            temp[k++] <- arr[j++]
            inv <- inv + (mid - i + 1)    // all remaining left elements are greater
    copy remaining elements of left half, then right half, into temp
    copy temp[left..right] back to arr
    RETURN inv

Algorithm
1. Split the array into two halves recursively until each part has one element.
2. Merge two sorted halves with two pointers i (left half) and j (right half).
3. If arr[i] <= arr[j], take from the left half (no inversion).
4. If arr[i] > arr[j], then arr[i] and every element after it in the left half (mid - i + 1 elements) are greater than arr[j], so add mid - i + 1 to the inversion count and take arr[j].
5. Total inversions = inversions in left half + inversions in right half + inversions found while merging.
Time complexity O(n log n).
========================================================================== */
#include <stdio.h>

long long mergeCount(int arr[], int temp[], int left, int mid, int right) {
    int i = left, j = mid + 1, k = left;
    long long inv = 0;

    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j])
            temp[k++] = arr[i++];
        else {
            temp[k++] = arr[j++];
            inv += (mid - i + 1);
        }
    }
    while (i <= mid)   temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];
    for (i = left; i <= right; i++)
        arr[i] = temp[i];
    return inv;
}

long long mergeSortCount(int arr[], int temp[], int left, int right) {
    long long count = 0;
    if (left < right) {
        int mid = left + (right - left) / 2;
        count += mergeSortCount(arr, temp, left, mid);
        count += mergeSortCount(arr, temp, mid + 1, right);
        count += mergeCount(arr, temp, left, mid, right);
    }
    return count;
}

int main() {
    int n;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    int arr[n], temp[n];
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    long long inv = mergeSortCount(arr, temp, 0, n - 1);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\nNumber of inversions = %lld\n", inv);
    return 0;
}

/* ==========================================================================
Practical 4B: Selection sort, final index of each original element
Assumption: for each original element, the output stores the position it ends up at after sorting. Equal values are ranked by their original order, so the result is a valid permutation.
Example: arr = {40, 10, 30, 20} gives sorted {10, 20, 30, 40} and result {3, 0, 2, 1}.

Pseudocode
FUNCTION selectionSortPositions(arr, n, result)
    FOR i <- 0 TO n-1
        idx[i] <- i                       // idx holds ORIGINAL indices
    FOR i <- 0 TO n-2
        minPos <- i
        FOR j <- i+1 TO n-1
            IF arr[idx[j]] < arr[idx[minPos]]
                OR (arr[idx[j]] = arr[idx[minPos]] AND idx[j] < idx[minPos])
                minPos <- j
        SWAP(idx[i], idx[minPos])
    FOR i <- 0 TO n-1
        result[idx[i]] <- i               // element idx[i] ends at position i
END FUNCTION

Algorithm
1. Make an array idx = {0, 1, ..., n-1} of original indices.
2. Run selection sort on idx, but compare by arr[idx[...]] (ties broken by smaller original index).
3. In each round find the position of the smallest remaining value and swap it into position i.
4. After sorting, idx[i] is the original index of the element that belongs at sorted position i.
5. So set result[idx[i]] = i. The original array is left unchanged.
========================================================================== */
#include <stdio.h>

void selectionSortPositions(int arr[], int n, int result[]) {
    int idx[n];
    for (int i = 0; i < n; i++)
        idx[i] = i;

    for (int i = 0; i < n - 1; i++) {
        int minPos = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[idx[j]] < arr[idx[minPos]] ||
                (arr[idx[j]] == arr[idx[minPos]] && idx[j] < idx[minPos]))
                minPos = j;
        }
        int t = idx[i];
        idx[i] = idx[minPos];
        idx[minPos] = t;
    }

    for (int i = 0; i < n; i++)
        result[idx[i]] = i;
}

int main() {
    int n;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    int arr[n], result[n];
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    selectionSortPositions(arr, n, result);

    printf("Original array    : ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\nFinal index array : ");
    for (int i = 0; i < n; i++) printf("%d ", result[i]);
    printf("\n");
    return 0;
}

/* ==========================================================================
Practical 5A: Quick sort with the middle element as pivot

Pseudocode
PROCEDURE quickSort(arr, low, high)
    IF low < high THEN
        p <- partition(arr, low, high)
        quickSort(arr, low, p - 1)
        quickSort(arr, p + 1, high)

FUNCTION partition(arr, low, high)
    mid <- low + (high - low) / 2
    SWAP(arr[mid], arr[high])     // move middle pivot to the end
    pivot <- arr[high]
    i <- low - 1
    FOR j <- low TO high - 1
        IF arr[j] <= pivot THEN
            i <- i + 1
            SWAP(arr[i], arr[j])
    SWAP(arr[i+1], arr[high])
    RETURN i + 1

Algorithm
1. Choose the middle element arr[(low+high)/2] as the pivot.
2. Swap the pivot to the last position so the standard partition scheme can be used.
3. Scan from low to high-1; every element <= pivot is moved to the left region.
4. Put the pivot right after the left region. It is now in its final sorted position.
5. Recursively sort the left part and the right part.
Average time O(n log n), worst case O(n^2).
========================================================================== */
#include <stdio.h>

void swap(int *a, int *b) {
    int t = *a; *a = *b; *b = t;
}

int partition(int arr[], int low, int high) {
    int mid = low + (high - low) / 2;
    swap(&arr[mid], &arr[high]);
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);
        quickSort(arr, low, p - 1);
        quickSort(arr, p + 1, high);
    }
}

int main() {
    int n;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    int arr[n];
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    quickSort(arr, 0, n - 1);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
    return 0;
}

/* ==========================================================================
Practical 5B: Heap sort, top k largest elements
Approach: keep a min-heap of size k. The root is the smallest of the k largest elements seen so far. A heap-sort pass on the min-heap then gives the result in descending order.

Pseudocode
PROCEDURE heapify(h, size, i)                // min-heap
    smallest <- i; l <- 2i+1; r <- 2i+2
    IF l < size AND h[l] < h[smallest] THEN smallest <- l
    IF r < size AND h[r] < h[smallest] THEN smallest <- r
    IF smallest != i THEN SWAP(h[i], h[smallest]); heapify(h, size, smallest)

PROCEDURE topK(arr, n, k, result)
    copy first k elements of arr into h
    FOR i <- k/2 - 1 DOWNTO 0: heapify(h, k, i)    // build min-heap
    FOR i <- k TO n-1
        IF arr[i] > h[0] THEN
            h[0] <- arr[i]
            heapify(h, k, 0)
    FOR i <- k-1 DOWNTO 1                   // heap sort pass
        SWAP(h[0], h[i])
        heapify(h, i, 0)
    result <- h                             // descending order

Algorithm
1. Put the first k elements into an array h and build a min-heap from it.
2. For every remaining element: if it is larger than the root (the smallest of the current top k), replace the root with it and heapify down.
3. After all elements are processed, h contains the k largest elements.
4. Run the heap-sort step (swap root with last element, shrink heap, heapify). With a min-heap this leaves h sorted in descending order.
5. Print h.
Time complexity O(n log k), space O(k).
========================================================================== */
#include <stdio.h>

void swap(int *a, int *b) {
    int t = *a; *a = *b; *b = t;
}

void heapify(int h[], int size, int i) {
    int smallest = i, l = 2 * i + 1, r = 2 * i + 2;
    if (l < size && h[l] < h[smallest]) smallest = l;
    if (r < size && h[r] < h[smallest]) smallest = r;
    if (smallest != i) {
        swap(&h[i], &h[smallest]);
        heapify(h, size, smallest);
    }
}

void topK(int arr[], int n, int k, int h[]) {
    for (int i = 0; i < k; i++)
        h[i] = arr[i];
    for (int i = k / 2 - 1; i >= 0; i--)
        heapify(h, k, i);

    for (int i = k; i < n; i++) {
        if (arr[i] > h[0]) {
            h[0] = arr[i];
            heapify(h, k, 0);
        }
    }
    for (int i = k - 1; i > 0; i--) {
        swap(&h[0], &h[i]);
        heapify(h, i, 0);
    }
}

int main() {
    int n, k;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    int arr[n];
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);
    printf("Enter k: ");
    scanf("%d", &k);

    if (k <= 0 || k > n) {
        printf("k must be between 1 and %d\n", n);
        return 1;
    }
    int h[k];
    topK(arr, n, k, h);

    printf("Top %d largest elements: ", k);
    for (int i = 0; i < k; i++)
        printf("%d ", h[i]);
    printf("\n");
    return 0;
}

/* ==========================================================================
Practical 6: Singly linked list with menu

Pseudocode
STRUCT Node: data, next
head <- NULL

PROCEDURE insertFront(v): new.next <- head; head <- new
PROCEDURE insertEnd(v):
    IF head = NULL THEN head <- new
    ELSE temp <- head; WHILE temp.next != NULL: temp <- temp.next
         temp.next <- new
PROCEDURE insertPos(v, pos):
    IF pos = 1 THEN insertFront(v)
    ELSE temp <- head; move temp to node (pos-1)
         IF temp = NULL THEN "invalid position"
         ELSE new.next <- temp.next; temp.next <- new
PROCEDURE deleteFront(): IF head = NULL THEN underflow ELSE t <- head; head <- head.next; free(t)
PROCEDURE deleteEnd():
    IF head = NULL THEN underflow
    ELSE IF head.next = NULL THEN free(head); head <- NULL
    ELSE temp <- head; WHILE temp.next.next != NULL: temp <- temp.next
         free(temp.next); temp.next <- NULL
PROCEDURE deletePos(pos):
    IF pos = 1 THEN deleteFront()
    ELSE temp <- node at (pos-1); IF temp = NULL OR temp.next = NULL THEN invalid
         ELSE d <- temp.next; temp.next <- d.next; free(d)

REPEAT: display menu, read choice, SWITCH(choice) call procedure UNTIL choice = exit

Algorithm
1. Define a node with data and a next pointer; keep a global head pointer (empty list: head = NULL).
2. Create: read n values and insert each at the end.
3. Insert at front: new node points to head, then head becomes the new node.
4. Insert at end: walk to the last node and link the new node after it.
5. Insert at position: walk to the node before the position and link the new node in between.
6. Delete from front: move head to the next node and free the old one.
7. Delete from end: walk to the second last node, free the last, set next = NULL.
8. Delete from position: walk to the node before the position, bypass the target node and free it.
9. A do-while loop shows a menu and a switch calls the chosen operation.
========================================================================== */
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *head = NULL;

struct Node *newNode(int v) {
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    n->data = v;
    n->next = NULL;
    return n;
}

void insertFront(int v) {
    struct Node *n = newNode(v);
    n->next = head;
    head = n;
}

void insertEnd(int v) {
    struct Node *n = newNode(v);
    if (head == NULL) { head = n; return; }
    struct Node *temp = head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = n;
}

void insertPos(int v, int pos) {
    if (pos < 1) { printf("Invalid position\n"); return; }
    if (pos == 1) { insertFront(v); return; }
    struct Node *temp = head;
    for (int i = 1; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;
    if (temp == NULL) { printf("Invalid position\n"); return; }
    struct Node *n = newNode(v);
    n->next = temp->next;
    temp->next = n;
}

void deleteFront() {
    if (head == NULL) { printf("List is empty\n"); return; }
    struct Node *t = head;
    head = head->next;
    printf("Deleted %d\n", t->data);
    free(t);
}

void deleteEnd() {
    if (head == NULL) { printf("List is empty\n"); return; }
    if (head->next == NULL) {
        printf("Deleted %d\n", head->data);
        free(head);
        head = NULL;
        return;
    }
    struct Node *temp = head;
    while (temp->next->next != NULL)
        temp = temp->next;
    printf("Deleted %d\n", temp->next->data);
    free(temp->next);
    temp->next = NULL;
}

void deletePos(int pos) {
    if (head == NULL) { printf("List is empty\n"); return; }
    if (pos < 1) { printf("Invalid position\n"); return; }
    if (pos == 1) { deleteFront(); return; }
    struct Node *temp = head;
    for (int i = 1; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;
    if (temp == NULL || temp->next == NULL) {
        printf("Invalid position\n");
        return;
    }
    struct Node *d = temp->next;
    temp->next = d->next;
    printf("Deleted %d\n", d->data);
    free(d);
}

void display() {
    if (head == NULL) { printf("List is empty\n"); return; }
    struct Node *temp = head;
    printf("List: ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    int choice, v, pos, n;
    do {
        printf("\n--- LINKED LIST MENU ---\n");
        printf("1. Create list\n2. Insert at front\n3. Insert at end\n");
        printf("4. Insert at position\n5. Delete from front\n6. Delete from end\n");
        printf("7. Delete from position\n8. Display\n0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("How many nodes? ");
                scanf("%d", &n);
                for (int i = 0; i < n; i++) {
                    printf("Enter value %d: ", i + 1);
                    scanf("%d", &v);
                    insertEnd(v);
                }
                break;
            case 2:
                printf("Enter value: "); scanf("%d", &v);
                insertFront(v);
                break;
            case 3:
                printf("Enter value: "); scanf("%d", &v);
                insertEnd(v);
                break;
            case 4:
                printf("Enter value and position (1-based): ");
                scanf("%d %d", &v, &pos);
                insertPos(v, pos);
                break;
            case 5: deleteFront(); break;
            case 6: deleteEnd(); break;
            case 7:
                printf("Enter position: "); scanf("%d", &pos);
                deletePos(pos);
                break;
            case 8: display(); break;
            case 0: printf("Exiting...\n"); break;
            default: printf("Invalid choice\n");
        }
    } while (choice != 0);
    return 0;
}

/* ==========================================================================
Practical 7A: Stack using array, balanced parentheses

Pseudocode
FUNCTION isBalanced(exp)
    top <- -1
    FOR each character ch IN exp
        IF ch IN ('(', '{', '[') THEN push(ch)
        ELSE IF ch IN (')', '}', ']') THEN
            IF stack is empty THEN RETURN false
            open <- pop()
            IF open does not match ch THEN RETURN false
    RETURN (stack is empty)
END FUNCTION

Algorithm
1. Create an empty stack (array with top = -1).
2. Read the expression character by character.
3. If the character is an opening bracket, push it.
4. If it is a closing bracket: if the stack is empty, the expression is unbalanced. Otherwise pop the top and check that it is the matching opening bracket; if not, it is unbalanced.
5. Ignore all other characters.
6. At the end the expression is balanced only if the stack is empty.
========================================================================== */
#include <stdio.h>

#define MAX 1000

char stack[MAX];
int top = -1;

void push(char c) {
    if (top == MAX - 1) {
        printf("Stack overflow\n");
        return;
    }
    stack[++top] = c;
}

char pop() {
    if (top == -1) return '\0';
    return stack[top--];
}

int isMatching(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '{' && close == '}') ||
           (open == '[' && close == ']');
}

int isBalanced(char exp[]) {
    top = -1;
    for (int i = 0; exp[i] != '\0'; i++) {
        char ch = exp[i];
        if (ch == '(' || ch == '{' || ch == '[')
            push(ch);
        else if (ch == ')' || ch == '}' || ch == ']') {
            if (top == -1) return 0;
            if (!isMatching(pop(), ch)) return 0;
        }
    }
    return top == -1;
}

int main() {
    char exp[MAX];
    printf("Enter expression: ");
    scanf("%s", exp);

    if (isBalanced(exp))
        printf("Balanced\n");
    else
        printf("Not Balanced\n");
    return 0;
}

/* ==========================================================================
Practical 7B: Stack using linked list, palindrome check

Pseudocode
STRUCT Node: data (char), next
top <- NULL
FUNCTION isPalindrome(s)
    FOR each character c IN s: push(c)
    result <- true
    FOR i <- 0 TO length(s) - 1
        IF pop() != s[i] THEN result <- false
    RETURN result
END FUNCTION

Algorithm
1. Implement a stack where push inserts a node at the head of a linked list and pop removes the head node.
2. Push every character of the string onto the stack. The last character ends up on top.
3. Pop the characters one by one; this gives the string in reverse order.
4. Compare each popped character with the string from the beginning. If any pair differs, it is not a palindrome.
5. Keep popping even after a mismatch so all nodes are freed.
========================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    char data;
    struct Node *next;
};

struct Node *top = NULL;

void push(char c) {
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    n->data = c;
    n->next = top;
    top = n;
}

char pop() {
    if (top == NULL) return '\0';
    struct Node *t = top;
    char c = t->data;
    top = top->next;
    free(t);
    return c;
}

int isPalindrome(char s[]) {
    int len = strlen(s);
    for (int i = 0; i < len; i++)
        push(s[i]);

    int result = 1;
    for (int i = 0; i < len; i++) {
        if (pop() != s[i])
            result = 0;
    }
    return result;
}

int main() {
    char s[200];
    printf("Enter a string (no spaces): ");
    scanf("%s", s);

    if (isPalindrome(s))
        printf("\"%s\" is a palindrome\n", s);
    else
        printf("\"%s\" is not a palindrome\n", s);
    return 0;
}

/* ==========================================================================
Practical 8A: Queue using array, reverse first k elements in place

Pseudocode
PROCEDURE enqueue(x): IF rear = MAX-1 THEN overflow ELSE rear <- rear + 1; q[rear] <- x

PROCEDURE reverseFirstK(k)
    size <- rear - front + 1
    IF k <= 0 OR k > size THEN "invalid k"; RETURN
    i <- front
    j <- front + k - 1
    WHILE i < j
        SWAP(q[i], q[j])
        i <- i + 1
        j <- j - 1
END PROCEDURE

Algorithm
1. Implement the queue in an array with front = 0 and rear = -1 (empty).
2. Enqueue the input elements at rear.
3. Check that 1 <= k <= size.
4. Use two pointers: i at the front and j at position front + k - 1.
5. Swap q[i] and q[j], move i forward and j backward until they meet. This reverses the first k elements without extra memory.
6. Elements after position k are untouched.
========================================================================== */
#include <stdio.h>

#define MAX 100

int q[MAX];
int front = 0, rear = -1;

void enqueue(int x) {
    if (rear == MAX - 1) {
        printf("Queue overflow\n");
        return;
    }
    q[++rear] = x;
}

void display() {
    if (rear < front) { printf("Queue is empty\n"); return; }
    printf("Queue (front to rear): ");
    for (int i = front; i <= rear; i++)
        printf("%d ", q[i]);
    printf("\n");
}

void reverseFirstK(int k) {
    int size = rear - front + 1;
    if (k <= 0 || k > size) {
        printf("Invalid k\n");
        return;
    }
    int i = front, j = front + k - 1;
    while (i < j) {
        int t = q[i];
        q[i] = q[j];
        q[j] = t;
        i++;
        j--;
    }
}

int main() {
    int n, k, x;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &x);
        enqueue(x);
    }
    printf("Enter k: ");
    scanf("%d", &k);

    printf("Before: ");
    display();
    reverseFirstK(k);
    printf("After : ");
    display();
    return 0;
}

/* ==========================================================================
Practical 8B: Queue using linked list, rotate by k positions
Rotation: the front element is removed and added at the rear, repeated k times.

Pseudocode
STRUCT Node: data, next
front <- NULL; rear <- NULL

PROCEDURE enqueue(x):
    new.data <- x; new.next <- NULL
    IF rear = NULL THEN front <- new; rear <- new
    ELSE rear.next <- new; rear <- new

FUNCTION dequeue():
    t <- front; x <- t.data
    front <- front.next
    IF front = NULL THEN rear <- NULL
    free(t); RETURN x

PROCEDURE rotate(k)
    size <- count of nodes
    IF size = 0 THEN RETURN
    k <- k MOD size
    REPEAT k times
        x <- dequeue()
        enqueue(x)

Algorithm
1. Maintain front and rear pointers; enqueue adds at the rear, dequeue removes from the front.
2. Count the number of elements. If the queue is empty, nothing to rotate.
3. Reduce k to k % size (rotating by size returns the same queue).
4. Repeat k times: dequeue the front element and enqueue it at the rear.
5. Display the queue.
========================================================================== */
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *front = NULL, *rear = NULL;

void enqueue(int x) {
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    n->data = x;
    n->next = NULL;
    if (rear == NULL) {
        front = rear = n;
    } else {
        rear->next = n;
        rear = n;
    }
}

int dequeue() {
    struct Node *t = front;
    int x = t->data;
    front = front->next;
    if (front == NULL) rear = NULL;
    free(t);
    return x;
}

int count() {
    int c = 0;
    for (struct Node *t = front; t != NULL; t = t->next)
        c++;
    return c;
}

void display() {
    if (front == NULL) { printf("Queue is empty\n"); return; }
    printf("Queue (front to rear): ");
    for (struct Node *t = front; t != NULL; t = t->next)
        printf("%d ", t->data);
    printf("\n");
}

void rotate(int k) {
    int size = count();
    if (size == 0) return;
    k = k % size;
    for (int i = 0; i < k; i++) {
        int x = dequeue();
        enqueue(x);
    }
}

int main() {
    int n, k, x;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &x);
        enqueue(x);
    }
    printf("Enter k: ");
    scanf("%d", &k);

    printf("Before: ");
    display();
    rotate(k);
    printf("After : ");
    display();
    return 0;
}

/* ==========================================================================
Practical 9: Circular queue, rotate right by k positions
Rotate right by 1 means the rear element moves to the front.

Pseudocode
PROCEDURE rotateRight(k)
    IF count = 0 THEN RETURN
    k <- k MOD count
    REPEAT k times
        val <- q[rear]
        rear <- (rear - 1 + N) MOD N
        front <- (front - 1 + N) MOD N
        q[front] <- val
END PROCEDURE

Algorithm
1. Implement a circular queue in an array of size N with front, rear and count. Enqueue uses rear = (rear+1) % N.
2. Reduce k to k % count.
3. For each rotation: read the rear element, move rear one step back (circularly), move front one step back (circularly) and store the saved element at the new front.
4. Each such step makes the old last element the new first element, and the queue size stays the same.
5. Display from front, count elements, using (i+1) % N.
========================================================================== */
#include <stdio.h>

#define N 10

int q[N];
int front = -1, rear = -1, count = 0;

void enqueue(int x) {
    if (count == N) {
        printf("Queue is full\n");
        return;
    }
    if (count == 0)
        front = rear = 0;
    else
        rear = (rear + 1) % N;
    q[rear] = x;
    count++;
}

void display() {
    if (count == 0) { printf("Queue is empty\n"); return; }
    printf("Circular queue (front to rear): ");
    int i = front;
    for (int c = 0; c < count; c++) {
        printf("%d ", q[i]);
        i = (i + 1) % N;
    }
    printf("\n");
}

void rotateRight(int k) {
    if (count == 0) return;
    k = k % count;
    for (int i = 0; i < k; i++) {
        int val = q[rear];
        rear = (rear - 1 + N) % N;
        front = (front - 1 + N) % N;
        q[front] = val;
    }
}

int main() {
    int n, k, x;
    printf("Enter number of elements (max %d): ", N);
    scanf("%d", &n);
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &x);
        enqueue(x);
    }
    printf("Enter k: ");
    scanf("%d", &k);

    printf("Before: ");
    display();
    rotateRight(k);
    printf("After : ");
    display();
    return 0;
}

/* ==========================================================================
Practical 10: Binary tree (array and linked list), BST and deletion
Array representation uses level order: children of index i are at 2i+1 and 2i+2. Enter -1 for an empty node. Deletion in the BST covers all three cases (leaf, one child, two children), and deleting the root works through the same code.

Pseudocode
// Binary tree from array
FUNCTION buildFromArray(arr, i, n)
    IF i >= n OR arr[i] = -1 THEN RETURN NULL
    node <- newNode(arr[i])
    node.left <- buildFromArray(arr, 2i+1, n)
    node.right <- buildFromArray(arr, 2i+2, n)
    RETURN node

// BST insert
FUNCTION insert(root, key)
    IF root = NULL THEN RETURN newNode(key)
    IF key < root.data THEN root.left <- insert(root.left, key)
    ELSE IF key > root.data THEN root.right <- insert(root.right, key)
    RETURN root

// BST delete
FUNCTION deleteNode(root, key)
    IF root = NULL THEN RETURN NULL
    IF key < root.data THEN root.left <- deleteNode(root.left, key)
    ELSE IF key > root.data THEN root.right <- deleteNode(root.right, key)
    ELSE
        IF root.left = NULL AND root.right = NULL THEN free(root); RETURN NULL  // Case 1: leaf
        IF root.left = NULL THEN temp <- root.right; free(root); RETURN temp  // Case 2: one child
        IF root.right = NULL THEN temp <- root.left; free(root); RETURN temp
        succ <- minimum node of root.right  // Case 3: two children
        root.data <- succ.data
        root.right <- deleteNode(root.right, succ.data)
    RETURN root

Algorithm
1. Array tree: store values level by level; the left child of i is 2i+1, the right child is 2i+2, the parent is (i-1)/2. -1 marks a missing node.
2. Linked list tree: recursively create a node for arr[i], then build its left subtree from index 2i+1 and right subtree from 2i+2.
3. BST insert: go left if the key is smaller, right if larger, and attach a new node where a NULL is reached.
4. BST delete, find the node, then:
   - Case 1 (leaf): free it and return NULL to the parent.
   - Case 2 (one child): free it and return its only child to the parent.
   - Case 3 (two children): copy the inorder successor (smallest node of the right subtree) into this node, then delete the successor from the right subtree.
5. If the node being deleted is the root, the function returns the new root, which is stored back in root.
6. A menu with switch drives all operations.
========================================================================== */
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node *newNode(int v) {
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    n->data = v;
    n->left = n->right = NULL;
    return n;
}

/* ---------- Binary tree using array ---------- */
void displayArrayTree(int arr[], int n) {
    printf("Index : Value (left child, right child)\n");
    for (int i = 0; i < n; i++) {
        if (arr[i] == -1) continue;
        int l = 2 * i + 1, r = 2 * i + 2;
        printf("%3d   : %-5d (", i, arr[i]);
        if (l < n && arr[l] != -1) printf("%d, ", arr[l]); else printf("-, ");
        if (r < n && arr[r] != -1) printf("%d)\n", arr[r]); else printf("-)\n");
    }
}

/* ---------- Binary tree using linked list ---------- */
struct Node *buildFromArray(int arr[], int i, int n) {
    if (i >= n || arr[i] == -1) return NULL;
    struct Node *node = newNode(arr[i]);
    node->left = buildFromArray(arr, 2 * i + 1, n);
    node->right = buildFromArray(arr, 2 * i + 2, n);
    return node;
}

void inorder(struct Node *root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void preorder(struct Node *root) {
    if (root == NULL) return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

/* ---------- Binary search tree ---------- */
struct Node *insert(struct Node *root, int key) {
    if (root == NULL) return newNode(key);
    if (key < root->data)
        root->left = insert(root->left, key);
    else if (key > root->data)
        root->right = insert(root->right, key);
    else
        printf("Duplicate %d ignored\n", key);
    return root;
}

struct Node *minValueNode(struct Node *root) {
    while (root->left != NULL)
        root = root->left;
    return root;
}

struct Node *deleteNode(struct Node *root, int key) {
    if (root == NULL) {
        printf("Key %d not found\n", key);
        return NULL;
    }
    if (key < root->data)
        root->left = deleteNode(root->left, key);
    else if (key > root->data)
        root->right = deleteNode(root->right, key);
    else {
        /* Case 1: leaf node */
        if (root->left == NULL && root->right == NULL) {
            free(root);
            return NULL;
        }
        /* Case 2: only one child */
        if (root->left == NULL) {
            struct Node *temp = root->right;
            free(root);
            return temp;
        }
        if (root->right == NULL) {
            struct Node *temp = root->left;
            free(root);
            return temp;
        }
        /* Case 3: two children (also covers a root with two children) */
        struct Node *succ = minValueNode(root->right);
        root->data = succ->data;
        root->right = deleteNode(root->right, succ->data);
    }
    return root;
}

int main() {
    int arr[MAX], n = 0, choice, val;
    struct Node *btree = NULL, *bst = NULL;

    do {
        printf("\n--- TREE MENU ---\n");
        printf("1. Create binary tree using array (-1 = empty node)\n");
        printf("2. Create binary tree using linked list (from the array)\n");
        printf("3. Insert into BST\n");
        printf("4. Delete from BST\n");
        printf("5. Display BST (inorder and preorder)\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter number of array positions (max %d): ", MAX);
                scanf("%d", &n);
                if (n > MAX) n = MAX;
                printf("Enter %d values: ", n);
                for (int i = 0; i < n; i++)
                    scanf("%d", &arr[i]);
                displayArrayTree(arr, n);
                break;
            case 2:
                if (n == 0) { printf("Create the array tree first (option 1)\n"); break; }
                btree = buildFromArray(arr, 0, n);
                printf("Inorder  : "); inorder(btree);
                printf("\nPreorder : "); preorder(btree);
                printf("\n");
                break;
            case 3:
                printf("Enter value to insert: ");
                scanf("%d", &val);
                bst = insert(bst, val);
                break;
            case 4:
                printf("Enter value to delete: ");
                scanf("%d", &val);
                bst = deleteNode(bst, val);
                break;
            case 5:
                if (bst == NULL) { printf("BST is empty\n"); break; }
                printf("Inorder  : "); inorder(bst);
                printf("\nPreorder : "); preorder(bst);
                printf("\n");
                break;
            case 0: printf("Exiting...\n"); break;
            default: printf("Invalid choice\n");
        }
    } while (choice != 0);
    return 0;
}

/* ==========================================================================
Practical 11: Tree traversals (recursive and non-recursive)
A BST is built from the input values, then all three traversals are printed both ways.

Pseudocode
// Recursive
PROCEDURE inorder(root): IF root != NULL: inorder(root.left); visit(root); inorder(root.right)
PROCEDURE preorder(root): IF root != NULL: visit(root); preorder(root.left); preorder(root.right)
PROCEDURE postorder(root): IF root != NULL: postorder(root.left); postorder(root.right); visit(root)

// Non-recursive
PROCEDURE inorderIter(root)
    curr <- root
    WHILE curr != NULL OR stack not empty
        WHILE curr != NULL: push(curr); curr <- curr.left
        curr <- pop()
        visit(curr)
        curr <- curr.right

PROCEDURE preorderIter(root)
    IF root = NULL THEN RETURN
    push(root)
    WHILE stack not empty
        node <- pop(); visit(node)
        IF node.right != NULL THEN push(node.right)
        IF node.left != NULL THEN push(node.left)

PROCEDURE postorderIter(root)  // two stacks
    push(s1, root)
    WHILE s1 not empty
        node <- pop(s1); push(s2, node)
        IF node.left != NULL THEN push(s1, node.left)
        IF node.right != NULL THEN push(s1, node.right)
    WHILE s2 not empty: visit(pop(s2))

Algorithm
1. Recursive: Inorder is Left-Root-Right, Preorder is Root-Left-Right, Postorder is Left-Right-Root. Each calls itself on the children.
2. Inorder (iterative): go as far left as possible pushing nodes; pop a node, visit it, then move to its right child; repeat until the stack is empty and the current pointer is NULL.
3. Preorder (iterative): push the root; pop a node and visit it; push its right child and then its left child (so left is processed first).
4. Postorder (iterative): use two stacks. Pop from stack 1, push to stack 2, and push that node's left then right child onto stack 1. When stack 1 is empty, popping stack 2 gives Left-Right-Root order.
========================================================================== */
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node *newNode(int v) {
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    n->data = v;
    n->left = n->right = NULL;
    return n;
}

struct Node *insert(struct Node *root, int key) {
    if (root == NULL) return newNode(key);
    if (key < root->data)
        root->left = insert(root->left, key);
    else if (key > root->data)
        root->right = insert(root->right, key);
    return root;
}

/* ---------- Recursive traversals ---------- */
void inorder(struct Node *root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void preorder(struct Node *root) {
    if (root == NULL) return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void postorder(struct Node *root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

/* ---------- Non-recursive traversals ---------- */
void inorderIter(struct Node *root) {
    struct Node *stack[MAX];
    int top = -1;
    struct Node *curr = root;
    while (curr != NULL || top != -1) {
        while (curr != NULL) {
            stack[++top] = curr;
            curr = curr->left;
        }
        curr = stack[top--];
        printf("%d ", curr->data);
        curr = curr->right;
    }
}

void preorderIter(struct Node *root) {
    if (root == NULL) return;
    struct Node *stack[MAX];
    int top = -1;
    stack[++top] = root;
    while (top != -1) {
        struct Node *node = stack[top--];
        printf("%d ", node->data);
        if (node->right) stack[++top] = node->right;
        if (node->left) stack[++top] = node->left;
    }
}

void postorderIter(struct Node *root) {
    if (root == NULL) return;
    struct Node *s1[MAX], *s2[MAX];
    int t1 = -1, t2 = -1;
    s1[++t1] = root;
    while (t1 != -1) {
        struct Node *node = s1[t1--];
        s2[++t2] = node;
        if (node->left) s1[++t1] = node->left;
        if (node->right) s1[++t1] = node->right;
    }
    while (t2 != -1)
        printf("%d ", s2[t2--]->data);
}

int main() {
    int n, v;
    struct Node *root = NULL;

    printf("Enter number of nodes: ");
    scanf("%d", &n);
    printf("Enter %d values: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &v);
        root = insert(root, v);
    }

    printf("\n--- Recursive ---\n");
    printf("Inorder   : "); inorder(root);
    printf("\nPreorder  : "); preorder(root);
    printf("\nPostorder : "); postorder(root);

    printf("\n\n--- Non-recursive ---\n");
    printf("Inorder   : "); inorderIter(root);
    printf("\nPreorder  : "); preorderIter(root);
    printf("\nPostorder : "); postorderIter(root);
    printf("\n");
    return 0;
}

/* ==========================================================================
Practical 13: Graph using adjacency matrix and adjacency list
An undirected graph with vertices numbered 0 to V-1.

Pseudocode
adjMatrix[V][V] <- all 0
adjList[V]      <- all NULL

PROCEDURE addEdge(u, v)
    adjMatrix[u][v] <- 1
    adjMatrix[v][u] <- 1
    append node(v) to the list adjList[u]
    append node(u) to the list adjList[v]

PROCEDURE printMatrix()
    FOR i <- 0 TO V-1: print row adjMatrix[i]

PROCEDURE printList()
    FOR i <- 0 TO V-1
        print i, then every node in adjList[i]

Algorithm
1. Read the number of vertices V and edges E.
2. Adjacency matrix: a V x V array; for edge (u, v) set adj[u][v] = adj[v][u] = 1.
3. Adjacency list: an array of V linked lists; for edge (u, v) add v to the list of u and u to the list of v.
4. Read each edge and call addEdge.
5. Print the matrix row by row, and for each vertex print its list of neighbours.
For a directed graph, remove the second assignment/second list insertion in addEdge.
========================================================================== */
#include <stdio.h>
#include <stdlib.h>

#define MAX 20

struct AdjNode {
    int dest;
    struct AdjNode *next;
};

int adjMatrix[MAX][MAX];
struct AdjNode *adjList[MAX];

void appendNode(int u, int v) {
    struct AdjNode *n = (struct AdjNode *)malloc(sizeof(struct AdjNode));
    n->dest = v;
    n->next = NULL;
    if (adjList[u] == NULL) {
        adjList[u] = n;
    } else {
        struct AdjNode *t = adjList[u];
        while (t->next != NULL)
            t = t->next;
        t->next = n;
    }
}

void addEdge(int u, int v) {
    adjMatrix[u][v] = 1;
    adjMatrix[v][u] = 1;
    appendNode(u, v);
    appendNode(v, u);
}

void printMatrix(int V) {
    printf("\nAdjacency Matrix:\n   ");
    for (int i = 0; i < V; i++) printf("%d ", i);
    printf("\n");
    for (int i = 0; i < V; i++) {
        printf("%d: ", i);
        for (int j = 0; j < V; j++)
            printf("%d ", adjMatrix[i][j]);
        printf("\n");
    }
}

void printList(int V) {
    printf("\nAdjacency List:\n");
    for (int i = 0; i < V; i++) {
        printf("%d -> ", i);
        for (struct AdjNode *t = adjList[i]; t != NULL; t = t->next)
            printf("%d -> ", t->dest);
        printf("NULL\n");
    }
}

int main() {
    int V, E, u, v;
    printf("Enter number of vertices (max %d): ", MAX);
    scanf("%d", &V);
    printf("Enter number of edges: ");
    scanf("%d", &E);

    for (int i = 0; i < E; i++) {
        printf("Enter edge %d (u v): ", i + 1);
        scanf("%d %d", &u, &v);
        if (u < 0 || v < 0 || u >= V || v >= V) {
            printf("Invalid edge, try again\n");
            i--;
            continue;
        }
        addEdge(u, v);
    }

    printMatrix(V);
    printList(V);
    return 0;
}

/* ==========================================================================
Practical 14: BFS and DFS with intermediate states
Uses an adjacency matrix; neighbours are explored in increasing vertex order. DFS uses an explicit stack, and a vertex is marked visited when it is popped.

Pseudocode
FUNCTION BFS(start)
    visited[start] <- true; enqueue(start)
    WHILE queue not empty
        u <- dequeue(); add u to order
        FOR v <- 0 TO V-1
            IF adj[u][v] = 1 AND visited[v] = false THEN
                visited[v] <- true; enqueue(v)
        print visited nodes and queue contents
    RETURN order

FUNCTION DFS(start)
    push(start)
    WHILE stack not empty
        u <- pop()
        IF visited[u] = false THEN
            visited[u] <- true; add u to order
            FOR v <- V-1 DOWNTO 0
                IF adj[u][v] = 1 AND visited[v] = false THEN push(v)
        print visited nodes and stack contents
    RETURN order

Algorithm
1. Read the graph (V, E, edges) and the starting vertex.
2. BFS:
   1. Mark the start vertex visited and put it in a queue.
   2. Remove the front vertex u and record it in the visit order.
   3. Mark all unvisited neighbours of u as visited and enqueue them.
   4. Print the visited set and queue content after each step.
   5. Stop when the queue is empty.
3. DFS:
   1. Push the start vertex on a stack.
   2. Pop a vertex u. If it is already visited, skip it.
   3. Otherwise mark it visited, record it, and push its unvisited neighbours (in reverse order so the smallest vertex is popped first).
   4. Print the visited set and stack content after each step.
   5. Stop when the stack is empty.
4. Both functions return (and the program prints) the final visit order.
========================================================================== */
#include <stdio.h>

#define MAX 20

int adj[MAX][MAX];
int V;

void printVisited(int visited[]) {
    printf("{ ");
    for (int i = 0; i < V; i++)
        if (visited[i]) printf("%d ", i);
    printf("}");
}

int bfs(int start, int order[]) {
    int visited[MAX] = {0};
    int queue[MAX], front = 0, rear = -1, cnt = 0;

    visited[start] = 1;
    queue[++rear] = start;

    printf("\n--- BFS from %d ---\n", start);
    printf("Initial    : Visited = "); printVisited(visited);
    printf(" | Queue = [ %d ]\n", start);

    while (front <= rear) {
        int u = queue[front++];
        order[cnt++] = u;
        for (int v = 0; v < V; v++) {
            if (adj[u][v] && !visited[v]) {
                visited[v] = 1;
                queue[++rear] = v;
            }
        }
        printf("Step %-2d  : Dequeued %d | Visited = ", cnt, u);
        printVisited(visited);
        printf(" | Queue = [ ");
        for (int i = front; i <= rear; i++) printf("%d ", queue[i]);
        printf("]\n");
    }
    return cnt;
}

int dfs(int start, int order[]) {
    int visited[MAX] = {0};
    int stack[MAX * MAX], top = -1, cnt = 0;

    stack[++top] = start;

    printf("\n--- DFS from %d ---\n", start);
    printf("Initial    : Visited = "); printVisited(visited);
    printf(" | Stack = [ %d ]\n", start);

    while (top != -1) {
        int u = stack[top--];
        if (!visited[u]) {
            visited[u] = 1;
            order[cnt++] = u;
            for (int v = V - 1; v >= 0; v--)
                if (adj[u][v] && !visited[v])
                    stack[++top] = v;
        }
        printf("Popped %-2d : Visited = ", u);
        printVisited(visited);
        printf(" | Stack (bottom to top) = [ ");
        for (int i = 0; i <= top; i++) printf("%d ", stack[i]);
        printf("]\n");
    }
    return cnt;
}

int main() {
    int E, u, v, start;
    int order[MAX];

    printf("Enter number of vertices (max %d): ", MAX);
    scanf("%d", &V);
    printf("Enter number of edges: ");
    scanf("%d", &E);

    for (int i = 0; i < E; i++) {
        printf("Enter edge %d (u v): ", i + 1);
        scanf("%d %d", &u, &v);
        if (u < 0 || v < 0 || u >= V || v >= V) {
            printf("Invalid edge, try again\n");
            i--;
            continue;
        }
        adj[u][v] = adj[v][u] = 1;
    }
    printf("Enter starting vertex: ");
    scanf("%d", &start);

    int c = bfs(start, order);
    printf("BFS order: ");
    for (int i = 0; i < c; i++) printf("%d ", order[i]);
    printf("\n");

    c = dfs(start, order);
    printf("DFS order: ");
    for (int i = 0; i < c; i++) printf("%d ", order[i]);
    printf("\n");
    return 0;
}

/* ==========================================================================
Practical 15: Hash table with chaining
Hash function: key % size. Each bucket is a linked list; new keys are inserted at the head of the chain.

Pseudocode
STRUCT Node: key, next
table[0..size-1] <- NULL

FUNCTION hash(key): RETURN key MOD size

PROCEDURE insert(key)
    i <- hash(key)
    IF key already present in chain table[i] THEN "duplicate"; RETURN
    new.key <- key; new.next <- table[i]; table[i] <- new

FUNCTION search(key)
    temp <- table[hash(key)]
    WHILE temp != NULL
        IF temp.key = key THEN RETURN found
        temp <- temp.next
    RETURN not found

PROCEDURE delete(key)
    i <- hash(key); curr <- table[i]; prev <- NULL
    WHILE curr != NULL AND curr.key != key
        prev <- curr; curr <- curr.next
    IF curr = NULL THEN "not found"; RETURN
    IF prev = NULL THEN table[i] <- curr.next ELSE prev.next <- curr.next
    free(curr)

Algorithm
1. Create size buckets, each initially an empty linked list.
2. Insert: compute index = key % size. If the key already exists in that chain, do nothing; otherwise add a new node at the head of the chain (this is how collisions are resolved).
3. Search: compute the index and traverse the chain, comparing keys. Report the bucket and position if found.
4. Delete: compute the index and traverse the chain while remembering the previous node. If found, link prev to curr->next (or move the bucket head if the node is first) and free it.
5. Display: print every bucket with its chain.
6. A menu with switch calls the operations.
========================================================================== */
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int key;
    struct Node *next;
};

struct Node **table;
int size;

int hash(int key) {
    return ((key % size) + size) % size;  /* also safe for negative keys */
}

void insert(int key) {
    int i = hash(key);
    for (struct Node *t = table[i]; t != NULL; t = t->next) {
        if (t->key == key) {
            printf("Key %d already exists\n", key);
            return;
        }
    }
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    n->key = key;
    n->next = table[i];
    table[i] = n;
    printf("Inserted %d in bucket %d\n", key, i);
}

void search(int key) {
    int i = hash(key);
    int pos = 1;
    for (struct Node *t = table[i]; t != NULL; t = t->next, pos++) {
        if (t->key == key) {
            printf("Key %d found in bucket %d at position %d of its chain\n", key, i, pos);
            return;
        }
    }
    printf("Key %d not found\n", key);
}

void delete(int key) {
    int i = hash(key);
    struct Node *curr = table[i], *prev = NULL;
    while (curr != NULL && curr->key != key) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == NULL) {
        printf("Key %d not found\n", key);
        return;
    }
    if (prev == NULL)
        table[i] = curr->next;
    else
        prev->next = curr->next;
    free(curr);
    printf("Deleted %d from bucket %d\n", key, i);
}

void display() {
    printf("\nHash Table:\n");
    for (int i = 0; i < size; i++) {
        printf("[%d] -> ", i);
        for (struct Node *t = table[i]; t != NULL; t = t->next)
            printf("%d -> ", t->key);
        printf("NULL\n");
    }
}

int main() {
    int choice, key;

    printf("Enter number of buckets: ");
    scanf("%d", &size);
    if (size <= 0) {
        printf("Size must be positive\n");
        return 1;
    }
    table = (struct Node **)calloc(size, sizeof(struct Node *));

    do {
        printf("\n--- HASH TABLE MENU ---\n");
        printf("1. Insert\n2. Search\n3. Delete\n4. Display\n0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter key: "); scanf("%d", &key);
                insert(key);
                break;
            case 2:
                printf("Enter key: "); scanf("%d", &key);
                search(key);
                break;
            case 3:
                printf("Enter key: "); scanf("%d", &key);
                delete(key);
                break;
            case 4: display(); break;
            case 0: printf("Exiting...\n"); break;
            default: printf("Invalid choice\n");
        }
    } while (choice != 0);
    return 0;
}
