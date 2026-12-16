#ifndef HASTA_H
#define HASTA_H

#define AD_UZUNLUK 64
#define POLIKLINIK_UZUNLUK 48

/* Hasta kaydi. Tek yonlu bagli listenin dugumu, diger yapilar ayni kayda isaret eder. */
typedef struct Hasta {
    int tc;
    char ad[AD_UZUNLUK];
    int yas;
    char poliklinik[POLIKLINIK_UZUNLUK];
    int durum;                  /* 0 bekliyor, 1 muayenede */
    struct Hasta *sonraki;
} Hasta;

/* Yeni dugum ayirir. Alanlar dogruysa dugum, bellek yoksa NULL doner. */
Hasta *hasta_olustur(int tc, const char *ad, int yas, const char *poliklinik);

/* Bagli liste islemleri */
Hasta *kayit_basa_ekle(Hasta *bas, Hasta *yeni);
Hasta *kayit_sona_ekle(Hasta *bas, Hasta *yeni);
Hasta *kayit_araya_ekle(Hasta *bas, int onceki_tc, Hasta *yeni, int *eklendi);
Hasta *kayit_sil(Hasta *bas, int tc, Hasta *silinen);
Hasta *kayit_ara(Hasta *bas, int tc);
void   kayit_listele(const Hasta *bas);
int    kayit_say(const Hasta *bas);
void   kayit_serbest(Hasta *bas);
void   hasta_yazdir(const Hasta *h);

#endif
