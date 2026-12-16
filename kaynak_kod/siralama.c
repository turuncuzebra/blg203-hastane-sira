#include <stdlib.h>
#include "siralama.h"

/* Iki sirali parcayi tek sirada birlestirir. */
static void birlestir(int *dizi, int *yardim, int sol, int orta, int sag) {
    int i = sol;
    int j = orta + 1;
    int k = sol;

    while (i <= orta && j <= sag) {
        yardim[k++] = (dizi[i] <= dizi[j]) ? dizi[i++] : dizi[j++];
    }
    while (i <= orta) {
        yardim[k++] = dizi[i++];
    }
    while (j <= sag) {
        yardim[k++] = dizi[j++];
    }
    for (i = sol; i <= sag; i++) {
        dizi[i] = yardim[i];
    }
}

/* Bol ve yonet: diziyi ortadan ikiye boler, parcalari siralamali birlestirir. */
static void merge_alt(int *dizi, int *yardim, int sol, int sag) {
    int orta;

    if (sol >= sag) {
        return;
    }
    orta = sol + (sag - sol) / 2;
    merge_alt(dizi, yardim, sol, orta);
    merge_alt(dizi, yardim, orta + 1, sag);
    birlestir(dizi, yardim, sol, orta, sag);
}

int merge_sort(int *dizi, int n) {
    int *yardim;

    if (n < 2) {
        return 1;
    }
    yardim = (int *)malloc(sizeof(int) * (size_t)n);
    if (yardim == NULL) {
        return 0;
    }
    merge_alt(dizi, yardim, 0, n - 1);
    free(yardim);
    return 1;
}

/* Her elemani onceki sirali parcadaki yerine kaydirarak yerlestirir. */
void insertion_sort(int *dizi, int n) {
    int i;

    for (i = 1; i < n; i++) {
        int anahtar = dizi[i];
        int j = i - 1;
        while (j >= 0 && dizi[j] > anahtar) {
            dizi[j + 1] = dizi[j];
            j--;
        }
        dizi[j + 1] = anahtar;
    }
}

/* Her adimda arama araligi yariya iner. O(log n). */
int ikili_arama(const int *dizi, int n, int hedef) {
    int sol = 0;
    int sag = n - 1;

    while (sol <= sag) {
        int orta = sol + (sag - sol) / 2;
        if (dizi[orta] == hedef) {
            return orta;
        }
        if (dizi[orta] < hedef) {
            sol = orta + 1;
        } else {
            sag = orta - 1;
        }
    }
    return -1;
}
