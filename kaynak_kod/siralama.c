#include <stdlib.h>
#include "siralama.h"

/* Iki elemanin yerini degistirir. */
static void takas(int *a, int *b) {
    int gecici = *a;
    *a = *b;
    *b = gecici;
}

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

/* Uc elemani kendi arasinda siralar, ortadaki indisteki medyan degeri dondurur. */
static int medyan_indeks(int *dizi, int sol, int orta, int sag) {
    if (dizi[orta] < dizi[sol]) {
        takas(&dizi[orta], &dizi[sol]);
    }
    if (dizi[sag] < dizi[orta]) {
        takas(&dizi[sag], &dizi[orta]);
    }
    if (dizi[orta] < dizi[sol]) {
        takas(&dizi[orta], &dizi[sol]);
    }
    return orta;
}

/* Hoare bolumlemesi: medyan pivotla diziyi iki parcalara ayirir.
 * Kucuk parca once islenir, yigit derinligi O(log n) kalir. */
static void quick_alt(int *dizi, int sol, int sag) {
    while (sol < sag) {
        int orta = sol + (sag - sol) / 2;
        int pivot = dizi[medyan_indeks(dizi, sol, orta, sag)];
        int i = sol;
        int j = sag;

        while (i <= j) {
            while (dizi[i] < pivot) {
                i++;
            }
            while (dizi[j] > pivot) {
                j--;
            }
            if (i <= j) {
                takas(&dizi[i], &dizi[j]);
                i++;
                j--;
            }
        }
        if (j - sol < sag - i) {
            if (sol < j) {
                quick_alt(dizi, sol, j);
            }
            sol = i;
        } else {
            if (i < sag) {
                quick_alt(dizi, i, sag);
            }
            sag = j;
        }
    }
}

void quick_sort(int *dizi, int n) {
    if (n > 1) {
        quick_alt(dizi, 0, n - 1);
    }
}

/* Kok indisteki elemani yigin ozelligini bozmayacak sekilde asagi indirir. */
static void yigin_dusur(int *dizi, int kok, int n) {
    int enBuyuk = kok;

    while (1) {
        int sol = 2 * kok + 1;
        int sag = 2 * kok + 2;

        if (sol < n && dizi[sol] > dizi[enBuyuk]) {
            enBuyuk = sol;
        }
        if (sag < n && dizi[sag] > dizi[enBuyuk]) {
            enBuyuk = sag;
        }
        if (enBuyuk == kok) {
            break;
        }
        takas(&dizi[kok], &dizi[enBuyuk]);
        kok = enBuyuk;
    }
}

/* Diziyi en buyuk yigin haline getirir, kok ile sonu degistirip yigini kucultur. */
void heap_sort(int *dizi, int n) {
    int i;

    for (i = n / 2 - 1; i >= 0; i--) {
        yigin_dusur(dizi, i, n);
    }
    for (i = n - 1; i > 0; i--) {
        takas(&dizi[0], &dizi[i]);
        yigin_dusur(dizi, 0, i);
    }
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
