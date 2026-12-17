#include <stdio.h>
#include <stdlib.h>
#include "yigit.h"

/* Yigita ekleme (push). Bagli liste ile kuruldu, ekleme ve cikarma O(1). */
Islem *yigit_ekle(Islem *tepe, IslemTuru tur, const Hasta *h,
                  int onceki_tc, int sira, int *basarili) {
    Islem *yeni;

    if (basarili != NULL) {
        *basarili = 0;
    }
    if (h == NULL) {
        return tepe;
    }
    yeni = (Islem *)malloc(sizeof(Islem));
    if (yeni == NULL) {
        printf("Bellek yetersiz, islem kaydi tutulamadi.\n");
        return tepe;
    }
    yeni->tur = tur;
    yeni->onceki_tc = onceki_tc;
    yeni->sira = sira;
    yeni->yedek = *h;
    yeni->yedek.sonraki = NULL;
    yeni->sonraki = tepe;
    if (basarili != NULL) {
        *basarili = 1;
    }
    return yeni;
}

/* Yigitin tepesindeki kaydi cikarir (pop) ve icerigini cagirana verir. */
Islem *yigit_al(Islem *tepe, Islem *cikan) {
    Islem *yeniTepe;

    if (tepe == NULL) {
        return NULL;
    }
    yeniTepe = tepe->sonraki;
    if (cikan != NULL) {
        *cikan = *tepe;
        cikan->sonraki = NULL;
    }
    free(tepe);
    return yeniTepe;
}

int yigit_bos(const Islem *tepe) {
    return tepe == NULL;
}

void yigit_serbest(Islem *tepe) {
    Islem *gezen = tepe;

    while (gezen != NULL) {
        Islem *sonraki = gezen->sonraki;
        free(gezen);
        gezen = sonraki;
    }
}
