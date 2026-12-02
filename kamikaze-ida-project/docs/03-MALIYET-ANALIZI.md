# KAMİKAZE IDA - MALİYET ANALİZİ

## 1. ÖZET

| Kategori | Birim Maliyet | 5 Araç | Notlar |
|----------|---------------|--------|--------|
| Platform | $850,000 | $4,250,000 | Gövde, tahrik, temel sistemler |
| Sensörler | $350,000 | $1,750,000 | Radar, EO/IR, GNSS |
| Aviyonik | $200,000 | $1,000,000 | Bilgisayar, iletişim |
| Savaş Başlığı | $150,000 | $750,000 | 200 kg HE |
| Yazılım | - | $2,500,000 | ROS2 geliştirme |
| Entegrasyon | - | $1,000,000 | Sistem entegrasyonu |
| **TOPLAM** | **$1,550,000** | **$11,250,000** | **5 araçlık sürü** |

## 2. PLATFORM MALİYETLERİ

### 2.1 Gövde ve Yapı

| Bileşen | Birim Maliyet | Açıklama |
|---------|---------------|----------|
| Kompozit Gövde | $180,000 | Karbon fiber/kevlar hibrit |
| İç Yapı | $45,000 | Alüminyum iskelet |
| Su Geçirmezlik | $25,000 | Conta, kaplamalar |
| Montaj İşçiliği | $50,000 | 300 adam-saat |
| **Alt Toplam** | **$300,000** | |

### 2.2 Tahrik Sistemi

| Bileşen | Birim Maliyet | Açıklama |
|---------|---------------|----------|
| Dizel Motor | $85,000 | 400 HP denizcilik |
| Jet Tahrik | $120,000 | Waterjet sistemi |
| Yakıt Sistemi | $25,000 | 500L tank, pompalar |
| Soğutma | $15,000 | Deniz suyu soğutma |
| Şaft/Pervane | $35,000 | - |
| **Alt Toplam** | **$280,000** | |

### 2.3 Elektrik Sistemi

| Bileşen | Birim Maliyet | Açıklama |
|---------|---------------|----------|
| Jeneratör | $45,000 | 10 kW |
| Batarya Paketi | $35,000 | Li-Ion yedek |
| Güç Dağıtımı | $25,000 | PDU, kablolama |
| **Alt Toplam** | **$105,000** | |

### 2.4 Mekanik Alt Sistemler

| Bileşen | Birim Maliyet | Açıklama |
|---------|---------------|----------|
| Direksiyon | $35,000 | Hidrolik sistem |
| Süspansiyon | $20,000 | Şok sönümleme |
| Sensör Mast | $45,000 | Teleskopik, stabilize |
| **Alt Toplam** | **$100,000** | |

## 3. SENSÖR MALİYETLERİ

### 3.1 Navigasyon Sensörleri

| Sensör | Birim Maliyet | Referans |
|--------|---------------|----------|
| GNSS Alıcı | $25,000 | GNSS-KASK benzeri |
| INS | $65,000 | Fiber optik jiroskop |
| Derinlik Ölçer | $5,000 | - |
| Hız Logosu | $8,000 | Doppler |
| **Alt Toplam** | **$103,000** | |

### 3.2 Gözetleme Sensörleri

| Sensör | Birim Maliyet | Açıklama |
|--------|---------------|----------|
| Navigasyon Radarı | $85,000 | X-band, 20 NM |
| EO Kamera | $35,000 | Full HD, 30x zoom |
| IR Kamera | $75,000 | Cooled LWIR |
| Gimbal | $45,000 | 2-eksen stabilize |
| **Alt Toplam** | **$240,000** | |

### 3.3 Elektronik Destek

| Sensör | Birim Maliyet | Açıklama |
|--------|---------------|----------|
| ESM Alıcı | $55,000 | 2-18 GHz |
| AIS Alıcı | $5,000 | VHF |
| RF Yön Bulucu | $25,000 | - |
| **Alt Toplam** | **$85,000** | |

## 4. AVİYONİK MALİYETLERİ

### 4.1 Hesaplama Platformu

| Bileşen | Birim Maliyet | Açıklama |
|---------|---------------|----------|
| Ana Bilgisayar | $45,000 | Rugged, MIL-STD |
| GPU İşlemci | $25,000 | NVIDIA Jetson AGX |
| Yedek Bilgisayar | $20,000 | Hot standby |
| Veri Kayıt | $10,000 | SSD, 1 TB |
| **Alt Toplam** | **$100,000** | |

### 4.2 İletişim Sistemleri

| Bileşen | Birim Maliyet | Açıklama |
|---------|---------------|----------|
| VHF Telsiz | $8,000 | Denizcilik |
| Datalink | $45,000 | C/Ku band |
| Mesh Modem | $15,000 | Sürü iletişimi |
| Şifreleme | $25,000 | AES-256 |
| Antenler | $15,000 | - |
| **Alt Toplam** | **$108,000** | |

## 5. SAVAŞ BAŞLIĞI

| Bileşen | Birim Maliyet | Açıklama |
|---------|---------------|----------|
| HE Dolgu | $45,000 | 200 kg patlayıcı |
| Gövde | $35,000 | Fragmentasyon optimizeli |
| Tapa Sistemi | $55,000 | Çift modlu (darbe/yakınlık) |
| Güvenlik | $15,000 | Safe-arm mekanizması |
| **Alt Toplam** | **$150,000** | |

## 6. YAZILIM GELİŞTİRME

### 6.1 ROS2 Geliştirme Maliyetleri

| Paket | Adam-Ay | Maliyet | Açıklama |
|-------|---------|---------|----------|
| kamikaze_ida_msgs | 2 | $40,000 | Mesaj tanımları |
| kamikaze_ida_navigation | 6 | $120,000 | GPS/INS füzyon |
| kamikaze_ida_perception | 8 | $160,000 | Sensör füzyon |
| kamikaze_ida_swarm | 12 | $240,000 | Sürü algoritmaları |
| kamikaze_ida_guidance | 10 | $200,000 | PN rehberlik |
| kamikaze_ida_bringup | 2 | $40,000 | Entegrasyon |
| **Alt Toplam** | **40** | **$800,000** | |

### 6.2 Simülasyon ve Test

| Faaliyet | Adam-Ay | Maliyet |
|----------|---------|---------|
| SITL Simülasyon | 8 | $160,000 |
| HIL Test | 6 | $120,000 |
| Deniz Testleri | 10 | $200,000 |
| Sertifikasyon | 6 | $120,000 |
| **Alt Toplam** | **30** | **$600,000** |

### 6.3 Altyapı ve Araçlar

| Kalem | Maliyet | Açıklama |
|-------|---------|----------|
| Geliştirme Ortamı | $50,000 | Workstation, lisanslar |
| Test Altyapısı | $200,000 | HIL setup |
| Simülasyon Lisansları | $100,000 | Gazebo, MATLAB |
| **Alt Toplam** | **$350,000** | |

### 6.4 Yazılım Toplam

| Kategori | Maliyet |
|----------|---------|
| ROS2 Geliştirme | $800,000 |
| Simülasyon/Test | $600,000 |
| Altyapı | $350,000 |
| Yedek (%30) | $525,000 |
| **TOPLAM** | **$2,275,000** |

## 7. SİSTEM ENTEGRASYONU

| Faaliyet | Maliyet | Açıklama |
|----------|---------|----------|
| Mekanik Entegrasyon | $300,000 | Sensör montajı, kablolama |
| Elektrik Entegrasyon | $200,000 | Güç, sinyal |
| Yazılım Entegrasyon | $250,000 | Node entegrasyonu |
| Test ve Doğrulama | $250,000 | Fabrika kabul testleri |
| **TOPLAM** | **$1,000,000** | |

## 8. OPERASYONEL MALİYETLER (YILLIK)

| Kalem | 5 Araç/Yıl | Açıklama |
|-------|------------|----------|
| Bakım | $500,000 | %10 birim maliyet |
| Yedek Parça | $300,000 | Kritik parçalar |
| Personel | $400,000 | 4 operatör, 2 teknisyen |
| Eğitim | $100,000 | Yıllık tazeleme |
| Yakıt | $50,000 | Test ve operasyon |
| Sigorta | $200,000 | - |
| **TOPLAM** | **$1,550,000/yıl** | |

## 9. 10 YILLIK TOPLAM SAHİP OLMA MALİYETİ

| Kategori | Maliyet |
|----------|---------|
| İlk Yatırım (5 araç) | $11,250,000 |
| Operasyonel (10 yıl) | $15,500,000 |
| Yükseltmeler | $3,000,000 |
| **TOPLAM** | **$29,750,000** |

## 10. KARŞILAŞTIRMALI ANALİZ

### 10.1 Benzer Sistemlerle Karşılaştırma

| Sistem | Birim Maliyet | Sürü (5) | Kaynak |
|--------|---------------|----------|--------|
| Kamikaze IDA (Bu proje) | $1,550,000 | $11,250,000 | Tahmin |
| ALBATROS-S (ASELSAN) | ~$2,000,000 | ~$15,000,000 | Tahmin |
| SANCAR (HAVELSAN) | ~$5,000,000 | - | SİDA, farklı konsept |
| Harpoon AShM | $1,500,000 | - | Tek kullanım füze |
| NSM | $2,500,000 | - | Tek kullanım füze |

### 10.2 Maliyet-Etkinlik

- Kamikaze IDA sürüsü (5 araç): $11.25M
- 5x Harpoon füzesi: $7.5M
- Ancak: Sürü saturasyon saldırısı ile CIWS etkinliğini %80+ düşürür
- ROI: Yüksek değerli hedeflere (fırkateyn+) karşı maliyet-etkin

## 11. RİSKLER VE BELİRSİZLİKLER

| Risk | Etki | Olasılık | Azaltma |
|------|------|----------|---------|
| Sensör tedarik gecikmesi | +%20 maliyet | Orta | Çoklu tedarikçi |
| Yazılım karmaşıklığı | +%30 maliyet | Yüksek | Artımlı geliştirme |
| Test başarısızlıkları | +%15 maliyet | Orta | Kapsamlı simülasyon |
| Döviz kuru | +/- %10 | Yüksek | Hedge |

**Not**: Tüm maliyetler tahminidir ve gerçek proje koşullarına göre değişebilir.
