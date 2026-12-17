HASTANE HASTA SIRA VE BEKLEME SİSTEMİ
BLG203 Veri Yapıları Dönem Projesi - Final Teslimi
Öğrenci : Cengiz KILIÇ (251205027)
Bölüm   : Yapay Zekâ ve Makine Öğrenmesi
Teslim  : 18.12.2026

1. İÇERİK
- kaynak_kod/ : C kaynak dosyaları (21 dosya, 11 modül)
- veri/       : hastalar.csv (1200 kayıt), demo_hastalar.csv (6 kayıt),
                poliklinik_graf.csv (10 poliklinik, 12 bağlantı), veri_uret.py
- Rapor.pdf   : teknik rapor
- Sunum.pptx  : proje sunumu
- README.txt  : bu dosya

2. DERLEME
Derleyici : GCC (TDM-GCC 9.2.0, 64 bit)
IDE       : Embarcadero Dev-C++ 6.3 (gcc 9.2.0)
Git Bash veya PowerShell, ZIP kök klasöründe (README.txt ile aynı yerde):

  gcc -std=c11 -Wall -Wextra -O2 -o hastane kaynak_kod/*.c

Windows komut isteminde (cmd.exe) joker karakter genişlemediği için
dosyalar açıkça yazılır, tek satır:

  gcc -std=c11 -Wall -Wextra -O2 -o hastane.exe kaynak_kod\hasta.c kaynak_kod\agac.c kaynak_kod\hash.c kaynak_kod\kuyruk.c kaynak_kod\yigit.c kaynak_kod\dairesel.c kaynak_kod\graf.c kaynak_kod\siralama.c kaynak_kod\trie.c kaynak_kod\dosya.c kaynak_kod\main.c

Derleme 0 uyarı, 0 hata ile tamamlanır. Hazır veri yapısı kütüphanesi
kullanılmamıştır; yalnızca standart C kütüphanesi vardır.

3. ÇALIŞTIRMA
Programı ZIP kök klasöründe çalıştırın; veri yolu veri/... biçimindedir.
Windows komut isteminde programı hastane.exe (gerekirse .\hastane.exe) diye çağırın.

  hastane                        : veri/hastalar.csv (1200 kayıt) yüklenir
  hastane veri/demo_hastalar.csv : 6 kayıtlık demo dosyası yüklenir
  hastane --benchmark            : performans ölçümü yapılır, sonuçlar
                                   ekrana ve benchmark.csv dosyasına yazılır

Veri dosyası bulunamazsa program çökmez; uyarı yazar ve boş kayıtla açılır.
Program çıkışta (0) güncel kayıtları aynı CSV dosyasına geri yazar.

4. MENÜ
-- Bağlı liste --
 1) Hasta ekle (basa / sona / araya)
 2) Hasta sil
 3) Kayıtları liste sırasında göster
 4) Son işlemi geri al (yığıt)
-- Arama ve ağaç --
 5) Numaraya göre ara (hash tablosu)
 6) Numaraya göre ara (ikili arama ağacı)
 7) Sıralı listele (inorder)
 8) Ağaç dolaşması (preorder / postorder)
 9) Ağacı ekrana çiz
10) Hash tablosu istatistiği
-- Muayene sırası --
11) Sıraya hasta ekle (kuyruk)
12) Sıradaki hastayı çağır
13) Muayeneyi bitir
14) Muayene sırasını göster
15) Nöbetçi poliklinik turu (dairesel liste)
-- Poliklinik sevk ağı --
16) BFS dolaşması
17) DFS dolaşması
18) En kısa sevk yolu (Dijkstra)
-- Sıralama, arama ve trie --
19) Sırala ve ikili arama yap (merge / quick / heap / insertion)
20) Performans ölçümü
21) Hasta adı önekine göre ara (trie)
 0) Çıkış

5. VERİ BİÇİMLERİ
Hasta dosyası (hastalar.csv, demo_hastalar.csv):
  tc;ad;yas;poliklinik;durum
  30001;Ayse Yilmaz;54;Dahiliye;0
  durum: 0 bekliyor, 1 muayenede

Poliklinik sevk ağı (poliklinik_graf.csv):
  kaynak;hedef;mesafe
  Dahiliye;Kardiyoloji;120
  Mesafe metre cinsindendir, kenarlar iki yönlüdür.

6. VERİ YAPILARI VE MODÜLLER
- hasta.c/.h    : tek yönlü bağlı liste (başa, sona, araya ekleme, silme, arama)
- agac.c/.h     : ikili arama ağacı (ekleme, arama, silme, 3 dolaşma, çizim)
- hash.c/.h     : ayrı zincirlemeli hash tablosu (10007 kova, ekleme, silme, arama)
- kuyruk.c/.h   : muayene bekleme sırası (FIFO kuyruk)
- yigit.c/.h    : son işlemi geri alma yığıtı (undo)
- dairesel.c/.h : nöbetçi poliklinik dairesel bağlı listesi
- graf.c/.h     : komşuluk listesi, BFS, DFS, Dijkstra
- siralama.c/.h : merge sort, quick sort, heap sort, insertion sort, ikili arama
- trie.c/.h     : çocuk-kardeş trie, hasta adı önek araması (düğüm 24 B)
- dosya.c/.h    : CSV okuma/yazma, bozuk satır ve eksik dosya denetimi
- main.c        : menü, giriş doğrulama, demo akışları, performans ölçümü

7. TEST
- 1200 kayıtlık hastalar.csv ile açılış, arama ve sıralama denendi.
- Hatalı girişler (harf, taşma, negatif numara, boş ad, geçersiz menü)
  programı çökertmedi; uyarı verip menüye döndü.
- Eksik veri dosyası senaryosu denendi; program boş kayıtla açıldı.
- Kayıt ekleme (başa/sona/araya), silme ve geri alma ağaç, hash ve kuyrukla
  tutarlı çalıştı. Kuyrukta bekleyen hasta silinip geri alınırsa sıradaki ve
  listedeki eski yerine döner, muayenedeki hastanın durumu korunur.
- Bozuk satır denetimi: eksik veya fazla alan, uzun satır, boş ad, boş veya
  geçersiz numara, 0-130 dışı yaş, 0/1 dışı durum ve tekrar eden numara
  reddedilir; uyarı yazılır.
- Trie: ad ağacı dosya yüklendikten sonra ve her ekleme, silme, geri alma
  işleminden sonra bağlı listeden yeniden kuruldu. Menü 21'de "Me" ve "A"
  önekleri denendi; büyük/küçük harf farkı olmadan eşleşen hasta sayısı,
  adlar ve düğüm sayısı doğru yazıldı.
- Sıralama: menü 19'da merge, quick, heap ve insertion sort sonuçlarının aynı
  olduğu program tarafından doğrulandı. 1000, 10000 ve 100000 kayıt için üç
  kez ölçüm alındı; ortancalar merge 2,135 ms, quick 5,319 ms, heap 7,130 ms,
  insertion 672,829 ms oldu.
- Ölçüm: 20 numaralı menü ya da "hastane --benchmark" komutu sonuçları
  çalışma klasöründeki benchmark.csv dosyasına yazar. Raporun Deneysel
  Sonuçlar bölümünde üç çalıştırmanın ortanca değerleri ve tablo ile
  grafikler yer alır.
- Bellek denetimi: MSVC AddressSanitizer ile demo, 1200 kayıt, bozuk CSV,
  eksik dosya ve ölçüm oturumlarında bellek hatası görülmedi. MSVC CRT
  sızıntı denetimi sızıntı bildirmedi. Trie ve dört sıralamadan sonra
  demo, 1200 kayıt ve ölçüm oturumları tekrarlandı; sonuç değişmedi.

8. VİDEO BAĞLANTISI
Ders sorumlusu ekran kaydı videosunu sınıf grubunda iptal etti. Bu nedenle
projede video bağlantısı bulunmamaktadır.

9. YAPAY ZEKÂ KULLANIMI
Geliştirme sürecinde Freebuff AI aracından destek alınmıştır. Kullanılan
konular ve amaçlar raporun "Yapay Zekâ Kullanım Beyanı" bölümünde açıkça
yazılmıştır.
