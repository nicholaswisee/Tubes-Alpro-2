#ifndef FEED_H
#define FEED_H

// Menampilkan Feed dengan state (NEW/LATEST) dan jumlah (limit)
void ShowFeed(const char state[], const char limit[]);

// Heapify Max - untuk build max heap
void HeapifyMax(Post* arrPost[], unsigned long arrTime[], int n, int i);

// Heapify Min - untuk build min heap
void HeapifyMin(Post* arrPost[], unsigned long arrTime[], int n, int i);

// Build max heap
void BuildMaxHeap(Post* arrPost[], unsigned long arrTime[], int n);

// Build min heap
void BuildMinHeap(Post* arrPost[], unsigned long arrTime[], int n);

// Heap sort ascending
void HeapSortAsc(Post* arrPost[], unsigned long arrTime[], int n);

// Heap sort descending
void HeapSortDsc(Post* arrPost[], unsigned long arrTime[], int n);

#endif
