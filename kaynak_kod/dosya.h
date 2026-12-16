#ifndef DOSYA_H
#define DOSYA_H

#include "hasta.h"
#include "agac.h"
#include "hash.h"
#include "graf.h"

/* CSV dosyasindan hastalari okur ve liste, agac, hash yapilarini doldurur.
 * Donus: yuklenen kayit sayisi, dosya yoksa -1. */
int dosya_oku(const char *yol, Hasta **kayitlar, AgacDugum **agac, HashTablo *hash);

/* Kayitlari ayni bicimde dosyaya yazar. Donus: yazilan kayit sayisi. */
int dosya_yaz(const char *yol, const Hasta *kayitlar);

/* Poliklinik sevk agini CSV dosyasindan okur.
 * Donus: kenar sayisi, dosya yoksa -1. */
int dosya_graf_oku(const char *yol, Graf *graf);

#endif
