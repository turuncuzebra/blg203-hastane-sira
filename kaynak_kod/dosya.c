#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>
#include "dosya.h"

#define SATIR_UZUNLUK 256
#define YAS_UST 130

/* Metnin tamami sayi mi? Evetse 1 doner. 12abc gibi girdiler ve
 * int araligini asan degerler reddedilir. */
static int sayi_alani(const char *metin, int *hedef) {
    char *son = NULL;
    long long deger;

    if (metin == NULL) {
        return 0;
    }
    while (*metin == ' ' || *metin == '\t') {
        metin++;
    }
    if (*metin == '\0') {
        return 0;
    }
    errno = 0;
    deger = strtoll(metin, &son, 10);
    if (errno == ERANGE || son == metin) {
        return 0;
    }
    while (*son == ' ' || *son == '\t') {
        son++;
    }
    if (*son != '\0') {
        return 0;
    }
    if (deger < INT_MIN || deger > INT_MAX) {
        return 0;
    }
    *hedef = (int)deger;
    return 1;
}

/* Hasta dosyasi bicimi: tc;ad;yas;poliklinik;durum
 * Baslik satiri atlanir. Bozuk veya mukerrer satir atlanir ve sayilir.
 * Dosya bulunamazsa -1 doner, program cokmez. */
int dosya_oku(const char *yol, Hasta **kayitlar, AgacDugum **agac, HashTablo *hash) {
    FILE *dosya = fopen(yol, "r");
    char satir[SATIR_UZUNLUK];
    int sayac = 0;
    int atlanan = 0;
    int ilkSatir = 1;

    if (dosya == NULL) {
        return -1;
    }

    while (fgets(satir, SATIR_UZUNLUK, dosya) != NULL) {
        char *alanlar[5];
        int alanSayisi = 1;
        char *gezen = satir;
        int tc = 0;
        int yas = 0;
        int durum = 0;
        int okunan = 0;
        Hasta *yeni;

        if (strchr(satir, '\n') == NULL && !feof(dosya)) {
            int c;
            while ((c = fgetc(dosya)) != '\n' && c != EOF) {
                /* tampona sigmayan uzun satirin kalanini at */
            }
            atlanan++;
            continue;
        }
        if (ilkSatir && strncmp(satir, "tc;", 3) == 0) {
            ilkSatir = 0;
            continue;
        }
        ilkSatir = 0;
        satir[strcspn(satir, "\r\n")] = '\0';

        /* Alanlar elle ayrilir, bos alan da bir alan sayilir. */
        alanlar[0] = gezen;
        while (*gezen != '\0' && alanSayisi < 5) {
            if (*gezen == ';') {
                *gezen = '\0';
                alanlar[alanSayisi++] = gezen + 1;
            }
            gezen++;
        }
        if (alanSayisi < 5 || strchr(alanlar[4], ';') != NULL) {
            atlanan++;
            continue;
        }
        if (!sayi_alani(alanlar[0], &tc) || tc <= 0) {
            atlanan++;
            continue;
        }
        if (alanlar[1][0] == '\0' || alanlar[3][0] == '\0') {
            atlanan++;
            continue;
        }
        if (alanlar[2][0] != '\0' && !sayi_alani(alanlar[2], &yas)) {
            atlanan++;
            continue;
        }
        if (yas < 0 || yas > YAS_UST) {
            atlanan++;
            continue;
        }
        if (alanlar[4][0] != '\0') {
            if (!sayi_alani(alanlar[4], &okunan) || (okunan != 0 && okunan != 1)) {
                okunan = 0;
            }
            durum = okunan;
        }
        if (hash_ara(hash, tc) != NULL) {
            atlanan++;
            continue;
        }

        yeni = hasta_olustur(tc, alanlar[1], yas, alanlar[3]);
        if (yeni == NULL) {
            atlanan++;
            break;
        }
        yeni->durum = durum;
        if (!hash_ekle(hash, yeni)) {
            free(yeni);
            atlanan++;
            break;
        }
        *kayitlar = kayit_basa_ekle(*kayitlar, yeni);
        *agac = agac_ekle(*agac, yeni);
        sayac++;
    }

    fclose(dosya);
    if (atlanan > 0) {
        printf("Uyari: %d satir gecersiz veya mukerrer oldugu icin atlandi.\n", atlanan);
    }
    return sayac;
}

/* Kayitlari dosyaya yazar. Liste basa ekleme yaptigi icin dugumler
 * ters sirada yazilir, dosya sirasi oturumlar arasinda korunur. */
int dosya_yaz(const char *yol, const Hasta *kayitlar) {
    FILE *dosya = fopen(yol, "w");
    int sayac = kayit_say(kayitlar);
    const Hasta **isaretciler = NULL;
    int yazmaHatasi = 0;
    int i;

    if (dosya == NULL) {
        printf("Dosya yazilamadi: %s\n", yol);
        return -1;
    }
    if (sayac > 0) {
        isaretciler = (const Hasta **)malloc(sizeof(Hasta *) * (size_t)sayac);
        if (isaretciler == NULL) {
            fclose(dosya);
            printf("Bellek yetersiz, dosya yazilamadi.\n");
            return -1;
        }
        i = 0;
        for (const Hasta *gezen = kayitlar; gezen != NULL && i < sayac; gezen = gezen->sonraki) {
            isaretciler[i++] = gezen;
        }
    }

    fprintf(dosya, "tc;ad;yas;poliklinik;durum\n");
    for (i = sayac - 1; i >= 0; i--) {
        fprintf(dosya, "%d;%s;%d;%s;%d\n",
                isaretciler[i]->tc, isaretciler[i]->ad, isaretciler[i]->yas,
                isaretciler[i]->poliklinik, isaretciler[i]->durum);
    }
    free(isaretciler);
    if (ferror(dosya)) {
        yazmaHatasi = 1;
    }
    if (fclose(dosya) != 0) {
        yazmaHatasi = 1;
    }
    if (yazmaHatasi) {
        printf("Dosya yazilamadi: %s\n", yol);
        return -1;
    }
    return sayac;
}

/* Graf dosyasi bicimi: kaynak;hedef;mesafe */
int dosya_graf_oku(const char *yol, Graf *graf) {
    FILE *dosya = fopen(yol, "r");
    char satir[SATIR_UZUNLUK];
    int kenar = 0;
    int atlanan = 0;
    int ilkSatir = 1;

    if (dosya == NULL) {
        return -1;
    }

    while (fgets(satir, SATIR_UZUNLUK, dosya) != NULL) {
        char *ayirici1;
        char *ayirici2;
        int mesafe = 0;
        int a;
        int b;
        int yeniGerek;

        if (strchr(satir, '\n') == NULL && !feof(dosya)) {
            int c;
            while ((c = fgetc(dosya)) != '\n' && c != EOF) {
                /* tampona sigmayan uzun satirin kalanini at */
            }
            atlanan++;
            continue;
        }
        satir[strcspn(satir, "\r\n")] = '\0';
        if (ilkSatir && strncmp(satir, "kaynak;", 7) == 0) {
            ilkSatir = 0;
            continue;
        }
        ilkSatir = 0;

        ayirici1 = strchr(satir, ';');
        if (ayirici1 == NULL) {
            atlanan++;
            continue;
        }
        *ayirici1 = '\0';
        ayirici2 = strchr(ayirici1 + 1, ';');
        if (ayirici2 == NULL) {
            atlanan++;
            continue;
        }
        *ayirici2 = '\0';
        if (!sayi_alani(ayirici2 + 1, &mesafe) || mesafe <= 0) {
            atlanan++;
            continue;
        }
        if (satir[0] == '\0' || ayirici1[1] == '\0' || strcmp(satir, ayirici1 + 1) == 0) {
            atlanan++;
            continue;
        }
        a = graf_dugum_bul(graf, satir);
        b = graf_dugum_bul(graf, ayirici1 + 1);
        yeniGerek = (a == -1) + (b == -1);
        if (graf->dugumSayisi + yeniGerek > GRAF_DUGUM) {
            atlanan++;
            continue;
        }
        if (a == -1) {
            a = graf_dugum_ekle(graf, satir);
        }
        if (b == -1) {
            b = graf_dugum_ekle(graf, ayirici1 + 1);
        }
        if (a == -1 || b == -1) {
            atlanan++;
            continue;
        }
        if (graf_kenar_ekle(graf, a, b, mesafe)) {
            kenar++;
        } else {
            atlanan++;
        }
    }

    fclose(dosya);
    if (atlanan > 0) {
        printf("Uyari: grafta %d satir gecersiz oldugu icin atlandi.\n", atlanan);
    }
    return kenar;
}
