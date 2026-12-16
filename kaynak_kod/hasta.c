#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hasta.h"

/* Metni kopyalar. CSV ayiricisi noktali virgul oldugu icin ad icindeki
 * noktali virguller virgule cevrilir, dosya bicimi bozulmaz. */
static void metin_kopyala(char *hedef, int uzunluk, const char *kaynak) {
    int i = 0;

    if (kaynak == NULL) {
        hedef[0] = '\0';
        return;
    }
    while (kaynak[i] != '\0' && i < uzunluk - 1) {
        hedef[i] = (kaynak[i] == ';') ? ',' : kaynak[i];
        i++;
    }
    hedef[i] = '\0';
}

Hasta *hasta_olustur(int tc, const char *ad, int yas, const char *poliklinik) {
    Hasta *yeni = (Hasta *)malloc(sizeof(Hasta));

    if (yeni == NULL) {
        return NULL;
    }
    yeni->tc = tc;
    metin_kopyala(yeni->ad, AD_UZUNLUK, ad);
    yeni->yas = yas;
    metin_kopyala(yeni->poliklinik, POLIKLINIK_UZUNLUK, poliklinik);
    yeni->durum = 0;
    yeni->sonraki = NULL;
    return yeni;
}

/* Basa ekleme: O(1) */
Hasta *kayit_basa_ekle(Hasta *bas, Hasta *yeni) {
    if (yeni == NULL) {
        return bas;
    }
    yeni->sonraki = bas;
    return yeni;
}

/* Sona ekleme: O(n), listenin sonuna yurur */
Hasta *kayit_sona_ekle(Hasta *bas, Hasta *yeni) {
    Hasta *gezen = bas;

    if (yeni == NULL) {
        return bas;
    }
    yeni->sonraki = NULL;
    if (bas == NULL) {
        return yeni;
    }
    while (gezen->sonraki != NULL) {
        gezen = gezen->sonraki;
    }
    gezen->sonraki = yeni;
    return bas;
}

/* Araya ekleme: onceki_tc numarali dugumun hemen arkasina ekler. O(n) */
Hasta *kayit_araya_ekle(Hasta *bas, int onceki_tc, Hasta *yeni, int *eklendi) {
    Hasta *gezen = bas;

    if (eklendi != NULL) {
        *eklendi = 0;
    }
    if (yeni == NULL) {
        return bas;
    }
    while (gezen != NULL && gezen->tc != onceki_tc) {
        gezen = gezen->sonraki;
    }
    if (gezen == NULL) {
        return bas;
    }
    yeni->sonraki = gezen->sonraki;
    gezen->sonraki = yeni;
    if (eklendi != NULL) {
        *eklendi = 1;
    }
    return bas;
}

/* Numarasi verilen kaydi listeden cikarir. Dugumun icerigi cagirana
 * kopyalanir (geri alma yigiti icin), dugum serbest birakilir. */
Hasta *kayit_sil(Hasta *bas, int tc, Hasta *silinen) {
    Hasta *gezen = bas;
    Hasta *onceki = NULL;

    while (gezen != NULL && gezen->tc != tc) {
        onceki = gezen;
        gezen = gezen->sonraki;
    }
    if (gezen == NULL) {
        return bas;
    }
    if (silinen != NULL) {
        *silinen = *gezen;
        silinen->sonraki = NULL;
    }
    if (onceki == NULL) {
        bas = gezen->sonraki;
    } else {
        onceki->sonraki = gezen->sonraki;
    }
    free(gezen);
    return bas;
}

/* Dogrusal arama: en kotu durumda O(n). */
Hasta *kayit_ara(Hasta *bas, int tc) {
    Hasta *gezen = bas;

    while (gezen != NULL) {
        if (gezen->tc == tc) {
            return gezen;
        }
        gezen = gezen->sonraki;
    }
    return NULL;
}

void hasta_yazdir(const Hasta *h) {
    printf("%5d | %-28s | %3d yas | %-22s | %s\n",
           h->tc, h->ad, h->yas, h->poliklinik,
           h->durum ? "muayenede" : "bekliyor");
}

void kayit_listele(const Hasta *bas) {
    const Hasta *gezen = bas;
    int sayac = 0;

    printf("---- HASTA KAYIT DEFTERI (bagli liste sirasi) ----\n");
    while (gezen != NULL) {
        hasta_yazdir(gezen);
        gezen = gezen->sonraki;
        sayac++;
    }
    printf("Toplam kayit: %d\n", sayac);
}

int kayit_say(const Hasta *bas) {
    int sayac = 0;
    const Hasta *gezen = bas;

    while (gezen != NULL) {
        sayac++;
        gezen = gezen->sonraki;
    }
    return sayac;
}

/* Program kapanirken butun dugumleri serbest birakir. */
void kayit_serbest(Hasta *bas) {
    Hasta *gezen = bas;

    while (gezen != NULL) {
        Hasta *sonraki = gezen->sonraki;
        free(gezen);
        gezen = sonraki;
    }
}
