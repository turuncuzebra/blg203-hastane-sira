#ifndef SIRALAMA_H
#define SIRALAMA_H

/* Merge Sort: O(n log n). Basarili olursa 1, bellek yetersizse 0 doner. */
int  merge_sort(int *dizi, int n);

/* Quick Sort: ortalama O(n log n), en kotu O(n^2), ek bellek O(log n). */
void quick_sort(int *dizi, int n);

/* Heap Sort: her durumda O(n log n), ek bellek O(1). */
void heap_sort(int *dizi, int n);

/* Insertion Sort: O(n^2), kucuk dizilerde hizlidir. */
void insertion_sort(int *dizi, int n);

/* Sirali dizide ikili arama. Bulunan indistir, yoksa -1. */
int  ikili_arama(const int *dizi, int n, int hedef);

#endif
