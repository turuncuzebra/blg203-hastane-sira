/*
 * Hastane Hasta Sira ve Bekleme Sistemi
 * BLG203 Veri Yapilari donem projesi - Cengiz Kilic 251205027
 *
 * Bagli liste, ikili arama agaci, hash tablosu, kuyruk, yigit,
 * dairesel liste, graf (BFS/DFS/Dijkstra), siralama, ikili arama ve trie.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif

#include "hasta.h"
#include "agac.h"
#include "hash.h"
#include "kuyruk.h"
#include "yigit.h"
#include "dairesel.h"
#include "graf.h"
#include "siralama.h"
#include "dosya.h"
#include "trie.h"

#define YAS_UST 130
#define VERI_YOLU "veri/hastalar.csv"
#define GRAF_YOLU "veri/poliklinik_graf.csv"
#define GIRDI_UZUNLUK 128
#define CIKTI_CSV "benchmark.csv"

/* Programin sahip oldugu tum veri yapilari tek yapida toplanir. */
typedef struct Sistem {
    Hasta *kayitlar;            /* bagli liste */
    AgacDugum *agac;            /* ikili arama agaci */
    HashTablo hash;             /* hash tablosu */
    Kuyruk kuyruk;              /* muayene sirasi */
    Islem *yigit;               /* geri alma yigiti */
    Poliklinik *poliklinikSon;  /* dairesel liste */
    Graf graf;                  /* poliklinik sevk agi */
    TrieDugum *trie;            /* hasta adi trie yapisi */
} Sistem;

/* Girdi akisi bittiginde 1 olur, menu dongusu temiz kapanir. */
static int girdi_bitti = 0;

static double simdi_ms(void);
static void menuyu_yaz(void);
static int sayi_oku(const char *soru, int *hedef);
static void metin_oku(const char *soru, char *hedef, int uzunluk);
static void sistem_baslat(Sistem *s);
static void hasta_ekle_akis(Sistem *s);
static void hasta_sil_akis(Sistem *s);
static void geri_al_akis(Sistem *s);
static void arama_akis(const Sistem *s, int hashIle);
static void siralama_akis(const Sistem *s);
static void ad_onek_akis(const Sistem *s);
static int trie_yenile(Sistem *s);
static int dugum_sor(const Sistem *s, const char *soru);
static void benchmark(void);

int main(int argc, char **argv) {
    Sistem s;
    const char *veriYolu = VERI_YOLU;
    int kayit;
    int calisiyor = 1;

    /* Olcum modu: hastane --benchmark */
    if (argc > 1 && strcmp(argv[1], "--benchmark") == 0) {
        benchmark();
        return 0;
    }
    if (argc > 1) {
        veriYolu = argv[1];
    }

    sistem_baslat(&s);

    /* 1) Poliklinik sevk agi ve dairesel poliklinik listesi */
    kayit = dosya_graf_oku(GRAF_YOLU, &s.graf);
    if (kayit < 0) {
        printf("Uyari: %s bulunamadi. Sevk agi ve poliklinik listesi bos.\n", GRAF_YOLU);
    } else {
        int i;
        printf("Sevk agi yuklendi: %d poliklinik, %d baglanti.\n",
               s.graf.dugumSayisi, kayit);
        for (i = 0; i < s.graf.dugumSayisi; i++) {
            s.poliklinikSon = poliklinik_ekle(s.poliklinikSon, i + 1, s.graf.adlar[i]);
        }
    }

    /* 2) Hasta kayitlari: liste, agac ve hash birlikte doldurulur */
    kayit = dosya_oku(veriYolu, &s.kayitlar, &s.agac, &s.hash);
    if (kayit < 0) {
        printf("Uyari: %s bulunamadi. Bos kayitla basliyoruz.\n", veriYolu);
    } else {
        printf("%d hasta kaydi yuklendi.\n", kayit);
    }
    if (!trie_yenile(&s)) {
        printf("Uyari: ad trie yapisi kurulamadi.\n");
    }

    while (calisiyor) {
        int secim = 0;
        menuyu_yaz();
        if (!sayi_oku("Seciminiz: ", &secim)) {
            if (girdi_bitti) {
                printf("Giris akisi bitti, kayitlar dosyaya yazilip cikiliyor.\n");
                break;
            }
            printf("Gecersiz giris. Menudeki bir numarayi girin.\n");
            continue;
        }

        switch (secim) {
        case 1:
            hasta_ekle_akis(&s);
            break;
        case 2:
            hasta_sil_akis(&s);
            break;
        case 3:
            kayit_listele(s.kayitlar);
            break;
        case 4:
            geri_al_akis(&s);
            break;
        case 5:
            arama_akis(&s, 1);
            break;
        case 6:
            arama_akis(&s, 0);
            break;
        case 7:
            if (s.agac == NULL) {
                printf("Agac bos.\n");
            } else {
                printf("---- SIRALI LISTE (inorder: sol - kok - sag) ----\n");
                agac_sirali(s.agac);
                printf("Dugum sayisi: %d, yukseklik: %d\n",
                       agac_dugum_say(s.agac), agac_yukseklik(s.agac));
            }
            break;
        case 8: {
            int tur = 0;
            if (!sayi_oku("Dolasma turu (1 preorder, 2 postorder): ", &tur) ||
                (tur != 1 && tur != 2)) {
                printf("Gecersiz secim.\n");
                break;
            }
            if (s.agac == NULL) {
                printf("Agac bos.\n");
                break;
            }
            if (tur == 1) {
                printf("---- PREORDER (kok - sol - sag) ----\n");
                agac_preorder(s.agac);
            } else {
                printf("---- POSTORDER (sol - sag - kok) ----\n");
                agac_postorder(s.agac);
            }
            break;
        }
        case 9:
            agac_ciz(s.agac);
            break;
        case 10:
            hash_istatistik(&s.hash);
            break;
        case 11: {
            int tc = 0;
            Hasta *dugum;
            if (!sayi_oku("Siraya eklenecek hasta no: ", &tc) || tc <= 0) {
                printf("Gecersiz numara.\n");
                break;
            }
            dugum = hash_ara(&s.hash, tc);
            if (dugum == NULL) {
                printf("Hasta kaydi bulunamadi, siraya alinmadi.\n");
                break;
            }
            if (dugum->durum == 1) {
                printf("Hasta su anda muayenede, yeniden siraya alinamaz.\n");
                break;
            }
            if (kuyruk_iceriyor(&s.kuyruk, tc)) {
                printf("Hasta zaten sirada bekliyor.\n");
                break;
            }
            if (kuyruk_ekle(&s.kuyruk, tc, dugum->ad)) {
                printf("Hasta siraya alindi. Sirada %d hasta var.\n", s.kuyruk.adet);
            } else {
                printf("Hasta siraya alinamadi.\n");
            }
            break;
        }
        case 12: {
            int tc = 0;
            char ad[BEKLEYEN_AD_UZUNLUK];
            if (kuyruk_cikar(&s.kuyruk, &tc, ad)) {
                Hasta *dugum = hash_ara(&s.hash, tc);
                if (dugum != NULL) {
                    dugum->durum = 1;
                }
                printf("Siradaki hasta cagrildi: %d %s (muayeneye alindi)\n", tc, ad);
            } else {
                printf("Sirada bekleyen hasta yok.\n");
            }
            break;
        }
        case 13: {
            int tc = 0;
            Hasta *dugum;
            if (!sayi_oku("Muayenesi bitecek hasta no: ", &tc) || tc <= 0) {
                printf("Gecersiz numara.\n");
                break;
            }
            dugum = hash_ara(&s.hash, tc);
            if (dugum == NULL) {
                printf("Hasta kaydi bulunamadi.\n");
            } else if (dugum->durum == 0) {
                printf("Bu hasta su anda muayenede degil.\n");
            } else {
                dugum->durum = 0;
                printf("Muayene tamamlandi: %d\n", tc);
            }
            break;
        }
        case 14:
            kuyruk_listele(&s.kuyruk);
            break;
        case 15:
            if (s.poliklinikSon == NULL) {
                printf("Poliklinik listesi bos.\n");
                break;
            }
            poliklinik_listele(s.poliklinikSon);
            s.poliklinikSon = poliklinik_ilerle(s.poliklinikSon);
            printf("Bugunun nobetci poliklinigi: %s\n", s.poliklinikSon->ad);
            break;
        case 16: case 17: {
            int d = dugum_sor(&s, "Baslangic poliklinigi: ");
            if (d == -1) {
                break;
            }
            if (secim == 16) {
                graf_bfs(&s.graf, d);
            } else {
                graf_dfs(&s.graf, d);
            }
            break;
        }
        case 18: {
            int a = dugum_sor(&s, "Baslangic poliklinigi: ");
            int b;
            if (a == -1) {
                break;
            }
            b = dugum_sor(&s, "Hedef poliklinik: ");
            if (b == -1) {
                break;
            }
            graf_en_kisa_yol(&s.graf, a, b);
            break;
        }
        case 19:
            siralama_akis(&s);
            break;
        case 20:
            benchmark();
            break;
        case 21:
            ad_onek_akis(&s);
            break;
        case 0:
            calisiyor = 0;
            break;
        default:
            printf("Gecersiz secim. Menudeki bir numarayi girin.\n");
            break;
        }
    }

    kayit = dosya_yaz(veriYolu, s.kayitlar);
    if (kayit < 0) {
        printf("Kayitlar dosyaya yazilamadi. Program kapatiliyor.\n");
    } else {
        printf("%d kayit dosyaya yazildi. Program kapatiliyor.\n", kayit);
    }

    /* Bellek temizligi: her yapi kendi dugumlerini serbest birakir */
    yigit_serbest(s.yigit);
    trie_serbest(s.trie);
    kuyruk_serbest(&s.kuyruk);
    poliklinik_serbest(s.poliklinikSon);
    hash_serbest(&s.hash);
    agac_serbest(s.agac);
    kayit_serbest(s.kayitlar);
    graf_serbest(&s.graf);
    return 0;
}

static void sistem_baslat(Sistem *s) {
    s->kayitlar = NULL;
    s->agac = NULL;
    hash_baslat(&s->hash);
    kuyruk_baslat(&s->kuyruk);
    s->yigit = NULL;
    s->poliklinikSon = NULL;
    graf_baslat(&s->graf);
    s->trie = NULL;
}

static void menuyu_yaz(void) {
    printf("\n=== HASTANE HASTA SIRA VE BEKLEME SISTEMI ===\n");
    printf("-- Bagli liste --\n");
    printf(" 1) Hasta ekle (basa / sona / araya)\n");
    printf(" 2) Hasta sil\n");
    printf(" 3) Kayitlari liste sirasinda goster\n");
    printf(" 4) Son islemi geri al (yigit)\n");
    printf("-- Arama ve agac --\n");
    printf(" 5) Numaraya gore ara (hash tablosu)\n");
    printf(" 6) Numaraya gore ara (ikili arama agaci)\n");
    printf(" 7) Sirali listele (inorder)\n");
    printf(" 8) Agac dolasmasi (preorder / postorder)\n");
    printf(" 9) Agaci ekrana ciz\n");
    printf("10) Hash tablosu istatistigi\n");
    printf("-- Muayene sirasi --\n");
    printf("11) Siraya hasta ekle (kuyruk)\n");
    printf("12) Siradaki hastayi cagir\n");
    printf("13) Muayeneyi bitir\n");
    printf("14) Muayene sirasini goster\n");
    printf("15) Nobetci poliklinik turu (dairesel liste)\n");
    printf("-- Poliklinik sevk agi --\n");
    printf("16) BFS dolasmasi\n");
    printf("17) DFS dolasmasi\n");
    printf("18) En kisa sevk yolu (Dijkstra)\n");
    printf("-- Siralama, arama ve trie --\n");
    printf("19) Sirala ve ikili arama yap (merge / quick / heap / insertion)\n");
    printf("20) Performans olcumu\n");
    printf("21) Hasta adi onekine gore ara (trie)\n");
    printf(" 0) Cikis\n");
}

/* Milisaniye cozunurluklu saat. Windows'ta QueryPerformanceCounter,
 * diger sistemlerde C11 timespec_get kullanilir. */
static double simdi_ms(void) {
#ifdef _WIN32
    LARGE_INTEGER frekans;
    LARGE_INTEGER sayac;
    QueryPerformanceFrequency(&frekans);
    QueryPerformanceCounter(&sayac);
    return (double)sayac.QuadPart * 1000.0 / (double)frekans.QuadPart;
#else
    struct timespec ts;
    timespec_get(&ts, TIME_UTC);
    return (double)ts.tv_sec * 1000.0 + (double)ts.tv_nsec / 1000000.0;
#endif
}

/* Kullanicidan sayi okur. Harf veya tasma olursa 0 doner, program cokmez. */
static int sayi_oku(const char *soru, int *hedef) {
    char satir[GIRDI_UZUNLUK];
    char *son = NULL;
    long long deger;

    printf("%s", soru);
    if (fgets(satir, GIRDI_UZUNLUK, stdin) == NULL) {
        girdi_bitti = 1;
        return 0;
    }
    if (strchr(satir, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
            /* satirin kalanini at */
        }
    }
    errno = 0;
    deger = strtoll(satir, &son, 10);
    if (errno == ERANGE || son == satir) {
        return 0;
    }
    while (*son == ' ' || *son == '\t' || *son == '\r' || *son == '\n') {
        son++;
    }
    if (*son != '\0') {
        return 0;
    }
    if (deger < INT_MIN || deger > INT_MAX) {
        return 0;
    }
    *hedef = (int)deger;
    return 1;
}

static void metin_oku(const char *soru, char *hedef, int uzunluk) {
    char satir[GIRDI_UZUNLUK];

    printf("%s", soru);
    if (fgets(satir, GIRDI_UZUNLUK, stdin) == NULL) {
        girdi_bitti = 1;
        hedef[0] = '\0';
        return;
    }
    if (strchr(satir, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
            /* satirin kalanini at */
        }
    }
    satir[strcspn(satir, "\r\n")] = '\0';
    snprintf(hedef, (size_t)uzunluk, "%.*s", uzunluk - 1, satir);
}

/* Hasta ekleme: basa, sona veya araya. Numara benzersiz olmali. */
static void hasta_ekle_akis(Sistem *s) {
    int yer = 0;
    int tc = 0;
    int yas = 0;
    int onceki_tc = 0;
    int eklendi = 0;
    int yigitOk = 0;
    int agacOk = 0;
    char ad[AD_UZUNLUK];
    char poliklinik[POLIKLINIK_UZUNLUK];
    Hasta *yeni;

    if (!sayi_oku("Ekleme yeri (1 basa, 2 sona, 3 araya): ", &yer) ||
        yer < 1 || yer > 3) {
        printf("Gecersiz ekleme yeri, kayit eklenmedi.\n");
        return;
    }
    if (!sayi_oku("Hasta no: ", &tc) || tc <= 0) {
        printf("Gecersiz numara, kayit eklenmedi.\n");
        return;
    }
    if (hash_ara(&s->hash, tc) != NULL) {
        printf("Bu numara zaten kayitli, tekrar eklenmedi.\n");
        return;
    }
    metin_oku("Hasta adi soyadi: ", ad, AD_UZUNLUK);
    if (ad[0] == '\0') {
        printf("Hasta adi bos olamaz, kayit eklenmedi.\n");
        return;
    }
    if (!sayi_oku("Yas: ", &yas) || yas < 0 || yas > YAS_UST) {
        printf("Gecersiz yas, kayit eklenmedi.\n");
        return;
    }
    metin_oku("Poliklinik: ", poliklinik, POLIKLINIK_UZUNLUK);
    if (poliklinik[0] == '\0') {
        printf("Poliklinik bos olamaz, kayit eklenmedi.\n");
        return;
    }
    if (yer == 3) {
        if (!sayi_oku("Hangi hasta numarasindan sonra: ", &onceki_tc) ||
            kayit_ara(s->kayitlar, onceki_tc) == NULL) {
            printf("Onceki kayit bulunamadi, kayit eklenmedi.\n");
            return;
        }
    }

    yeni = hasta_olustur(tc, ad, yas, poliklinik);
    if (yeni == NULL) {
        printf("Bellek yetersiz, kayit eklenemedi.\n");
        return;
    }
    if (!hash_ekle(&s->hash, yeni)) {
        free(yeni);
        printf("Kayit eklenemedi.\n");
        return;
    }
    if (yer == 1) {
        s->kayitlar = kayit_basa_ekle(s->kayitlar, yeni);
    } else if (yer == 2) {
        s->kayitlar = kayit_sona_ekle(s->kayitlar, yeni);
    } else {
        s->kayitlar = kayit_araya_ekle(s->kayitlar, onceki_tc, yeni, &eklendi);
        if (!eklendi) {
            hash_sil(&s->hash, tc);
            free(yeni);
            printf("Kayit eklenemedi.\n");
            return;
        }
    }
    s->agac = agac_ekle(s->agac, yeni, &agacOk);
    if (!agacOk) {
        hash_sil(&s->hash, tc);
        s->kayitlar = kayit_sil(s->kayitlar, tc, NULL);
        printf("Kayit eklenemedi, bellek yetersiz.\n");
        return;
    }
    s->yigit = yigit_ekle(s->yigit, ISLEM_EKLE, yeni, 0, 0, &yigitOk);
    if (yer == 1) {
        printf("Hasta kaydi listenin basina eklendi: %d\n", tc);
    } else if (yer == 2) {
        printf("Hasta kaydi listenin sonuna eklendi: %d\n", tc);
    } else {
        printf("Hasta kaydi %d numarali kaydin arkasina eklendi: %d\n", onceki_tc, tc);
    }
    if (!yigitOk) {
        printf("Uyari: geri alma kaydi tutulamadi.\n");
    }
    if (!trie_yenile(s)) {
        printf("Uyari: ad trie yapisi guncellenemedi.\n");
    }
}

/* Hasta silme: kayit liste, agac, hash ve siradan cikarilir. */
static void hasta_sil_akis(Sistem *s) {
    int tc = 0;
    int yigitOk = 0;
    int sirada = 0;
    int onceki_tc = 0;
    int muayenede = 0;
    Hasta yedek;
    Hasta *bulunan;

    if (!sayi_oku("Silinecek hasta no: ", &tc) || tc <= 0) {
        printf("Gecersiz numara.\n");
        return;
    }
    bulunan = hash_ara(&s->hash, tc);
    if (bulunan == NULL) {
        printf("Kayit bulunamadi.\n");
        return;
    }
    sirada = kuyruk_sirasi(&s->kuyruk, tc);
    muayenede = bulunan->durum;
    {
        Hasta *gezen = s->kayitlar;
        while (gezen != NULL && gezen->sonraki != bulunan) {
            gezen = gezen->sonraki;
        }
        if (gezen != NULL) {
            onceki_tc = gezen->tc;
        }
    }

    /* Once agac ve hash dugumleri kaldirilir; hasta dugumu hala gecerli. */
    s->agac = agac_sil(s->agac, tc);
    hash_sil(&s->hash, tc);
    s->kayitlar = kayit_sil(s->kayitlar, tc, &yedek);
    if (sirada > 0) {
        (void)kuyruk_sil(&s->kuyruk, tc);
    }
    s->yigit = yigit_ekle(s->yigit, sirada > 0 ? ISLEM_SIL_SIRADA : ISLEM_SIL,
                          &yedek, onceki_tc, sirada, &yigitOk);
    if (yigitOk) {
        printf("Hasta kaydi silindi: %d (geri alinabilir)\n", tc);
    } else {
        printf("Hasta kaydi silindi: %d (geri alinamaz)\n", tc);
    }
    if (sirada > 0) {
        printf("Hasta muayene sirasindan da cikarildi.\n");
    }
    if (muayenede) {
        printf("Uyari: silinen hasta muayenede gorunuyordu.\n");
    }
    if (!yigitOk) {
        printf("Uyari: geri alma kaydi tutulamadi.\n");
    }
    if (!trie_yenile(s)) {
        printf("Uyari: ad trie yapisi guncellenemedi.\n");
    }
}

/* Son islemi geri alir: yigitin tepesindeki kayda bakar. */
static void geri_al_akis(Sistem *s) {
    Islem cikan;

    cikan.tur = (IslemTuru)0;
    s->yigit = yigit_al(s->yigit, &cikan);
    if (cikan.tur == 0) {
        printf("Geri alinacak islem yok.\n");
        return;
    }
    if (cikan.tur == ISLEM_EKLE) {
        s->agac = agac_sil(s->agac, cikan.yedek.tc);
        hash_sil(&s->hash, cikan.yedek.tc);
        s->kayitlar = kayit_sil(s->kayitlar, cikan.yedek.tc, NULL);
        if (kuyruk_sil(&s->kuyruk, cikan.yedek.tc)) {
            printf("Hasta muayene sirasindan da cikarildi.\n");
        }
        printf("Geri alindi: %d numarali kayit eklemesi iptal edildi.\n", cikan.yedek.tc);
    } else {
        Hasta *geri = hasta_olustur(cikan.yedek.tc, cikan.yedek.ad,
                                    cikan.yedek.yas, cikan.yedek.poliklinik);
        int agacOk = 0;
        if (geri == NULL) {
            printf("Geri alinamadi, bellek yetersiz.\n");
            return;
        }
        geri->durum = cikan.yedek.durum;
        if (!hash_ekle(&s->hash, geri)) {
            free(geri);
            printf("Geri alinamadi.\n");
            return;
        }
        if (cikan.onceki_tc != 0) {
            int eklendi = 0;
            s->kayitlar = kayit_araya_ekle(s->kayitlar, cikan.onceki_tc, geri, &eklendi);
            if (!eklendi) {
                s->kayitlar = kayit_basa_ekle(s->kayitlar, geri);
            }
        } else {
            s->kayitlar = kayit_basa_ekle(s->kayitlar, geri);
        }
        s->agac = agac_ekle(s->agac, geri, &agacOk);
        if (!agacOk) {
            hash_sil(&s->hash, cikan.yedek.tc);
            s->kayitlar = kayit_sil(s->kayitlar, cikan.yedek.tc, NULL);
            printf("Geri alinamadi, bellek yetersiz.\n");
            return;
        }
        printf("Geri alindi: %d numarali silme islemi iptal edildi.\n", cikan.yedek.tc);
        if (cikan.tur == ISLEM_SIL_SIRADA) {
            if (kuyruk_ekle_sirali(&s->kuyruk, cikan.yedek.tc, cikan.yedek.ad, cikan.sira)) {
                printf("Hasta muayene sirasindaki eski yerine geri alindi.\n");
            } else {
                printf("Hasta muayene sirasina geri eklenemedi.\n");
            }
        }
        if (cikan.yedek.durum == 1) {
            printf("Kayit muayenede durumunda geri geldi.\n");
        }
    }
    if (!trie_yenile(s)) {
        printf("Uyari: ad trie yapisi guncellenemedi.\n");
    }
}

/* Numara ile arama: hashIle 1 ise hash tablosu, 0 ise agac kullanilir. */
static void arama_akis(const Sistem *s, int hashIle) {
    int tc = 0;
    Hasta *bulunan = NULL;

    if (!sayi_oku("Hasta numarasi: ", &tc)) {
        printf("Gecersiz numara.\n");
        return;
    }
    if (hashIle) {
        bulunan = hash_ara(&s->hash, tc);
    } else {
        AgacDugum *dugum = agac_ara(s->agac, tc);
        if (dugum != NULL) {
            bulunan = dugum->hasta;
        }
    }
    if (bulunan == NULL) {
        printf("Kayit bulunamadi: %d\n", tc);
    } else {
        hasta_yazdir(bulunan);
    }
}

/* Trie'yi bagli listedeki guncel adlarla yeniden kurar. */
static int trie_yenile(Sistem *s) {
    TrieDugum *yeni = trie_kur(s->kayitlar);

    if (yeni == NULL) {
        return 0;
    }
    trie_serbest(s->trie);
    s->trie = yeni;
    return 1;
}

/* Kucuk harfli adi bagli listedeki yazimiyla eslestirir. */
static const char *orijinal_ad(const Sistem *s, const char *kucuk) {
    const Hasta *gezen;

    for (gezen = s->kayitlar; gezen != NULL; gezen = gezen->sonraki) {
        int i = 0;
        while (gezen->ad[i] != '\0' && kucuk[i] != '\0') {
            char c = gezen->ad[i];
            if (c >= 'A' && c <= 'Z') {
                c = (char)(c + ('a' - 'A'));
            }
            if (c != kucuk[i]) {
                break;
            }
            i++;
        }
        if (gezen->ad[i] == '\0' && kucuk[i] == '\0') {
            return gezen->ad;
        }
    }
    return kucuk;
}

/* Hasta adlarinda onek aramasi yapar, ilk eslesen adlari listeler. */
static void ad_onek_akis(const Sistem *s) {
    char onek[AD_UZUNLUK];
    char adlar[20][AD_UZUNLUK];
    int toplam = 0;
    int yazilan;
    int i;

    if (s->trie == NULL) {
        printf("Trie yapisi bos.\n");
        return;
    }
    metin_oku("Ad oneki: ", onek, AD_UZUNLUK);
    if (onek[0] == '\0') {
        printf("Onek bos olamaz.\n");
        return;
    }
    yazilan = trie_onek_ara(s->trie, onek, adlar, 20, &toplam);
    if (toplam == 0) {
        printf("Onekle eslesen hasta adi yok: %s\n", onek);
        return;
    }
    printf("Eslesen hasta sayisi: %d\n", toplam);
    for (i = 0; i < yazilan; i++) {
        printf("  %s\n", orijinal_ad(s, adlar[i]));
    }
    if (yazilan == 20) {
        printf("  (en fazla 20 farkli ad gosterilir)\n");
    }
    printf("Trie dugum sayisi: %d\n", trie_dugum_say(s->trie));
}

/* Kayit numaralarini diziye alir, dort siralama ile siralar ve ikili arama yapar. */
static void siralama_akis(const Sistem *s) {
    int n = kayit_say(s->kayitlar);
    int *dizi;
    int *quickDizi;
    int *heapDizi;
    int *insertionDizi;
    int i = 0;
    int ayni = 1;
    int basarili;
    double bas;
    double mergeMs;
    double quickMs;
    double heapMs;
    double insertionMs;
    int hedef = 0;
    const Hasta *gezen;

    if (n == 0) {
        printf("Kayit yok.\n");
        return;
    }
    dizi = (int *)malloc(sizeof(int) * (size_t)n);
    quickDizi = (int *)malloc(sizeof(int) * (size_t)n);
    heapDizi = (int *)malloc(sizeof(int) * (size_t)n);
    insertionDizi = (int *)malloc(sizeof(int) * (size_t)n);
    if (dizi == NULL || quickDizi == NULL || heapDizi == NULL || insertionDizi == NULL) {
        free(dizi);
        free(quickDizi);
        free(heapDizi);
        free(insertionDizi);
        printf("Bellek yetersiz.\n");
        return;
    }
    for (gezen = s->kayitlar; gezen != NULL && i < n; gezen = gezen->sonraki) {
        dizi[i++] = gezen->tc;
    }
    for (i = 0; i < n; i++) {
        quickDizi[i] = dizi[i];
        heapDizi[i] = dizi[i];
        insertionDizi[i] = dizi[i];
    }

    bas = simdi_ms();
    basarili = merge_sort(dizi, n);
    mergeMs = simdi_ms() - bas;
    bas = simdi_ms();
    quick_sort(quickDizi, n);
    quickMs = simdi_ms() - bas;
    bas = simdi_ms();
    heap_sort(heapDizi, n);
    heapMs = simdi_ms() - bas;
    bas = simdi_ms();
    insertion_sort(insertionDizi, n);
    insertionMs = simdi_ms() - bas;

    for (i = 0; i < n; i++) {
        if (dizi[i] != quickDizi[i] || dizi[i] != heapDizi[i] || dizi[i] != insertionDizi[i]) {
            ayni = 0;
            break;
        }
    }
    printf("Kayit sayisi  : %d\n", n);
    printf("Merge Sort    : %.3f ms\n", mergeMs);
    printf("Quick Sort    : %.3f ms\n", quickMs);
    printf("Heap Sort     : %.3f ms\n", heapMs);
    printf("Insertion Sort: %.3f ms\n", insertionMs);
    printf("Dort siralama sonucu ayni mi: %s\n", ayni ? "evet" : "hayir");
    printf("Ilk 5 kayit no: ");
    for (i = 0; i < 5 && i < n; i++) {
        printf("%d ", dizi[i]);
    }
    printf("\nSon 5 kayit no: ");
    for (i = (n > 5 ? n - 5 : 0); i < n; i++) {
        printf("%d ", dizi[i]);
    }
    printf("\n");

    if (sayi_oku("Ikili aramada aranacak hasta no: ", &hedef)) {
        int indeks = ikili_arama(dizi, n, hedef);
        if (indeks == -1) {
            printf("Kayit bulunamadi: %d\n", hedef);
        } else {
            printf("Hasta no %d sirali dizide %d. indistir.\n", hedef, indeks);
        }
    } else if (!girdi_bitti) {
        printf("Gecersiz numara.\n");
    }
    if (!basarili) {
        printf("Uyari: merge sort icin bellek yetersizdi.\n");
    }
    free(dizi);
    free(quickDizi);
    free(heapDizi);
    free(insertionDizi);
}

/* Graf islemleri icin poliklinik adi sorar, indistir. Bulunamazsa -1. */
static int dugum_sor(const Sistem *s, const char *soru) {
    char ad[GRAF_AD_UZUNLUK];
    int indeks;

    if (s->graf.dugumSayisi == 0) {
        printf("Sevk agi bos (%s yuklenemedi).\n", GRAF_YOLU);
        return -1;
    }
    metin_oku(soru, ad, GRAF_AD_UZUNLUK);
    indeks = graf_dugum_bul(&s->graf, ad);
    if (indeks == -1) {
        printf("Poliklinik bulunamadi: %s\n", ad);
    }
    return indeks;
}

/*
 * Deneysel olcum: 1000, 10000 ve 100000 kayit icin siralama, arama,
 * ekleme sureleri olculur. Sonuclar ekrana ve benchmark.csv dosyasina yazilir.
 */
static void benchmark(void) {
    const int boyutlar[3] = {1000, 10000, 100000};
    FILE *csv = fopen(CIKTI_CSV, "w");
    int b;

    printf("boyut;merge_ms;quick_ms;heap_ms;insertion_ms;ikili_arama_ms;"
           "liste_ekleme_ms;liste_arama_ms;agac_ekleme_ms;agac_arama_ms;"
           "agac_yukseklik;hash_ekleme_ms;hash_arama_ms\n");
    if (csv != NULL) {
        fprintf(csv, "boyut;merge_ms;quick_ms;heap_ms;insertion_ms;ikili_arama_ms;"
                     "liste_ekleme_ms;liste_arama_ms;agac_ekleme_ms;agac_arama_ms;"
                     "agac_yukseklik;hash_ekleme_ms;hash_arama_ms\n");
    } else {
        printf("Uyari: %s yazilamadi, sonuclar yalnizca ekranda.\n", CIKTI_CSV);
    }

    for (b = 0; b < 3; b++) {
        int n = boyutlar[b];
        Hasta **dugumler = (Hasta **)malloc(sizeof(Hasta *) * (size_t)n);
        int *anahtarlar = (int *)malloc(sizeof(int) * (size_t)n);
        int *dizi1 = (int *)malloc(sizeof(int) * (size_t)n);
        int *dizi2 = (int *)malloc(sizeof(int) * (size_t)n);
        int *dizi3 = (int *)malloc(sizeof(int) * (size_t)n);
        int *dizi4 = (int *)malloc(sizeof(int) * (size_t)n);
        Hasta *kayitlar = NULL;
        AgacDugum *agac = NULL;
        HashTablo hash;
        double mergeMs;
        double quickMs;
        double heapMs;
        double insertionMs;
        double ikiliMs;
        double listeEklemeMs;
        double listeAramaMs;
        double agacEklemeMs;
        double agacAramaMs;
        double hashEklemeMs;
        double hashAramaMs;
        double bas;
        int j;
        int hashTamam = 1, mergeTamam = 1;
        int agacTamam = 1;

        if (dugumler == NULL || anahtarlar == NULL || dizi1 == NULL || dizi2 == NULL ||
            dizi3 == NULL || dizi4 == NULL) {
            printf("Bellek yetersiz, olcum durduruldu.\n");
            free(dugumler);
            free(anahtarlar);
            free(dizi1);
            free(dizi2);
            free(dizi3);
            free(dizi4);
            if (csv != NULL) {
                fclose(csv);
            }
            return;
        }

        /* Karisik sirada benzersiz hasta numaralari */
        for (j = 0; j < n; j++) {
            anahtarlar[j] = (int)(((long long)j * 7919) % ((long long)n * 3)) + 1;
            dizi1[j] = anahtarlar[j];
            dizi2[j] = anahtarlar[j];
            dizi3[j] = anahtarlar[j];
            dizi4[j] = anahtarlar[j];
        }

        bas = simdi_ms();
        if (!merge_sort(dizi1, n)) {
            mergeTamam = 0;
        }
        mergeMs = simdi_ms() - bas;
        bas = simdi_ms();
        quick_sort(dizi2, n);
        quickMs = simdi_ms() - bas;
        bas = simdi_ms();
        heap_sort(dizi3, n);
        heapMs = simdi_ms() - bas;
        bas = simdi_ms();
        insertion_sort(dizi4, n);
        insertionMs = simdi_ms() - bas;

        bas = simdi_ms();
        for (j = 0; j < n; j++) {
            (void)ikili_arama(dizi1, n, anahtarlar[j]);
        }
        ikiliMs = simdi_ms() - bas;

        /* Dugumler onceden ayrilir, sure yalnizca yapi islemlerini olcer */
        for (j = 0; j < n; j++) {
            dugumler[j] = hasta_olustur(anahtarlar[j], "Deneme", 30, "Dahiliye");
            if (dugumler[j] == NULL) {
                break;
            }
        }
        if (j < n || !mergeTamam) {
            printf("Bellek yetersiz, olcum durduruldu.\n");
            for (j = 0; j < n; j++) {
                if (dugumler[j] == NULL) {
                    break;
                }
                free(dugumler[j]);
            }
            free(dugumler);
            free(anahtarlar);
            free(dizi1);
            free(dizi2);
            free(dizi3);
            free(dizi4);
            if (csv != NULL) {
                fclose(csv);
            }
            return;
        }

        bas = simdi_ms();
        for (j = 0; j < n; j++) {
            kayitlar = kayit_basa_ekle(kayitlar, dugumler[j]);
        }
        listeEklemeMs = simdi_ms() - bas;

        bas = simdi_ms();
        for (j = 0; j < n; j++) {
            int eklendi = 0;
            agac = agac_ekle(agac, dugumler[j], &eklendi);
            if (!eklendi) {
                agacTamam = 0;
                break;
            }
        }
        agacEklemeMs = simdi_ms() - bas;

        hash_baslat(&hash);
        bas = simdi_ms();
        for (j = 0; j < n; j++) {
            if (!hash_ekle(&hash, dugumler[j])) {
                hashTamam = 0;
                break;
            }
        }
        hashEklemeMs = simdi_ms() - bas;

        bas = simdi_ms();
        for (j = 0; j < n; j++) {
            (void)kayit_ara(kayitlar, anahtarlar[j]);
        }
        listeAramaMs = simdi_ms() - bas;

        bas = simdi_ms();
        for (j = 0; j < n; j++) {
            (void)agac_ara(agac, anahtarlar[j]);
        }
        agacAramaMs = simdi_ms() - bas;

        bas = simdi_ms();
        for (j = 0; j < n; j++) {
            (void)hash_ara(&hash, anahtarlar[j]);
        }
        hashAramaMs = simdi_ms() - bas;

        if (!hashTamam) {
            printf("Bellek yetersiz, hash olcumu tamamlanamadi.\n");
        }
        if (!agacTamam) {
            printf("Bellek yetersiz, agac olcumu tamamlanamadi.\n");
        }
        printf("%d;%.3f;%.3f;%.3f;%.3f;%.3f;%.3f;%.3f;%.3f;%.3f;%d;%.3f;%.3f\n",
               n, mergeMs, quickMs, heapMs, insertionMs, ikiliMs,
               listeEklemeMs, listeAramaMs, agacEklemeMs, agacAramaMs,
               agac_yukseklik(agac), hashEklemeMs, hashAramaMs);
        if (csv != NULL) {
            fprintf(csv, "%d;%.3f;%.3f;%.3f;%.3f;%.3f;%.3f;%.3f;%.3f;%.3f;%d;%.3f;%.3f\n",
                    n, mergeMs, quickMs, heapMs, insertionMs, ikiliMs,
                    listeEklemeMs, listeAramaMs, agacEklemeMs, agacAramaMs,
                    agac_yukseklik(agac), hashEklemeMs, hashAramaMs);
        }

        hash_serbest(&hash);
        agac_serbest(agac);
        kayit_serbest(kayitlar);
        free(dugumler);
        free(anahtarlar);
        free(dizi1);
        free(dizi2);
        free(dizi3);
        free(dizi4);
    }
    if (csv != NULL) {
        fclose(csv);
        printf("Olcumler %s dosyasina yazildi.\n", CIKTI_CSV);
    }
}
