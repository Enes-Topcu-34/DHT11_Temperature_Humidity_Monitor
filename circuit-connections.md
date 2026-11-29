# Devre Bağlantıları

## Kullanılan Bileşenler ve Pin Bağlantıları

- **Arduino UNO:** Ana kontrol kartı.
- **DHT11 Sensör:**
  - VCC → 5V
  - DATA → D3
  - GND → GND
- **SH1106 OLED Ekran (128x64):**
  - VCC → 5V
  - GND → GND
  - SDA → A4
  - SCL → A5
- **LED:**
  - Anot (+) → D2
  - Katot (-) → GND (seri direnç üzerinden)
- **Buzzer:**
  - (+) → D12
  - (-) → GND

## Devre Açıklaması

DHT11 sensörü ortam sıcaklığını ve nem oranını ölçerek elde ettiği verileri Arduino UNO'ya iletir.

Arduino, sensörden aldığı verileri SH1106 OLED ekrana aktararak sıcaklık ve nem değerlerini görüntüler.

Sıcaklık önceden belirlenen 20°C sınırını aştığında LED ve buzzer devreye girerek görsel ve sesli uyarı oluşturur.

Sıcaklık tekrar sınır değerin altına düştüğünde uyarı sistemi devre dışı kalır.

## Haberleşme

- DHT11: Dijital veri iletişimi
- SH1106 OLED: I2C haberleşmesi
- LED: Dijital çıkış
- Buzzer: Dijital çıkış

---
**Kontrol Kartı:** Arduino UNO  
**Sıcaklık Sensörü:** DHT11  
**Ekran:** SH1106 128x64 OLED
