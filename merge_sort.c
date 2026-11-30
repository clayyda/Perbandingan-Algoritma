#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void mergeSort(int data[], int temp[], int kiri, int kanan) {
    if (kiri >= kanan) return;
    int tengah = (kiri + kanan) / 2;
    mergeSort(data, temp, kiri, tengah);
    mergeSort(data, temp, tengah + 1, kanan);

    int i = kiri, j = tengah + 1, k = kiri;
    while (i <= tengah && j <= kanan)
        temp[k++] = (data[i] <= data[j]) ? data[i++] : data[j++];
    while (i <= tengah) temp[k++] = data[i++];
    while (j <= kanan) temp[k++] = data[j++];
    for (k = kiri; k <= kanan; k++) data[k] = temp[k];
}

int main(void) {
    int ukuran[] = {1000, 5000, 10000, 20000};
    printf("Data\tWaktu (ms)\tMemori (KB)\n");

    for (int k = 0; k < 4; k++) {
        int n = ukuran[k];
        int *data = malloc(n * sizeof(int));
        int *temp = malloc(n * sizeof(int)); /* array bantuan */
        if (data == NULL || temp == NULL) return 1;

        srand(42); /* angka acak selalu sama */
        for (int i = 0; i < n; i++) data[i] = rand() % 100000;

        clock_t mulai = clock();
        mergeSort(data, temp, 0, n - 1);
        clock_t selesai = clock();

        double waktu = (selesai - mulai) * 1000.0 / CLOCKS_PER_SEC;
        printf("%d\t%.3f\t\t%.2f\n", n, waktu, 2 * n * sizeof(int) / 1024.0);
        free(data);
        free(temp);
    }
    return 0;
}