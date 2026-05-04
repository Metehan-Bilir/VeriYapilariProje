#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// İngilizce alfabe boyutu
#define ALFABE_BOYUTU 26

// Trie Düğümü Yapısı
struct TrieNode {
    struct TrieNode* cocuklar[ALFABE_BOYUTU];
    bool kelimeSonu;
};

// Yeni bir Trie düğümü oluşturan yardımcı fonksiyon
struct TrieNode* yeniDugum(void) {
    struct TrieNode* pNode = NULL;
    pNode = (struct TrieNode*)malloc(sizeof(struct TrieNode));

    if (pNode) {
        pNode->kelimeSonu = false;
        // Tüm çocuk işaretçilerini NULL olarak ilklendiriyoruz
        for (int i = 0; i < ALFABE_BOYUTU; i++) {
            pNode->cocuklar[i] = NULL;
        }
    }
    return pNode;
}

// Trie ağacına kelime ekleme fonksiyonu
void ekle(struct TrieNode* kok, const char* kelime) {
    struct TrieNode* gecici = kok;
    int uzunluk = strlen(kelime);

    for (int i = 0; i < uzunluk; i++) {
        // 'a' harfinin ASCII değerini çıkararak 0-25 arası bir indeks buluyoruz
        int indeks = kelime[i] - 'a';

        // Eğer bu harf için henüz bir düğüm yoksa yeni oluştur
        if (!gecici->cocuklar[indeks]) {
            gecici->cocuklar[indeks] = yeniDugum();
        }

        // Bir alt seviyedeki düğüme geç
        gecici = gecici->cocuklar[indeks];
    }

    // Döngü bittiğinde son harfin bulunduğu düğümdeyiz, kelime bitişini işaretle
    gecici->kelimeSonu = true;
}

// Trie ağacında kelime arama fonksiyonu
bool ara(struct TrieNode* kok, const char* kelime) {
    struct TrieNode* gecici = kok;
    int uzunluk = strlen(kelime);

    for (int i = 0; i < uzunluk; i++) {
        int indeks = kelime[i] - 'a';

        // Eğer harfe karşılık gelen bir düğüm yoksa kelime Trie'de yoktur
        if (!gecici->cocuklar[indeks]) {
            return false;
        }

        // Varsa alt düğüme geçip ilerle
        gecici = gecici->cocuklar[indeks];
    }

    // Kelimenin tüm harfleri eşleşti. 
    // Bulunduğumuz düğüm boş değilse ve kelimenin sonuysa true döner.
    return (gecici != NULL && gecici->kelimeSonu);
}

int main() {
    // Sözlükteki örnek kelimelerimiz
    char sozluk[][8] = { "araba", "ara", "armut", "kedi", "kelime" };
    int n = sizeof(sozluk) / sizeof(sozluk[0]);

    // Kök düğümü oluştur (Boş başlangıç noktası)
    struct TrieNode* kok = yeniDugum();

    // Sözlükteki tüm kelimeleri Trie yapısına ekliyoruz
    for (int i = 0; i < n; i++) {
        ekle(kok, sozluk[i]);
    }

    // Arama Testleri
    printf("--- Trie Uzerinde Arama Sonuclari ---\n");

    printf("'ara' kelimesi   : %s\n", ara(kok, "ara") ? "Bulundu" : "Bulunamadi");
    printf("'araba' kelimesi : %s\n", ara(kok, "araba") ? "Bulundu" : "Bulunamadi");
    printf("'arm' kelimesi   : %s\n", ara(kok, "arm") ? "Bulundu" : "Bulunamadi"); // Sadece önek, kelime değil
    printf("'kedi' kelimesi  : %s\n", ara(kok, "kedi") ? "Bulundu" : "Bulunamadi");
    printf("'kopek' kelimesi : %s\n", ara(kok, "kopek") ? "Bulundu" : "Bulunamadi"); // Hiç eklenmedi

    return 0;
}