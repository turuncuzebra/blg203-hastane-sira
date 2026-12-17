#include <stdlib.h>
#include <string.h>
#include "trie.h"

/* Cocuk-kardes gosterimi: her dugum ilk cocuguna ve sonraki kardesine isaret eder. */
typedef struct TrieDugum {
    char harf;
    int adet;                   /* bu addan kac hasta var */
    struct TrieDugum *cocuk;
    struct TrieDugum *kardes;
} TrieDugum;

/* ASCII harfleri kucuk harfe cevirir; hasta adlari ASCII tutulur. */
static char kucult(char c) {
    if (c >= 'A' && c <= 'Z') {
        return (char)(c + ('a' - 'A'));
    }
    return c;
}

static TrieDugum *dugum_olustur(char harf) {
    TrieDugum *yeni = (TrieDugum *)calloc(1, sizeof(TrieDugum));

    if (yeni != NULL) {
        yeni->harf = harf;
    }
    return yeni;
}

TrieDugum *trie_kur(const Hasta *bas) {
    TrieDugum *kok = dugum_olustur('\0');
    const Hasta *gezen;

    if (kok == NULL) {
        return NULL;
    }
    for (gezen = bas; gezen != NULL; gezen = gezen->sonraki) {
        if (!trie_ekle(kok, gezen->ad)) {
            trie_serbest(kok);
            return NULL;
        }
    }
    return kok;
}

int trie_ekle(TrieDugum *kok, const char *kelime) {
    const char *p;
    TrieDugum *gezen = kok;

    if (kok == NULL || kelime == NULL || kelime[0] == '\0') {
        return 0;
    }
    for (p = kelime; *p != '\0'; p++) {
        char harf = kucult(*p);
        TrieDugum *onceki = NULL;
        TrieDugum *dugum = gezen->cocuk;

        while (dugum != NULL && dugum->harf != harf) {
            onceki = dugum;
            dugum = dugum->kardes;
        }
        if (dugum == NULL) {
            dugum = dugum_olustur(harf);
            if (dugum == NULL) {
                return 0;
            }
            if (onceki == NULL) {
                gezen->cocuk = dugum;
            } else {
                onceki->kardes = dugum;
            }
        }
        gezen = dugum;
    }
    gezen->adet++;
    return 1;
}

/* Onek dugumunun altindaki adlari derinlik-once dolasir. */
static void alt_topla(const TrieDugum *dugum, char *tampon, int uzunluk,
                      char adlar[][AD_UZUNLUK], int enFazla, int *yazilan,
                      int *toplam) {
    const TrieDugum *cocuk;

    if (dugum->adet > 0) {
        if (toplam != NULL) { *toplam += dugum->adet; }
        if (*yazilan < enFazla) {
            tampon[uzunluk] = '\0';
            strncpy(adlar[*yazilan], tampon, AD_UZUNLUK - 1);
            adlar[*yazilan][AD_UZUNLUK - 1] = '\0';
            (*yazilan)++;
        }
    }
    for (cocuk = dugum->cocuk; cocuk != NULL; cocuk = cocuk->kardes) {
        if (uzunluk + 1 < AD_UZUNLUK) {
            tampon[uzunluk] = cocuk->harf;
            alt_topla(cocuk, tampon, uzunluk + 1, adlar, enFazla, yazilan, toplam);
        }
    }
}

int trie_onek_ara(const TrieDugum *kok, const char *onek,
                  char adlar[][AD_UZUNLUK], int enFazla, int *toplam) {
    char tampon[AD_UZUNLUK];
    const TrieDugum *gezen = kok;
    const char *p;
    int uzunluk = 0;
    int yazilan = 0;

    if (toplam != NULL) {
        *toplam = 0;
    }
    if (kok == NULL || onek == NULL || onek[0] == '\0') {
        return 0;
    }
    for (p = onek; *p != '\0'; p++) {
        char harf = kucult(*p);
        const TrieDugum *cocuk = gezen->cocuk;

        while (cocuk != NULL && cocuk->harf != harf) {
            cocuk = cocuk->kardes;
        }
        if (cocuk == NULL || uzunluk + 1 >= AD_UZUNLUK) {
            return 0;
        }
        tampon[uzunluk++] = harf;
        gezen = cocuk;
    }
    alt_topla(gezen, tampon, uzunluk, adlar, enFazla, &yazilan, toplam);
    return yazilan;
}

static int dugum_say_alt(const TrieDugum *kok) {
    const TrieDugum *gezen;
    int sayi = 1;

    if (kok == NULL) {
        return 0;
    }
    for (gezen = kok->cocuk; gezen != NULL; gezen = gezen->kardes) {
        sayi += dugum_say_alt(gezen);
    }
    return sayi;
}

int trie_dugum_say(const TrieDugum *kok) {
    return dugum_say_alt(kok);
}

void trie_serbest(TrieDugum *kok) {
    TrieDugum *gezen;

    if (kok == NULL) {
        return;
    }
    gezen = kok->cocuk;
    while (gezen != NULL) {
        TrieDugum *sonraki = gezen->kardes;
        trie_serbest(gezen);
        gezen = sonraki;
    }
    free(kok);
}
