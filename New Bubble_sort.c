#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int data[20000], a[20000], t[20000], kedalaman;

void bubbleSort(int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (a[j] > a[j + 1]) { int x = a[j]; a[j] = a[j + 1]; a[j + 1] = x; }
}

void mergeSort(int l, int r) {
    if (l >= r) return;
    int m = (l + r) / 2, i = l, j = m + 1, k = l;
    mergeSort(l, m);
    mergeSort(m + 1, r);
    while (i <= m && j <= r) t[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
    while (i <= m) t[k++] = a[i++];
    while (j <= r) t[k++] = a[j++];
    for (i = l; i <= r; i++) a[i] = t[i];
}

void quickSort(int l, int r, int d) {
    if (d > kedalaman) kedalaman = d;
    int i = l, j = r, p = a[(l + r) / 2];
    while (i <= j) {
        while (a[i] < p) i++;
        while (a[j] > p) j--;
        if (i <= j) { int x = a[i]; a[i++] = a[j]; a[j--] = x; }
    }
    if (l < j) quickSort(l, j, d + 1);
    if (i < r) quickSort(i, r, d + 1);
}

double ukur(int jenis, int n) {
    for (int i = 0; i < n; i++) a[i] = data[i];
    kedalaman = 0;
    clock_t awal = clock();
    if (jenis == 0) bubbleSort(n); else if (jenis == 1) mergeSort(0, n - 1); else quickSort(0, n - 1, 1);
    return (double)(clock() - awal) * 1000 / CLOCKS_PER_SEC;
}

int main() {
    int ukuran[] = {1000, 5000, 10000, 20000};
    srand(42);
    for (int i = 0; i < 20000; i++) data[i] = rand() % 100000;
    printf("Data\tBubble (ms)\tMerge (ms)\tQuick (ms)\tMem Bubble (KB)\tMem Merge (KB)\tMem Quick (KB)\n");
    for (int u = 0; u < 4; u++) {
        int n = ukuran[u];
        double b = ukur(0, n), m = ukur(1, n), q = ukur(2, n);
        printf("%d\t%.3f\t\t%.3f\t\t%.3f\t\t%.2f\t\t%.2f\t\t%.2f\n", n, b, m, q, 0.0, n * sizeof(int) / 1024.0, kedalaman * 40 / 1024.0);
    }
}
