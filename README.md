# Hastane Hasta Sıra ve Bekleme Sistemi

BLG203 Veri Yapıları dönem projesi · Final teslimi  
Cengiz Kılıç · 251205027  
İstanbul Rumeli Üniversitesi · Yapay Zekâ ve Makine Öğrenmesi

C11 ile yazılmış, konsol tabanlı hasta kayıt, muayene sırası ve poliklinik sevk
uygulaması. Harici kütüphane ve hazır veri yapısı kullanılmadı.

**Depo:** https://github.com/turuncuzebra/blg203-hastane-sira

## İçerik

| Öğe | Açıklama |
|---|---|
| `kaynak_kod/` | 19 dosya, 10 modül, 2493 satır C11 kaynağı |
| `veri/` | hastalar.csv (1200 kayıt), demo_hastalar.csv (6 kayıt), poliklinik_graf.csv (10 poliklinik, 12 bağlantı), veri_uret.py |
| `README.txt` | Derleme, çalıştırma, menü ve veri biçimleri kılavuzu |
| `Rapor.pdf` | Teknik rapor, kapak + 14 içerik sayfası (15 sayfa) |
| `Sunum.pptx` | 12 slaytlık final sunumu |

Teslim paketi masaüstündeki `proje ödevleri uzeme yüklenecekler` klasöründe ZIP olarak durur.

## Yedi zorunlu gereksinim

| # | Gereksinim | Modül | Projedeki görevi |
|---|---|---|---|
| 1 | Bağlı liste | `hasta.c/.h` | Hasta kayıt defteri, başa/sona/araya ekleme, silme, arama |
| 2 | Yığıt ve kuyruk | `yigit.c/.h`, `kuyruk.c/.h` | Son işlemi geri alma, muayene bekleme sırası |
| 3 | İkili arama ağacı | `agac.c/.h` | Numaraya göre arama, silme, üç dolaşma, çizim |
| 4 | Hash tablosu | `hash.c/.h` | 10007 kovalı zincirleme, arama, silme, istatistik |
| 5 | Graf | `graf.c/.h` | Poliklinik sevk ağı, BFS, DFS, Dijkstra |
| 6 | Sıralama ve arama | `siralama.c/.h` | Merge sort, insertion sort, ikili arama |
| 7 | Dosya işlemleri | `dosya.c/.h` | CSV okuma/yazma, satır doğrulama, eksik dosya |

Ek yapı: nöbetçi poliklinik turu için dairesel bağlı liste (`dairesel.c/.h`).
`main.c` menü, giriş doğrulama, akışlar ve performans ölçümünü içerir.

## Derleme ve çalıştırma

Git Bash veya PowerShell, proje kök klasöründe:

```
gcc -std=c11 -Wall -Wextra -O2 -o hastane kaynak_kod/*.c
```

Windows komut isteminde (`cmd.exe`) dosyalar açıkça yazılır:

```
gcc -std=c11 -Wall -Wextra -O2 -o hastane.exe kaynak_kod\hasta.c kaynak_kod\agac.c kaynak_kod\hash.c kaynak_kod\kuyruk.c kaynak_kod\yigit.c kaynak_kod\dairesel.c kaynak_kod\graf.c kaynak_kod\siralama.c kaynak_kod\dosya.c kaynak_kod\main.c
```

Derleyici: GCC (TDM-GCC 9.2.0, 64 bit). IDE: Embarcadero Dev-C++ 6.3.
Derleme 0 uyarı ve 0 hata verir.

```
hastane                          veri/hastalar.csv (1200 kayıt) ile açılır
hastane veri/demo_hastalar.csv   6 kayıtlık demo dosyası ile açılır
hastane --benchmark              ölçüm yapar, benchmark.csv yazar
```

Program veri klasörünü çalışma dizinine göre arar, proje kökünde çalıştırılmalıdır.
Çıkışta (menü 0) kayıtlar aynı CSV dosyasına yazılır.

## Veri biçimleri

Hasta dosyası: `tc;ad;yas;poliklinik;durum` (durum 0 bekliyor, 1 muayenede).  
Graf dosyası: `kaynak;hedef;mesafe` (mesafe metre, yönsüz kenar).

Bozuk satırlar, eksik veya fazla alanlar, uzun satırlar ve tekrar eden numaralar
atlanır ve uyarı yazılır. Dosya yoksa program çökmez, boş kayıtla açılır.

## Ölçüm (`hastane --benchmark`)

Her boyut üç kez çalıştırılmış, tabloda ortanca (medyan) değerler vardır.
Ölçüm makinesi: 12. nesil Intel Core i7-12700H (14 çekirdek, 20 iş parçacığı,
2,3 GHz), 16 GB RAM, Windows 11, GCC 9.2.0 `-O2`.

| Kayıt | Merge (ms) | Insertion (ms) | Hash arama (ms) | BST arama (ms) | Liste arama (ms) | BST yüksekliği |
|---:|---:|---:|---:|---:|---:|---:|
| 1.000 | 0,021 | 0,072 | 0,001 | 0,017 | 1,013 | 17 |
| 10.000 | 0,164 | 6,610 | 0,032 | 0,388 | 148,165 | 26 |
| 100.000 | 1,615 | 668,632 | 0,947 | 10,712 | 30.403,870 | 59 |

## Notlar

- Kaynak dosyalar ASCII Türkçe içerir, belgeler tam Türkçe karakter kullanır.
- Video bağlantısı yoktur, ders sorumlusu ekran kaydını sınıf grubunda iptal etti.
  Bu durum README.txt içinde de yazılıdır.
- Geliştirmede Freebuff AI aracından destek alınmıştır. Kullanılan yerler ve amaçlar
  raporun "Yapay Zekâ Kullanım Beyanı" bölümünde açıkça yazılmıştır.
