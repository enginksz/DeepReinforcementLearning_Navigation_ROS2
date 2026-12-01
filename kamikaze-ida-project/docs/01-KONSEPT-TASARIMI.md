# Kamikaze IDA - İnsansız Su Üstü Deniz Aracı (USV)
## Konsept Tasarım Belgesi

**Proje Kodu:** KMK-IDA-001  
**Versiyon:** 1.0  
**Tarih:** Aralık 2026

---

## 1. YÖNETİCİ ÖZETİ

Kamikaze IDA, deniz üstü hedeflere karşı kullanılmak üzere tasarlanan, düşük maliyetli, yüksek hızlı ve otonom operasyon kabiliyetine sahip tek kullanımlık (expendable) insansız su üstü aracıdır (USV - Unmanned Surface Vehicle). Araç, asimetrik deniz savaşı konseptine uygun olarak, düşman gemilerine karşı etkili bir caydırıcılık ve saldırı kapasitesi sağlamayı hedeflemektedir.

---

## 2. MİSYON PROFİLİ

### 2.1 Birincil Misyonlar
- **Deniz Üstü Saldırı (Anti-Surface Warfare - ASuW):** Düşman savaş gemileri, lojistik destek gemileri ve ticari hedeflere karşı doğrudan çarpma/patlama saldırısı
- **Liman Savunması:** Kritik deniz üslerinin ve limanların savunması
- **Deniz Kontrolü:** Stratejik boğazlar ve dar su yollarının kontrolü

### 2.2 İkincil Misyonlar
- **Keşif ve Gözetleme:** Hedef tespiti ve koordinat iletimi
- **Mayın Tespit/İmha:** Uzaktan kontrollü mayın arama operasyonları
- **Aldatma Operasyonları:** Radar yansıtıcılar ile düşman savunma sistemlerini meşgul etme

### 2.3 Operasyonel Senaryo
```
Fırlatma → Otonom Seyir → Hedef Algılama → Hedef Kilitleme → Terminal Dalış → Çarpma
```

---

## 3. FİZİKSEL ÖZELLİKLER

### 3.1 Gövde Tasarımı

| Parametre | Değer |
|-----------|-------|
| Uzunluk | 4.5 - 5.5 m |
| Genişlik | 1.2 - 1.5 m |
| Derinlik (Draft) | 0.4 - 0.6 m |
| Toplam Ağırlık | 350 - 450 kg |
| Faydalı Yük Kapasitesi | 150 - 200 kg (patlayıcı) |
| Gövde Malzemesi | Karbon Fiber Takviyeli Polimer (CFRP) |
| Radar Kesit Alanı (RCS) | < 0.1 m² |

### 3.2 Gövde Geometrisi
- **Tip:** Deep-V gövde formu (deniz durumu toleransı için)
- **Baş Açısı:** 21-24°
- **Karina Tipi:** Çift kademeli (stepped hull)
- **Üst Yapı:** Düşük profilli, radar emici malzeme kaplı

### 3.3 Performans Özellikleri

| Parametre | Değer |
|-----------|-------|
| Maksimum Hız | 45-55 knot (83-102 km/s) |
| Seyir Hızı | 25-30 knot |
| Terminal Hız | 50+ knot |
| Menzil (Seyir Hızında) | 150-200 deniz mili |
| Menzil (Maksimum Hızda) | 80-100 deniz mili |
| Dayanıklılık | 6-8 saat (otonom mod) |
| Deniz Durumu Toleransı | Sea State 4 (1.25-2.5m dalga) |

---

## 4. TAHRİK SİSTEMİ

### 4.1 Ana Tahrik
- **Motor Tipi:** Yüksek performanslı dizel outboard motor
- **Güç:** 200-300 HP
- **Yakıt:** Dizel (JP-5/JP-8 uyumlu)
- **Yakıt Kapasitesi:** 120-150 litre
- **Pervane:** Yüksek hızlı, kavitasyona dayanıklı paslanmaz çelik

### 4.2 Alternatif Tahrik Seçenekleri
1. **Jet Tahrik:** Su jeti sistemi (düşük RCS, sessiz operasyon)
2. **Elektrik-Hibrit:** Yaklaşma fazında sessiz elektrik motoru
3. **Çift Motor:** Yedeklilik ve manevra kabiliyeti için

---

## 5. SAVAŞ BAŞLIĞI SİSTEMİ

### 5.1 Patlayıcı Yük
| Parametre | Değer |
|-----------|-------|
| Patlayıcı Tipi | Kompozit B veya PBXN-109 |
| Patlayıcı Miktarı | 150-200 kg |
| Zırh Delici Kabiliyeti | 50mm RHA eşdeğeri |
| Patlama Tipi | Şekilli yük (shaped charge) + Parça tesirli |

### 5.2 Fünye Sistemi
- **Birincil:** Temas fünyesi (piezoelektrik)
- **İkincil:** Manyetik yakınlık fünyesi
- **Yedek:** Zaman gecikmeli mekanik fünye
- **Güvenlik:** Çoklu güvenlik kilitleri (arming distance: 500m)

---

## 6. SENSÖR VE ALGILAMA SİSTEMLERİ

### 6.1 Navigasyon Sensörleri
| Sensör | Amaç |
|--------|------|
| GPS/GNSS (Çift Frekanslı) | Birincil konum belirleme |
| INS (IMU + Jiroskop) | GPS-reddedilen ortamlar |
| Doppler Hız Logu | Su altı hız ölçümü |
| Dijital Pusula | Yön belirleme |
| Lidar/Radar Altimetre | Deniz seviyesi ölçümü |

### 6.2 Hedef Algılama Sensörleri
| Sensör | Özellikler |
|--------|------------|
| Elektro-Optik/Kızılötesi (EO/IR) | Çift spektrum, 10+ km menzil |
| X-Band Deniz Radarı | Yüzey hedef tespiti, 20+ km |
| Pasif ESM Alıcısı | Radar emisyon tespiti |
| AIS Alıcısı | Ticari gemi tanımlama |
| Akustik Sensör Dizisi | Gemi motor sesi tespiti |

### 6.3 İletişim Sistemleri
| Sistem | Kullanım |
|--------|----------|
| UHF/VHF Radyo | Yakın mesafe komuta kontrol |
| SATCOM (Ku/Ka-Band) | Ufuk ötesi iletişim |
| Link-16/Link-22 Veri Bağı | NATO entegrasyonu |
| Mesh Network | Sürü operasyonları |
| LPI/LPD İletişim | Düşük tespit olasılıklı iletişim |

---

## 7. OTONOM OPERASYON MODLARİ

### 7.1 Operasyon Modları

1. **Manuel Kontrol (RC Mode)**
   - Operatör direkt kontrol
   - Menzil: Görüş hattı (10-15 km)
   - Kullanım: Test, kalibrasyonlar

2. **Yarı-Otonom (Semi-Autonomous)**
   - Waypoint navigasyonu
   - Operatör onaylı hedef seçimi
   - İnsan döngüde (Human-in-the-Loop)

3. **Tam Otonom (Fully Autonomous)**
   - AI tabanlı hedef tanıma
   - Otonom karar verme
   - İnsan döngüde veya döngü üzerinde

4. **Sürü Modu (Swarm Mode)**
   - Çoklu araç koordinasyonu
   - Dağıtık karar verme
   - Hedef paylaşımı

### 7.2 Otonomi Seviyeleri (SAE J3016 Adaptasyonu)

| Seviye | Tanım | Uygulama |
|--------|-------|----------|
| L0 | Otonom değil | Test modu |
| L1 | Sürücü yardımı | Rota takibi |
| L2 | Kısmi otonom | Engelden kaçınma |
| L3 | Koşullu otonom | Hedef tespiti |
| L4 | Yüksek otonom | Terminal rehberlik |
| L5 | Tam otonom | Sürü operasyonu |

---

## 8. HAYATTA KALMA VE ALDATMA SİSTEMLERİ

### 8.1 Düşük Gözlenebilirlik (Stealth)
- Radar emici malzeme (RAM) kaplama
- IR imza azaltma (soğutmalı egzoz)
- Akustik imza azaltma (susturucu, titreşim izolasyonu)
- Küçük fiziksel profil

### 8.2 Aktif Karşı Önlemler
- Chaff/Flare dispenseri
- Duman perdesi jeneratörü
- Elektronik karıştırma (ECM)
- Aldatıcı radar yansıtıcılar

### 8.3 Ek Özellikler
- Otomatik batırma (scuttle) sistemi
- Şifreli veri silme
- Self-destruct mekanizması

---

## 9. PLATFORM ENTEGRASYONU

### 9.1 Fırlatma Platformları
- Kara bazlı: Treyler/kamyon monteli rampa
- Gemi bazlı: Çeşitli savaş gemileri, amfibi gemiler
- Hava bazlı: Helikopter veya uçak ile taşıma (gelecek aşama)

### 9.2 Kontrol İstasyonu
- Taşınabilir Yer Kontrol İstasyonu (GCS)
- Gemi entegre CMS (Combat Management System)
- Merkezi Komuta Kontrol Merkezi

---

## 10. ÇEVRESEL KOŞULLAR

| Parametre | Değer |
|-----------|-------|
| Çalışma Sıcaklığı | -10°C ile +50°C |
| Depolama Sıcaklığı | -40°C ile +70°C |
| Nem | %0 - %100 (tuzlu su ortamı) |
| Tuz Spreyi Dayanımı | MIL-STD-810G |
| Şok/Titreşim | MIL-STD-810G |

---

## 11. YAŞAM DÖNGÜSÜ

| Aşama | Süre |
|-------|------|
| Depolama Ömrü | 10+ yıl (bakımlı) |
| Aktif Görev Süresi | Tek kullanım |
| Bakım Periyodu | 6 aylık kontrol |
| Batarya/Akü Ömrü | 2 yıl (değiştirilebilir) |

---

## 12. KARŞILAŞTIRMALI ANALİZ

| Özellik | Kamikaze IDA | Türk ULAQ | İran Shahed-136 (deniz) |
|---------|--------------|-----------|-------------------------|
| Uzunluk | 5m | 7m | 3.5m |
| Hız | 50 knot | 35 knot | 185 km/s (hava) |
| Menzil | 200 nm | 400 km | 2000 km |
| Faydalı Yük | 200 kg | 200 kg | 50 kg |
| Platform | USV | USV | UAV |
| Maliyet | $50-80K | >$2M | ~$20K |

---

*Belge Sonu - Konsept Tasarım v1.0*
