#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graf.h"

void graf_baslat(Graf *g) {
    int i;

    g->dugumSayisi = 0;
    for (i = 0; i < GRAF_DUGUM; i++) {
        g->adlar[i][0] = '\0';
        g->komsu[i] = NULL;
    }
}

/* Yeni poliklinik dugumu ekler, indistir. Yer yoksa -1. */
int graf_dugum_ekle(Graf *g, const char *ad) {
    int mevcut;

    if (g == NULL || ad == NULL || ad[0] == '\0') {
        return -1;
    }
    mevcut = graf_dugum_bul(g, ad);
    if (mevcut != -1) {
        return mevcut;
    }
    if (g->dugumSayisi >= GRAF_DUGUM) {
        return -1;
    }
    snprintf(g->adlar[g->dugumSayisi], GRAF_AD_UZUNLUK, "%s", ad);
    g->komsu[g->dugumSayisi] = NULL;
    g->dugumSayisi++;
    return g->dugumSayisi - 1;
}

/* Poliklinik adindan indistir. Bulunamazsa -1. */
int graf_dugum_bul(const Graf *g, const char *ad) {
    int i;

    for (i = 0; i < g->dugumSayisi; i++) {
        if (strcmp(g->adlar[i], ad) == 0) {
            return i;
        }
    }
    return -1;
}

static GrafKenar *kenar_olustur(int hedef, int agirlik) {
    GrafKenar *yeni = (GrafKenar *)malloc(sizeof(GrafKenar));

    if (yeni == NULL) {
        return NULL;
    }
    yeni->hedef = hedef;
    yeni->agirlik = agirlik;
    yeni->sonraki = NULL;
    return yeni;
}

/* Yonsuz kenar: iki yone de komsuluk dugumu eklenir. */
int graf_kenar_ekle(Graf *g, int kaynak, int hedef, int agirlik) {
    GrafKenar *gidis;
    GrafKenar *donus;

    if (g == NULL || kaynak < 0 || hedef < 0 || kaynak >= g->dugumSayisi ||
        hedef >= g->dugumSayisi || agirlik <= 0) {
        return 0;
    }
    gidis = kenar_olustur(hedef, agirlik);
    donus = kenar_olustur(kaynak, agirlik);
    if (gidis == NULL || donus == NULL) {
        free(gidis);
        free(donus);
        return 0;
    }
    gidis->sonraki = g->komsu[kaynak];
    g->komsu[kaynak] = gidis;
    donus->sonraki = g->komsu[hedef];
    g->komsu[hedef] = donus;
    return 1;
}

/* Genislik oncelikli dolasma (BFS). Kuyruk dizi ile tutulur. */
void graf_bfs(const Graf *g, int baslangic) {
    int ziyaret[GRAF_DUGUM];
    int kuyruk[GRAF_DUGUM];
    int on = 0;
    int arka = 0;
    int i;

    for (i = 0; i < GRAF_DUGUM; i++) {
        ziyaret[i] = 0;
    }
    ziyaret[baslangic] = 1;
    kuyruk[arka++] = baslangic;
    printf("BFS sirasi: ");
    while (on < arka) {
        int u = kuyruk[on++];
        const GrafKenar *k;
        printf("%s", g->adlar[u]);
        for (k = g->komsu[u]; k != NULL; k = k->sonraki) {
            if (!ziyaret[k->hedef]) {
                ziyaret[k->hedef] = 1;
                kuyruk[arka++] = k->hedef;
            }
        }
        if (on < arka) {
            printf(" -> ");
        }
    }
    printf("\n");
}

/* Derinlik oncelikli dolasma (DFS), ozyinelemeli. */
static void dfs_ziyaret(const Graf *g, int u, int *ziyaret, int *ilk) {
    const GrafKenar *k;

    ziyaret[u] = 1;
    if (!*ilk) {
        printf(" -> ");
    }
    printf("%s", g->adlar[u]);
    *ilk = 0;
    for (k = g->komsu[u]; k != NULL; k = k->sonraki) {
        if (!ziyaret[k->hedef]) {
            dfs_ziyaret(g, k->hedef, ziyaret, ilk);
        }
    }
}

void graf_dfs(const Graf *g, int baslangic) {
    int ziyaret[GRAF_DUGUM];
    int ilk = 1;
    int i;

    for (i = 0; i < GRAF_DUGUM; i++) {
        ziyaret[i] = 0;
    }
    printf("DFS sirasi: ");
    dfs_ziyaret(g, baslangic, ziyaret, &ilk);
    printf("\n");
}

/* Dijkstra en kisa yol. Agirliklar pozitif; dugum sayisi az oldugu icin
 * en kucuk mesafeli dugum dogrusal taranir: O(V^2). */
void graf_en_kisa_yol(const Graf *g, int kaynak, int hedef) {
    const int sonsuz = 1000000000;
    int mesafe[GRAF_DUGUM];
    int onceki[GRAF_DUGUM];
    int ziyaret[GRAF_DUGUM];
    int yol[GRAF_DUGUM];
    int i;
    int adim = 0;

    for (i = 0; i < g->dugumSayisi; i++) {
        mesafe[i] = sonsuz;
        onceki[i] = -1;
        ziyaret[i] = 0;
    }
    mesafe[kaynak] = 0;

    for (i = 0; i < g->dugumSayisi; i++) {
        int u = -1;
        int enKucuk = sonsuz;
        int j;
        const GrafKenar *k;

        for (j = 0; j < g->dugumSayisi; j++) {
            if (!ziyaret[j] && mesafe[j] < enKucuk) {
                enKucuk = mesafe[j];
                u = j;
            }
        }
        if (u == -1) {
            break;
        }
        ziyaret[u] = 1;
        for (k = g->komsu[u]; k != NULL; k = k->sonraki) {
            if (!ziyaret[k->hedef] && mesafe[u] + k->agirlik < mesafe[k->hedef]) {
                mesafe[k->hedef] = mesafe[u] + k->agirlik;
                onceki[k->hedef] = u;
            }
        }
    }

    if (mesafe[hedef] == sonsuz) {
        printf("Sevk yolu yok: %s -> %s\n", g->adlar[kaynak], g->adlar[hedef]);
        return;
    }
    for (i = hedef; i != -1; i = onceki[i]) {
        yol[adim++] = i;
    }
    printf("En kisa sevk yolu: %d metre\n  ", mesafe[hedef]);
    for (i = adim - 1; i >= 0; i--) {
        printf("%s", g->adlar[yol[i]]);
        if (i > 0) {
            printf(" -> ");
        }
    }
    printf("\n");
}

void graf_serbest(Graf *g) {
    int i;

    for (i = 0; i < GRAF_DUGUM; i++) {
        GrafKenar *gezen = g->komsu[i];
        while (gezen != NULL) {
            GrafKenar *sonraki = gezen->sonraki;
            free(gezen);
            gezen = sonraki;
        }
        g->komsu[i] = NULL;
    }
    g->dugumSayisi = 0;
}
