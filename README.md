# DHT11_Temperature_Humidity_Monitor
Arduino-based temperature and humidity monitoring system using DHT11, SH1106 OLED display, LED and buzzer alerts.




# Sıcaklık Monitörü

Bu proje, Arduino Uno aracılığıyla yapılmış basit bir sıcaklık ve nem izleme sistemidir.

DHT11 sensörün ortamın sıcaklığı ve nem değeri ölçer, sonuçlar SH1106 OLED yerde
verilir ve seri monitöre yazdırılır. Sıcaklık 30 °C ve üzerine geldiğinde
LED yanar, sesli uyarıyı geciktirir ve ekranda "SICAK" uyarısı belirir.

## Özellikler
- Anlık sıcaklık ve nem görüntüleri (1 değerleri bir güncellenir)
- OLED ekranda değerlerin gösterimi
- Sıcaklık limiti aşılınca LED, buzzer ve ekran uyarısı
- Sensör okuma hatalarında ekranda "SENSÖR HATASI" mesajı
- Seri monitörden değerlerin takibi

## Nasıl Çalışır?
1. Arduino açılınca ekranda 3 saniye "SICAKLIK MONİTÖRÜ" yazar.
2. Her saniye DHT11'den sıcaklık ve nem verisi alır.
3. Değerler izleme ve seri monitöre sahiptir.
4. Sıcaklık 30 °C'ye eşitlenir veya büyükse alarm devreye girer.
5. Alarm limitini koddaki `TEMP_LIMIT` değerini değiştirerek ayarlayabilirsin.

## Notlar
- Arduino Uno'nun belleği (SRAM) sınırlı olduğu için kodda metinler `F()` makrosuyla
  flash belleğe alınmıştır.
- OLED ekran adresi `0x3C` olarak ayarlıdır. Ekranın farklıysa kodunu değiştirin.
