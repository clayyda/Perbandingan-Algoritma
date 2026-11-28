#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void quickSort(int data[], int kiri, int kanan) {
    if (kiri >= kanan) return;
    int pivot = data[(kiri + kanan) / 2];
    int i = kiri, j = kanan;

    while (i <= j) {
        while (data[i] < pivot) i++;
        while (data[j] > pivot) j--;
        if (i <= j) {
            int temp = data[i];
            data[i++] = data[j];
            data[j--] = temp;
        }
    }
    quickSort(data, kiri, j);
    quickSort(data, i, kanan);
}

int main(void) {
    int ukuran[] = {1000, 5000, 10000, 20000};
    printf("Data\tWaktu (ms)\tMemori (KB)\n");

    for (int k = 0; k < 4; k++) {
        int n = ukuran[k];
        int *data = malloc(n * sizeof(int));
        if (data == NULL) return 1;

        srand(42); /* angka acak selalu sama */
        for (int i = 0; i < n; i++) data[i] = rand() % 100000;

        clock_t mulai = clock();
        quickSort(data, 0, n - 1);
        clock_t selesai = clock();

        double waktu = (selesai - mulai) * 1000.0 / CLOCKS_PER_SEC;
        printf("%d\t%.3f\t\t%.2f\n", n, waktu, n * sizeof(int) / 1024.0);
        free(data);
    }
    return 0;
}