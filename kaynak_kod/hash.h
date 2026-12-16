#ifndef HASH_H
#define HASH_H

#include "hasta.h"

#define HASH_BOYUT 10007        /* asal sayi: carpisma dagilimi daha duzenli */

/* Zincirleme kova dugumu. Hasta kaydina isaretci tutar. */
typedef struct HashDugum {
    int tc;
    Hasta *hasta;
    struct HashDugum *sonraki;
} HashDugum;

/* Ayri zincirleme (separate chaining) hash tablosu. */
typedef struct HashTablo {
    HashDugum *kovalar[HASH_BOYUT];
    int elemanSayisi;
} HashTablo;

void  hash_baslat(HashTablo *h);
int   hash_ekle(HashTablo *h, Hasta *hasta);
Hasta *hash_ara(const HashTablo *h, int tc);
int   hash_sil(HashTablo *h, int tc);
void  hash_istatistik(const HashTablo *h);
void  hash_serbest(HashTablo *h);

#endif
