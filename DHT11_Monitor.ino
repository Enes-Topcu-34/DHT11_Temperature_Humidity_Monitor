/*
 * TEMP MONITOR
 * ------------------------------------------------------------
 * Kart      : Arduino Uno
 * Sensör    : DHT11 (sıcaklık + nem)
 * Ekran     : SH1106 OLED 128x64 (I2C, adres 0x3C)
 * Çıkışlar  : LED ve buzzer (sıcaklık limiti aşılınca alarm)
 *
 * Bağlantılar:
 *   DHT11 data -> D3
 *   LED        -> D2 (seri dirençle)
 *   Buzzer     -> D12
 *   OLED SDA   -> A4
 *   OLED SCL   -> A5
 *
 * Gerekli kütüphaneler (Kütüphane Yöneticisi'nden):
 *   - Adafruit GFX Library
 *   - Adafruit SH110X
 *   - DHT sensor library (Adafruit)
 *   - Adafruit Unified Sensor
 *
 * Not: Arduino Uno'nun SRAM'i sadece 2 KB. OLED tamponu 1 KB yer
 * kaplıyor. Bu yüzden metinler F() makrosuyla flash belleğe alındı.
 */

#include <Wire.h>              // I2C haberleşme kütüphanesi (OLED için)
#include <Adafruit_GFX.h>      // Ekrana yazı/şekil çizme kütüphanesi
#include <Adafruit_SH110X.h>   // SH1106 OLED sürücüsü
#include <DHT.h>               // DHT11 sensör kütüphanesi

#define BUZZER 12              // Buzzer'ın bağlı olduğu pin
#define LED 2                  // LED'in bağlı olduğu pin
#define DHTPIN 3               // DHT11 data pininin bağlı olduğu pin
#define DHTTYPE DHT11          // Kullanılan sensör modeli

const float TEMP_LIMIT = 30.0; // Alarm sıcaklık limiti (°C)

DHT dht(DHTPIN, DHTTYPE);                          // DHT sensör nesnesi (pin ve model ile)
Adafruit_SH1106G display(128, 64, &Wire, -1);      // OLED nesnesi (128x64, I2C, reset pini yok)

void setup() {
  Serial.begin(9600);          // Seri monitörü 9600 baud ile başlat

  pinMode(LED, OUTPUT);        // LED pinini çıkış yap
  pinMode(BUZZER, OUTPUT);     // Buzzer pinini çıkış yap

  dht.begin();                 // DHT11 sensörünü hazırla

  delay(250);                  // OLED'in güç aldıktan sonra açılması için kısa bekleme
  if (!display.begin(0x3C, true)) {              // OLED'i 0x3C adresiyle başlat
    Serial.println(F("Oled Bulunamadi"));        // Başlamazsa seri monitöre hata yaz
    while (1) delay(10);                         // Programı burada durdur
  }
  display.setTextColor(SH110X_WHITE);            // Yazı rengini beyaz yap (tek renkli ekran)

  // ---- Açılış ekranı ----
  display.clearDisplay();      // Ekran tamponunu temizle
  display.setTextSize(2);      // Yazı boyutunu 2 yap (büyük)
  display.setCursor(15, 10);   // İmleci x=15, y=10 konumuna al
  display.print(F("TEMP"));    // Birinci satır
  display.setCursor(15, 35);   // İmleci alt satıra al
  display.print(F("MONITOR")); // İkinci satır
  display.display();           // Tampondaki içeriği ekrana gönder
  delay(3000);                 // Açılış ekranı 3 saniye kalsın
}

void loop() {
  float t = dht.readTemperature();   // Sıcaklığı oku (°C)
  float h = dht.readHumidity();      // Nemi oku (%)

  // Okunan değerleri seri monitöre yazdır
  Serial.print(F("Sicaklik: "));
  Serial.println(t);
  Serial.print(F("Nem: "));
  Serial.println(h);

  // Sensörden geçerli veri gelmediyse (isnan = sayı değil)
  if (isnan(t) || isnan(h)) {
    Serial.println(F("Sensor hatasi"));      // Seri monitöre hata yaz
    display.clearDisplay();                  // Ekranı temizle
    display.setTextSize(1);                  // Küçük yazı boyutu
    display.setCursor(0, 20);                // Konumlandır
    display.print(F("SENSOR ERROR"));        // Ekrana hata mesajı yaz
    display.display();                       // Ekrana gönder
    delay(1000);                             // 1 saniye bekle
    return;                                  // loop'un kalanını atla, baştan başla
  }

  bool alarm = (t >= TEMP_LIMIT);    // Sıcaklık limite eşit veya büyükse alarm = true

  digitalWrite(LED, alarm);          // Alarm varsa LED yanar, yoksa söner
  if (alarm) tone(BUZZER, 1000);     // Alarm varsa buzzer 1000 Hz ile öter
  else noTone(BUZZER);               // Alarm yoksa buzzer susar

  // ---- Ekranı çiz ----
  display.clearDisplay();                    // Önceki görüntüyü temizle
  display.setTextSize(1);                    // Küçük yazı boyutu
  display.setTextColor(SH110X_WHITE);        // Yazı rengi beyaz

  display.setCursor(0, 0);                   // Sol üst köşe
  display.print(F("SICAKLIK"));              // Başlık yazısı

  display.setTextSize(2);                    // Değer için büyük yazı
  display.setCursor(0, 12);                  // Başlığın altı
  display.print(t, 1);                       // Sıcaklığı 1 basamak ondalıkla yaz
  display.print(F(" C"));                    // Birimi ekle

  display.setTextSize(1);                    // Tekrar küçük yazı
  display.setCursor(0, 38);                  // Nem başlığı konumu
  display.print(F("NEM"));                   // Başlık yazısı

  display.setTextSize(2);                    // Değer için büyük yazı
  display.setCursor(0, 48);                  // Başlığın altı
  display.print(h, 0);                       // Nemi ondalıksız yaz
  display.print(F(" %"));                    // Yüzde işareti

  // Alarm varsa ekranın sağ üstüne uyarı yaz
  if (alarm) {
    display.setTextSize(1);                  // Küçük yazı
    display.setCursor(90, 0);                // Sağ üst konum
    display.print(F("SICAK"));               // Uyarı yazısı
    Serial.println(F("ALARM!"));             // Seri monitöre de alarm bilgisi yaz
  }

  display.display();   // Hazırlanan tüm içeriği ekrana gönder
  delay(1000);         // 1 saniye bekle, sonra yeniden ölç
}
