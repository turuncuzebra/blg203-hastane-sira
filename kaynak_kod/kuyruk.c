#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "kuyruk.h"

void kuyruk_baslat(Kuyruk *k) {
    k->on = NULL;
    k->arka = NULL;
    k->adet = 0;
}

/* Yeni kuyruk dugumu ayirir. */
static Bekleyen *dugum_olustur(int tc, const char *ad) {
    Bekleyen *yeni = (Bekleyen *)malloc(sizeof(Bekleyen));

    if (yeni == NULL) {
        printf("Bellek yetersiz, hasta siraya eklenemedi.\n");
        return NULL;
    }
    yeni->tc = tc;
    snprintf(yeni->ad, BEKLEYEN_AD_UZUNLUK, "%s", ad);
    yeni->sonraki = NULL;
    return yeni;
}

/* Numarasi verilen hasta kuyrukta bekliyor mu? */
int kuyruk_iceriyor(const Kuyruk *k, int tc) {
    const Bekleyen *gezen = k->on;

    while (gezen != NULL) {
        if (gezen->tc == tc) {
            return 1;
        }
        gezen = gezen->sonraki;
    }
    return 0;
}

/* Hastanin kuyruktaki sirasini (1'den baslar) dondurur, yoksa 0. */
int kuyruk_sirasi(const Kuyruk *k, int tc) {
    const Bekleyen *gezen = k->on;
    int sira = 1;

    while (gezen != NULL) {
        if (gezen->tc == tc) {
            return sira;
        }
        gezen = gezen->sonraki;
        sira++;
    }
    return 0;
}

/* Kuyrugun sonuna ekleme (FIFO). Ayni numara ikinci kez eklenmez. */
int kuyruk_ekle(Kuyruk *k, int tc, const char *ad) {
    Bekleyen *yeni;

    if (kuyruk_iceriyor(k, tc)) {
        return 0;
    }
    yeni = dugum_olustur(tc, ad);
    if (yeni == NULL) {
        return 0;
    }
    if (k->arka == NULL) {
        k->on = yeni;
        k->arka = yeni;
    } else {
        k->arka->sonraki = yeni;
        k->arka = yeni;
    }
    k->adet++;
    return 1;
}

/* Silme geri alinirken hastayi kuyruktaki eski sirasina koyar.
 * Sira gecersizse veya kuyruk kisaldiysa sona ekler. */
int kuyruk_ekle_sirali(Kuyruk *k, int tc, const char *ad, int sira) {
    Bekleyen *yeni;
    Bekleyen *onceki;
    int i;

    if (kuyruk_iceriyor(k, tc)) {
        return 0;
    }
    yeni = dugum_olustur(tc, ad);
    if (yeni == NULL) {
        return 0;
    }
    if (k->on == NULL || sira < 1 || sira > k->adet) {
        if (k->arka == NULL) {
            k->on = yeni;
            k->arka = yeni;
        } else {
            k->arka->sonraki = yeni;
            k->arka = yeni;
        }
        k->adet++;
        return 1;
    }
    if (sira == 1) {
        yeni->sonraki = k->on;
        k->on = yeni;
        k->adet++;
        return 1;
    }
    onceki = k->on;
    for (i = 1; i < sira - 1; i++) {
        onceki = onceki->sonraki;
    }
    yeni->sonraki = onceki->sonraki;
    onceki->sonraki = yeni;
    if (k->arka == onceki) {
        k->arka = yeni;
    }
    k->adet++;
    return 1;
}

/* Siradan cikarma. Kaydi silinen hasta kuyrukta kalmasin diye kullanilir. */
int kuyruk_sil(Kuyruk *k, int tc) {
    Bekleyen *gezen = k->on;
    Bekleyen *onceki = NULL;

    while (gezen != NULL && gezen->tc != tc) {
        onceki = gezen;
        gezen = gezen->sonraki;
    }
    if (gezen == NULL) {
        return 0;
    }
    if (onceki == NULL) {
        k->on = gezen->sonraki;
    } else {
        onceki->sonraki = gezen->sonraki;
    }
    if (k->arka == gezen) {
        k->arka = onceki;
    }
    free(gezen);
    k->adet--;
    return 1;
}

/* Kuyrugun basindan cikarma. Bos kuyrukta 0 doner. */
int kuyruk_cikar(Kuyruk *k, int *tc, char *ad) {
    Bekleyen *cikan;

    if (k->on == NULL) {
        return 0;
    }
    cikan = k->on;
    *tc = cikan->tc;
    if (ad != NULL) {
        snprintf(ad, BEKLEYEN_AD_UZUNLUK, "%s", cikan->ad);
    }
    k->on = cikan->sonraki;
    if (k->on == NULL) {
        k->arka = NULL;
    }
    free(cikan);
    k->adet--;
    return 1;
}

void kuyruk_listele(const Kuyruk *k) {
    const Bekleyen *gezen = k->on;
    int sira = 1;

    printf("---- MUAYENE SIRASI (%d hasta) ----\n", k->adet);
    if (gezen == NULL) {
        printf("Sirada bekleyen hasta yok.\n");
        return;
    }
    while (gezen != NULL) {
        printf("%2d. sirada | %5d | %s\n", sira, gezen->tc, gezen->ad);
        gezen = gezen->sonraki;
        sira++;
    }
}

void kuyruk_serbest(Kuyruk *k) {
    Bekleyen *gezen = k->on;

    while (gezen != NULL) {
        Bekleyen *sonraki = gezen->sonraki;
        free(gezen);
        gezen = sonraki;
    }
    k->on = NULL;
    k->arka = NULL;
    k->adet = 0;
}
