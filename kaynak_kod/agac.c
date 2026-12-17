#include <stdio.h>
#include <stdlib.h>
#include "agac.h"

/* Eklemel: kucuk numara sola, buyuk numara saga gider. Ortalama O(log n).
 * Yeni dugum acilirsa *eklendi 1 olur; ayni numara varsa eklenmez. */
AgacDugum *agac_ekle(AgacDugum *kok, Hasta *h, int *eklendi) {
    if (eklendi != NULL) {
        *eklendi = 0;
    }
    if (h == NULL) {
        return kok;
    }
    if (kok == NULL) {
        AgacDugum *yeni = (AgacDugum *)malloc(sizeof(AgacDugum));
        if (yeni == NULL) {
            printf("Bellek yetersiz, agac dugumu acilamadi.\n");
            return NULL;
        }
        yeni->hasta = h;
        yeni->sol = NULL;
        yeni->sag = NULL;
        if (eklendi != NULL) {
            *eklendi = 1;
        }
        return yeni;
    }
    if (h->tc < kok->hasta->tc) {
        kok->sol = agac_ekle(kok->sol, h, eklendi);
    } else if (h->tc > kok->hasta->tc) {
        kok->sag = agac_ekle(kok->sag, h, eklendi);
    }
    return kok;
}

/* Numaraya gore arama. Ortalama O(log n). */
AgacDugum *agac_ara(AgacDugum *kok, int tc) {
    if (kok == NULL) {
        return NULL;
    }
    if (tc == kok->hasta->tc) {
        return kok;
    }
    if (tc < kok->hasta->tc) {
        return agac_ara(kok->sol, tc);
    }
    return agac_ara(kok->sag, tc);
}

/* Silme uc durumu ayirir: yaprak, tek cocuklu, iki cocuklu dugum.
 * Iki cocuk varsa sag alt agacin en kucuk dugumu yerine konur. */
AgacDugum *agac_sil(AgacDugum *kok, int tc) {
    if (kok == NULL) {
        return NULL;
    }
    if (tc < kok->hasta->tc) {
        kok->sol = agac_sil(kok->sol, tc);
    } else if (tc > kok->hasta->tc) {
        kok->sag = agac_sil(kok->sag, tc);
    } else {
        if (kok->sol == NULL) {
            AgacDugum *sag = kok->sag;
            free(kok);
            return sag;
        }
        if (kok->sag == NULL) {
            AgacDugum *sol = kok->sol;
            free(kok);
            return sol;
        }
        AgacDugum *enKucuk = kok->sag;
        while (enKucuk->sol != NULL) {
            enKucuk = enKucuk->sol;
        }
        kok->hasta = enKucuk->hasta;
        kok->sag = agac_sil(kok->sag, enKucuk->hasta->tc);
    }
    return kok;
}

/* Inorder: sol - kok - sag, kucukten buyuge sirali liste. */
void agac_sirali(const AgacDugum *kok) {
    if (kok == NULL) {
        return;
    }
    agac_sirali(kok->sol);
    hasta_yazdir(kok->hasta);
    agac_sirali(kok->sag);
}

/* Preorder: kok - sol - sag. */
void agac_preorder(const AgacDugum *kok) {
    if (kok == NULL) {
        return;
    }
    hasta_yazdir(kok->hasta);
    agac_preorder(kok->sol);
    agac_preorder(kok->sag);
}

/* Postorder: sol - sag - kok. */
void agac_postorder(const AgacDugum *kok) {
    if (kok == NULL) {
        return;
    }
    agac_postorder(kok->sol);
    agac_postorder(kok->sag);
    hasta_yazdir(kok->hasta);
}

/* Agaci yatay cizer. Sag alt agac ustte gorunur. */
static void ciz_yardimci(const AgacDugum *kok, int derinlik) {
    int i;

    if (kok == NULL) {
        return;
    }
    ciz_yardimci(kok->sag, derinlik + 1);
    for (i = 0; i < derinlik; i++) {
        printf("        ");
    }
    printf("[%d] %s\n", kok->hasta->tc, kok->hasta->ad);
    ciz_yardimci(kok->sol, derinlik + 1);
}

void agac_ciz(const AgacDugum *kok) {
    if (kok == NULL) {
        printf("Agac bos.\n");
        return;
    }
    ciz_yardimci(kok, 0);
}

int agac_yukseklik(const AgacDugum *kok) {
    int sol, sag;

    if (kok == NULL) {
        return 0;
    }
    sol = agac_yukseklik(kok->sol);
    sag = agac_yukseklik(kok->sag);
    return 1 + (sol > sag ? sol : sag);
}

int agac_dugum_say(const AgacDugum *kok) {
    if (kok == NULL) {
        return 0;
    }
    return 1 + agac_dugum_say(kok->sol) + agac_dugum_say(kok->sag);
}

/* Butun agac dugumlerini serbest birakir. Hasta kayitlarina dokunmaz. */
void agac_serbest(AgacDugum *kok) {
    if (kok == NULL) {
        return;
    }
    agac_serbest(kok->sol);
    agac_serbest(kok->sag);
    free(kok);
}
