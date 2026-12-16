#include <stdio.h>
#include <stdlib.h>
#include "hash.h"

/* Basit bolme (mod) hash fonksiyonu. Anahtar hasta numarasidir. */
static unsigned int hash_degeri(int tc) {
    return (unsigned int)tc % HASH_BOYUT;
}

void hash_baslat(HashTablo *h) {
    int i;

    for (i = 0; i < HASH_BOYUT; i++) {
        h->kovalar[i] = NULL;
    }
    h->elemanSayisi = 0;
}

/* Ekleme: kovanin basina O(1). Ayni numara varsa eklenmez, 0 doner. */
int hash_ekle(HashTablo *h, Hasta *hasta) {
    unsigned int kova;
    HashDugum *gezen;
    HashDugum *yeni;

    if (hasta == NULL) {
        return 0;
    }
    kova = hash_degeri(hasta->tc);
    for (gezen = h->kovalar[kova]; gezen != NULL; gezen = gezen->sonraki) {
        if (gezen->tc == hasta->tc) {
            return 0;
        }
    }
    yeni = (HashDugum *)malloc(sizeof(HashDugum));
    if (yeni == NULL) {
        printf("Bellek yetersiz, hash dugumu acilamadi.\n");
        return 0;
    }
    yeni->tc = hasta->tc;
    yeni->hasta = hasta;
    yeni->sonraki = h->kovalar[kova];
    h->kovalar[kova] = yeni;
    h->elemanSayisi++;
    return 1;
}

/* Arama: once kova bulunur, sonra zincir yurulur. Ortalama O(1). */
Hasta *hash_ara(const HashTablo *h, int tc) {
    const HashDugum *gezen = h->kovalar[hash_degeri(tc)];

    while (gezen != NULL) {
        if (gezen->tc == tc) {
            return gezen->hasta;
        }
        gezen = gezen->sonraki;
    }
    return NULL;
}

/* Silme: dugum zincirden cikarilir ve serbest birakilir. */
int hash_sil(HashTablo *h, int tc) {
    unsigned int kova = hash_degeri(tc);
    HashDugum *gezen = h->kovalar[kova];
    HashDugum *onceki = NULL;

    while (gezen != NULL && gezen->tc != tc) {
        onceki = gezen;
        gezen = gezen->sonraki;
    }
    if (gezen == NULL) {
        return 0;
    }
    if (onceki == NULL) {
        h->kovalar[kova] = gezen->sonraki;
    } else {
        onceki->sonraki = gezen->sonraki;
    }
    free(gezen);
    h->elemanSayisi--;
    return 1;
}

/* Rapor ve demo icin tablo doluluk bilgisi. */
void hash_istatistik(const HashTablo *h) {
    int dolu = 0;
    int enUzun = 0;
    int i;

    for (i = 0; i < HASH_BOYUT; i++) {
        int uzunluk = 0;
        const HashDugum *gezen = h->kovalar[i];
        while (gezen != NULL) {
            uzunluk++;
            gezen = gezen->sonraki;
        }
        if (uzunluk > 0) {
            dolu++;
        }
        if (uzunluk > enUzun) {
            enUzun = uzunluk;
        }
    }
    printf("---- HASH TABLOSU ----\n");
    printf("Kova sayisi    : %d\n", HASH_BOYUT);
    printf("Kayit sayisi   : %d\n", h->elemanSayisi);
    printf("Dolu kova      : %d\n", dolu);
    printf("En uzun zincir : %d\n", enUzun);
    printf("Yuk faktoru    : %.2f\n", (double)h->elemanSayisi / HASH_BOYUT);
}

/* Butun kova dugumlerini serbest birakir. Hasta kayitlarina dokunmaz. */
void hash_serbest(HashTablo *h) {
    int i;

    for (i = 0; i < HASH_BOYUT; i++) {
        HashDugum *gezen = h->kovalar[i];
        while (gezen != NULL) {
            HashDugum *sonraki = gezen->sonraki;
            free(gezen);
            gezen = sonraki;
        }
        h->kovalar[i] = NULL;
    }
    h->elemanSayisi = 0;
}
