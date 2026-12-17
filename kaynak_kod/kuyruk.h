#ifndef KUYRUK_H
#define KUYRUK_H

#define BEKLEYEN_AD_UZUNLUK 64

/* Sirada bekleyen hasta. Kuyruk dugumu. */
typedef struct Bekleyen {
    int tc;
    char ad[BEKLEYEN_AD_UZUNLUK];
    struct Bekleyen *sonraki;
} Bekleyen;

/* Kuyruk: on/arka isaretcili; cikarma O(1), ekleme mukerrer kontroluyle O(n). */
typedef struct Kuyruk {
    Bekleyen *on;
    Bekleyen *arka;
    int adet;
} Kuyruk;

void kuyruk_baslat(Kuyruk *k);
int  kuyruk_ekle(Kuyruk *k, int tc, const char *ad);
int  kuyruk_ekle_sirali(Kuyruk *k, int tc, const char *ad, int sira);
int  kuyruk_iceriyor(const Kuyruk *k, int tc);
int  kuyruk_sirasi(const Kuyruk *k, int tc);
int  kuyruk_sil(Kuyruk *k, int tc);
int  kuyruk_cikar(Kuyruk *k, int *tc, char *ad);
void kuyruk_listele(const Kuyruk *k);
void kuyruk_serbest(Kuyruk *k);

#endif
