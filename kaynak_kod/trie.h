#ifndef TRIE_H
#define TRIE_H

#include "hasta.h"

typedef struct TrieDugum TrieDugum;

/* Hasta adlarindan cocuk-kardes trie kurar. Kok dugumu ayirir, bellek yoksa NULL. */
TrieDugum *trie_kur(const Hasta *bas);

/* Bir adi trie'ye ekler, ayni ad tekrar gelirse adet alani artar. Basarili olursa 1. */
int trie_ekle(TrieDugum *kok, const char *kelime);

/* Onekle eslesen adlari adlar dizisine yazar, eslesen hasta sayisini toplam'a koyar.
 * Yazilan benzersiz ad sayisini dondurur. Kucuk/buyuk harf ayrimi yapilmaz. */
int trie_onek_ara(const TrieDugum *kok, const char *onek,
                  char adlar[][AD_UZUNLUK], int enFazla, int *toplam);

/* Trie'deki dugum sayisini dondurur. */
int trie_dugum_say(const TrieDugum *kok);

/* Trie'nin tum dugumlerini serbest birakir. */
void trie_serbest(TrieDugum *kok);

#endif
