#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void bubbleSort(int data[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int adaTukar = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            if (data[j] > data[j + 1]) {
                int temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
                adaTukar = 1;
            }
        }
        if (!adaTukar) break; /* sudah urut */
    }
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
        bubbleSort(data, n);
        clock_t selesai = clock();

        double waktu = (selesai - mulai) * 1000.0 / CLOCKS_PER_SEC;
        printf("%d\t%.3f\t\t%.2f\n", n, waktu, n * sizeof(int) / 1024.0);
        free(data);
    }
    return 0;
}
