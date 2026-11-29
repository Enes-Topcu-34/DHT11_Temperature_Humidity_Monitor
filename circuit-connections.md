Devre Bağlantıları ve Açıklaması

1. Genel Bakış

Bu projede Arduino UNO, DHT11 sıcaklık ve nem sensörü, SH1106 OLED ekran, LED ve buzzer kullanılmıştır.

DHT11 sensörü ortam sıcaklığını ve nem oranını ölçerken, Arduino UNO bu verileri işleyerek OLED ekrana aktarır. Sıcaklık belirlenen sınır değerini aştığında LED ve buzzer aracılığıyla uyarı sistemi devreye girer.

2. Pin Bağlantıları

Bileşen

Bileşen Pini

Arduino UNO

DHT11

DATA

D3

DHT11

VCC

5V

DHT11

GND

GND

OLED SH1106

SDA

A4

OLED SH1106

SCL

A5

OLED SH1106

VCC

5V

OLED SH1106

GND

GND

LED

Anot (+)

D2

LED

Katot (-)

GND (direnç üzerinden)

Buzzer

(+)

D12

Buzzer

(-)

GND

3. Devre Açıklaması

DHT11 Sıcaklık ve Nem Sensörü

DHT11 sensörü ortam sıcaklığını ve bağıl nem oranını ölçer. Ölçülen veriler DATA pini üzerinden Arduino UNO'ya dijital olarak iletilir.

SH1106 OLED Ekran

OLED ekran, ölçülen sıcaklık ve nem değerlerinin kullanıcıya gösterilmesini sağlar. Arduino UNO ile I2C haberleşme protokolü üzerinden iletişim kurar.

SDA: Veri hattı

SCL: Saat sinyali hattı

LED Uyarı Sistemi

LED, sıcaklık belirlenen eşik değerini aştığında görsel uyarı vermek amacıyla kullanılır. LED'in akımını sınırlamak için uygun bir seri direnç kullanılır.

Buzzer Uyarı Sistemi

Buzzer, sıcaklık sınırının aşılması durumunda sesli uyarı oluşturur. Arduino UNO'nun D12 dijital pini üzerinden kontrol edilir.

4. Çalışma Prensibi

Arduino UNO, DHT11 sensöründen sıcaklık ve nem verilerini okur.

Elde edilen veriler SH1106 OLED ekrana aktarılır.

Arduino, ölçülen sıcaklığı önceden belirlenen eşik değerle karşılaştırır.

Sıcaklık eşik değerini aştığında LED ve buzzer ile kullanıcı uyarılır.

Sıcaklık tekrar belirlenen sınırın altına düştüğünde uyarı sistemi kapatılır.

5. Haberleşme ve Kontrol

DHT11: Dijital veri haberleşmesi

SH1106 OLED: I2C haberleşmesi

LED: Dijital çıkış kontrolü

Buzzer: Dijital çıkış kontrolü

Not: Bağlantı tablosu projede kullanılan pin düzenine göre hazırlanmıştır.
