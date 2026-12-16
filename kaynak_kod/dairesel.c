#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dairesel.h"

/* Dairesel listeye ekleme. Isaretci son elemani gosterir,
 * son->sonraki her zaman ilk elemandir. */
Poliklinik *poliklinik_ekle(Poliklinik *son, int kod, const char *ad) {
    Poliklinik *yeni = (Poliklinik *)malloc(sizeof(Poliklinik));

    if (yeni == NULL) {
        printf("Bellek yetersiz, poliklinik eklenemedi.\n");
        return son;
    }
    yeni->kod = kod;
    snprintf(yeni->ad, POLIKLINIK_AD_UZUNLUK, "%s", ad);

    if (son == NULL) {
        yeni->sonraki = yeni;
        return yeni;
    }
    yeni->sonraki = son->sonraki;
    son->sonraki = yeni;
    return yeni;
}

/* Nobetci poliklinik bir sonrakine gecer. Son elemandan sonra basa doner. */
Poliklinik *poliklinik_ilerle(Poliklinik *son) {
    if (son == NULL) {
        return NULL;
    }
    return son->sonraki;
}

void poliklinik_listele(const Poliklinik *son) {
    const Poliklinik *gezen;

    if (son == NULL) {
        printf("Poliklinik listesi bos.\n");
        return;
    }
    printf("---- POLIKLINIK TURU (dairesel) ----\n");
    gezen = son->sonraki;
    do {
        printf("  poliklinik %2d : %s\n", gezen->kod, gezen->ad);
        gezen = gezen->sonraki;
    } while (gezen != son->sonraki);
}

int poliklinik_say(const Poliklinik *son) {
    const Poliklinik *gezen;
    int sayac = 0;

    if (son == NULL) {
        return 0;
    }
    gezen = son->sonraki;
    do {
        sayac++;
        gezen = gezen->sonraki;
    } while (gezen != son->sonraki);
    return sayac;
}

void poliklinik_serbest(Poliklinik *son) {
    Poliklinik *bas;
    Poliklinik *gezen;

    if (son == NULL) {
        return;
    }
    bas = son->sonraki;
    gezen = bas;
    do {
        Poliklinik *sonraki = gezen->sonraki;
        free(gezen);
        gezen = sonraki;
    } while (gezen != bas);
}
