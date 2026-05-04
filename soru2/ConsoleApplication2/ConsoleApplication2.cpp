#include <stdio.h>

// Bir En Büyük Bir En Küçük (Maks-Min) Sıralama Algoritması
void maxMinSort(int arr[], int n) {
    int i, j, hedef_idx, temp;

    // Dizinin son elemanına kadar dönüyoruz
    for (i = 0; i < n - 1; i++) {
        hedef_idx = i;

        // Eğer 'i' çift bir sayıysa (0, 2, 4...), kalan elemanlar içindeki EN BÜYÜĞÜ bul
        if (i % 2 == 0) {
            for (j = i + 1; j < n; j++) {
                if (arr[j] > arr[hedef_idx]) {
                    hedef_idx = j;
                }
            }
        }
        // Eğer 'i' tek bir sayıysa (1, 3, 5...), kalan elemanlar içindeki EN KÜÇÜĞÜ bul
        else {
            for (j = i + 1; j < n; j++) {
                if (arr[j] < arr[hedef_idx]) {
                    hedef_idx = j;
                }
            }
        }

        // Bulunan en büyük veya en küçük elemanı mevcut 'i' pozisyonundaki elemanla yer değiştir
        if (hedef_idx != i) {
            temp = arr[i];
            arr[i] = arr[hedef_idx];
            arr[hedef_idx] = temp;
        }
    }
}

// Diziyi formatlı şekilde yazdırmak için yardımcı fonksiyon
void diziyiYazdir(int arr[], int n) {
    printf("(");
    for (int i = 0; i < n; i++) {
        printf("%d", arr[i]);
        if (i < n - 1) {
            printf(",");
        }
    }
    printf(")\n");
}

int main() {
    // Soruda verilen örnek dizi
    int dizi[] = {1,2,3,10,99 };
    int n = sizeof(dizi) / sizeof(dizi[0]);

    printf("Orijinal Dizi: \n");
    diziyiYazdir(dizi, n);

    // Algoritmayı çağır
    maxMinSort(dizi, n);

    printf("\nSiralama Sonrasi (Maks, Min, Maks, Min...): \n");
    diziyiYazdir(dizi, n);

    return 0;
}