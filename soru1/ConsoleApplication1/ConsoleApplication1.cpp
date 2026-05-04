#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Insertion Sort (Araya Ekleme Sıralaması) fonksiyonu
void insertionSort(int arr[], int n) {
    int i, key, j;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

// Selection Sort (Seçmeli Sıralama) fonksiyonu
void selectionSort(int arr[], int n) {
    int i, j, min_idx, temp;
    for (i = 0; i < n - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        // Bulunan en küçük elemanı i. elemanla yer değiştir
        temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

// Diziyi kopyalamak için yardımcı fonksiyon
void copyArray(int src[], int dest[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}

int main() {
    int n = 500;
    int X[500];
    int X_insertion[500];
    int X_selection[500];
    clock_t start, end;
    double cpu_time_used_insertion, cpu_time_used_selection;

    // Rastgele sayı üreticiyi (seed) zaman tabanlı başlat
    srand(time(NULL));

    // Diziyi 0-1000 arası rastgele sayılarla doldur
    for (int i = 0; i < n; i++) {
        X[i] = rand() % 1001;
    }

    // Her iki algoritmanın da aynı karmaşıklıktaki diziyi sıralaması için 
    // ana diziyi çalışma dizilerine kopyala
    copyArray(X, X_insertion, n);
    copyArray(X, X_selection, n);

    // --- Insertion Sort Süre Ölçümü ---
    start = clock();
    insertionSort(X_insertion, n);
    end = clock();
    cpu_time_used_insertion = ((double)(end - start)) / CLOCKS_PER_SEC;

    // --- Selection Sort Süre Ölçümü ---
    start = clock();
    selectionSort(X_selection, n);
    end = clock();
    cpu_time_used_selection = ((double)(end - start)) / CLOCKS_PER_SEC;

    // Sonuçları Ekrana Yazdır
    printf("500 Elemanli Dizi Icin Siralama Sureleri:\n");
    printf("-----------------------------------------\n");
    printf("Insertion Sort Suresi: %f saniye\n", cpu_time_used_insertion);
    printf("Selection Sort Suresi: %f saniye\n", cpu_time_used_selection);

    return 0;
}