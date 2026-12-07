#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int data[20000], a[20000], t[20000], kedalaman;

void bubbleSort(int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (a[j] > a[j + 1]) { int x = a[j]; a[j] = a[j + 1]; a[j + 1] = x; }
}
