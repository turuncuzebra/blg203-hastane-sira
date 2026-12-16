#ifndef GRAF_H
#define GRAF_H

#define GRAF_DUGUM 10
#define GRAF_AD_UZUNLUK 48

/* Komsuluk listesi dugumu: hedef poliklinik ve aradaki mesafe (metre). */
typedef struct GrafKenar {
    int hedef;
    int agirlik;
    struct GrafKenar *sonraki;
} GrafKenar;

/* Poliklinik sevk agi. Yonsuz graf, komsuluk listesi ile tutulur. */
typedef struct Graf {
    char adlar[GRAF_DUGUM][GRAF_AD_UZUNLUK];
    int dugumSayisi;
    GrafKenar *komsu[GRAF_DUGUM];
} Graf;

void graf_baslat(Graf *g);
int  graf_dugum_ekle(Graf *g, const char *ad);
int  graf_dugum_bul(const Graf *g, const char *ad);
int  graf_kenar_ekle(Graf *g, int kaynak, int hedef, int agirlik);
void graf_bfs(const Graf *g, int baslangic);
void graf_dfs(const Graf *g, int baslangic);
void graf_en_kisa_yol(const Graf *g, int kaynak, int hedef);
void graf_serbest(Graf *g);

#endif
