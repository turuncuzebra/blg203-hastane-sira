#ifndef YIGIT_H
#define YIGIT_H

#include "hasta.h"

/* Geri alinabilecek islem turleri */
typedef enum {
    ISLEM_EKLE = 1,
    ISLEM_SIL = 2,          /* silinen hasta sirada beklemiyordu */
    ISLEM_SIL_SIRADA = 3    /* silinen hasta muayene sirasindaydi */
} IslemTuru;

/* Geri alma yigiti dugumu. Yapilan degisikligin tersini uygulamak
 * icin gereken kayit kopyasini ve eski konum bilgisini tutar. */
typedef struct Islem {
    IslemTuru tur;
    int onceki_tc;          /* listedeki onceki kaydin numarasi, 0 = bas */
    int sira;               /* kuyruktaki eski sira, 0 = sirada degildi */
    Hasta yedek;
    struct Islem *sonraki;
} Islem;

Islem *yigit_ekle(Islem *tepe, IslemTuru tur, const Hasta *h,
                  int onceki_tc, int sira, int *basarili);
Islem *yigit_al(Islem *tepe, Islem *cikan);
int    yigit_bos(const Islem *tepe);
void   yigit_serbest(Islem *tepe);

#endif
