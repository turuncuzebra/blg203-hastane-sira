#ifndef AGAC_H
#define AGAC_H

#include "hasta.h"

/* Ikili arama agaci dugumu. Hasta kaydina isaretci tutar,
 * boylece kayit bellekte tek kopya olarak kalir. */
typedef struct AgacDugum {
    Hasta *hasta;
    struct AgacDugum *sol;
    struct AgacDugum *sag;
} AgacDugum;

AgacDugum *agac_ekle(AgacDugum *kok, Hasta *h, int *eklendi);
AgacDugum *agac_ara(AgacDugum *kok, int tc);
AgacDugum *agac_sil(AgacDugum *kok, int tc);
void agac_sirali(const AgacDugum *kok);      /* inorder */
void agac_preorder(const AgacDugum *kok);
void agac_postorder(const AgacDugum *kok);
void agac_ciz(const AgacDugum *kok);
int  agac_yukseklik(const AgacDugum *kok);
int  agac_dugum_say(const AgacDugum *kok);
void agac_serbest(AgacDugum *kok);

#endif
