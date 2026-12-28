[<- WRÓĆ DO GŁÓWNEGO README](/README.md)
# ESP Robo 🤖

Repozytorium poświęcone robotowi, realizowanemu podczas drugiego półrocza zajęć Robocode. W tej części nauczymy się obsługiwać WiFi.

---
# 📦 Czego potrzebujemy?

Przed rozpoczęciem przygotuj:

- **ESP32** – mikrokontroler obsługujący Bluetooth Low Energy.
- **SimpleESPWiFi 1.x.x** – moja biblioteka dostępna w Arduino Library Registry. Jej składnia jest inspirowana bibliotekami szeregowymi, takimi jak `SoftwareSerial` czy `SimpleBleSerial` co dużo ułatwia prace.
- **Aplikacja ESP Robo na Androida** – umożliwia komunikację z ESP32 przez BLE/WiFi. Pobierz ją (app-debug.apk) z sekcji Releases tego repozytorium. [kliknij tutaj](https://github.com/OneDevelopmentPL/ESP_Robo/releases)

---

# Jak wgrać kod? Tutorial znajdziesz [tutaj](/JAK_WGRAC_KOD.md)

---

# 🚀 Jak rozpocząć pracę?

## 1. Instalacja biblioteki
Zainstaluj bibliotekę no chyba nie ma tu nic trudnego, nazwa to SimpleESPWiFi.

## 2. Pierwszy kod
```cpp
#include <SimpleESPWiFi.h>

SimpleESPWiFi wifi;
```
Od tej pory będziemy używać `wifi.` np. `wifi.begin(...)`.

## 3. Jak utworzyć AP (sieć WiFi z ESP32 + uruchomić serwer TCP do komunikacji, który pozwoli nam np. na wysyłanie i odbieranie liter/słów)
```cpp
#include <SimpleESPWifi.h>

SimpleESPWifi wifi;

void setup() {
  Serial.begin(9600); 
  wifi.begin("Nazwa", "12345678"); // wifi.begin( NAZWA SIECI, HASLO (min. 8 zankow) )
  delay(2000); // Dajemy trochę czasu na inicjalizacje
  Serial.println(wifi.getAPIP()); // otrzymamy wtedy IP, to IP będziemy musieli wprowadzić w aplikacji (jeśli nie wykryje ona sama)
}

void loop() {}
```
**JEŚLI CHCESZ TESTOWAĆ TO STÓJ!!! Najpierw doczytaj do końca ponieważ to nie jest juz takie proste jak w przypadku BLE!!!** [kliknij tutaj aby przekierować do części jak testować](https://github.com/OneDevelopmentPL/ESP_Robo/blob/main/wifi/README_WIFI.md#5-jak-połączyć-się-i-sprawdzic-czy-dziala)
## 4. Jak sprawdzać czy WiFi zostało utworzone pomyslnie
Czasami WiFi w ESP32 może się zawiesić, nie będziemy o tym wiedzieć i możemy się denerwować "CZEMU NIE POKAZUJE MI TEJ SIECI?!?!?!". Funkcja wifi.begin zwraca `true`, gdy siec zostanie pomyślnie utworzona, a `false` gdy nie zostanie pomyślnie utworzona. Korzystając z tego faktu możemy bardzo łatwo sprawdzić.
W funkcji `setup` zamiast samego `wifi.begin()` dodamy if:
```cpp
RESZTA KODU BEZ ZMIAN

void setup() {
  Serial.begin(9600); 
  if(wifi.begin("Nazwa", "12345678") == true) { // można również usunąć "== true", ale na potrzeby tego tutoriala zostawię
    Serial.println("Siec została pomyślnie utworzona");
    delay(2000);
    Serial.println(wifi.getAPIP());
  } 
  else {
    Serial.println("Siec nie została pomyślnie utworzona!"); 
    return;
  }
}

...
```
lub aby skrócić zapis możemy zrobić cos takiego:
```cpp
RESZTA KODU BEZ ZMIAN

void setup() {
  Serial.begin(9600); 
  if(wifi.begin("Nazwa", "12345678") != true) { // sprawdzamy jeśli siec NIE została utworzona zamiast sprawdzać czy została utworzona
    Serial.println("Siec nie została pomyślnie utworzona");
    return; // zatrzymujemy program
  }
  // kontynuujemy jeśli została utworzona
  delay(2000); 
  Serial.println(wifi.getAPIP());
}

...
```
**JEŚLI CHCESZ TESTOWAĆ TO STÓJ!!! Najpierw doczytaj do końca ponieważ to nie jest juz takie proste jak w przypadku BLE!!!** [kliknij tutaj aby przekierować do części jak testować](https://github.com/OneDevelopmentPL/ESP_Robo/blob/main/wifi/README_WIFI.md#5-jak-połączyć-się-i-sprawdzic-czy-dziala)
## 4. Jak pobierać i wysyłać stringi
No dobra, jak umiemy tworzyć siec, pobierać jej adres IP i sprawdzać czy została utworzona. Oto przykład z użyciem funkcji readText(), UWAGA - napisane w komentarzu
```cpp
#include <SimpleESPWifi.h>

SimpleESPWifi wifi;

void setup() {
  Serial.begin(9600);
  wifi.begin("Nazwa", "12345678");
  delay(2000);
  Serial.println(wifi.getAPIP()); // PAMIETAJ O TYM!!! PRZYDA NAM SIĘ POZNIEJ DO APLIKACJI
}

void loop() {
  if (wifi.available() > 0) { // ignorujemy puste znaki
    String received = wifi.readText(); // Odczytujemy tekst, UWAGA - tekst jest odczytywany wraz ze znakiem nowej linii ("\n"), czyli np. tak "F\n"
    if (received == "FORWARD") {
      // zrob cos, np jedz do przodu, tutaj możemy zrobić co chcemy
    }
  }
}
```
**JEŚLI CHCESZ TESTOWAĆ TO STÓJ!!! Najpierw doczytaj do końca ponieważ to nie jest juz takie proste jak w przypadku BLE!!!** [kliknij tutaj aby przekierować do części jak testować](https://github.com/OneDevelopmentPL/ESP_Robo/blob/main/wifi/README_WIFI.md#5-jak-połączyć-się-i-sprawdzic-czy-dziala)<br>
Jak teraz wysłać do aplikacji jakiś tekst... Robimy to z użyciem makra, dlaczego makro nie funkcja? nie wiem, jakoś tak wyszło... <br>(makro w C++ to fragment kodu zdefiniowany za pomocą dyrektywy #define, który przed właściwą kompilacją jest automatycznie wklejany przez preprocesor w każde miejsce w programie, gdzie użyto jego nazwy)
```cpp
#include <SimpleESPWifi.h>

SimpleESPWifi wifi; // [1.1]

void setup() {
  Serial.begin(9600);
  wifi.begin("Nazwa", "12345678");
  delay(2000);
  Serial.println(wifi.getAPIP());
}

void loop() {
  if (wifi.available() > 0) {
    String received = wifi.readText();
    if (received == "FORWARD") {
      // jesli otrzymane jest FORWARD to w tym przykladzie chcemy np. wyslac tekst "OTRZYMANO"
      SEND_TEXT(wifi, "OTRZYMANO"); // musimy przekazac makru, ze chcemy wyslac z tego obiektu i taki tekst, jeśli w [1.1] (jest komentarz obok, o ten fragment chodzi) masz np SimpleESPWiFi siec; to tu bedziesz musial uzyc SEND_TEXT(siec, "OTRZYMANO"); i uzywac siec.
    }
  }
  delay(5); // maly delay aby nie przeciazyc 
}
```
Jeśli jakiejś części nie rozumiesz to się mnie zapytaj :)

## 5. JAK POŁĄCZYĆ SIĘ I SPRAWDZIC CZY DZIALA
1. Wejdź do aplikacji pobranej wcześniej z Releases
2. Wybierz "WiFi"
3. Kliknij "jeszcze tego nie zrobiłem" jeśli jeszcze nie połączyłeś się z WiFi ESP
4. Przekieruje wtedy do ustawień WiFi, połącz się z ESP, wpisz hasło, które ustawiłeś
5. Jeśli się połączyłeś, kliknij strzałkę aby wrócić.
6. Wybierz "Już to zrobiłem".
7. Następnie na górze będzie "Połączenie z robotem" TAM:
8. Wpisz Adres IP (ten który wydrukował Serial po użyciu `Serial.println(wifi.getAPIP());` (jeśli się wypełniło samo to sprawdź czy się zgadzają)
9. W pole Port TCP wpisz 23 (jeśli się nie wypełniło samo)
10. Kliknij "Połącz", jeśli pojawi się błąd to kliknij ten przycisk jeszcze raz, to mały błąd aplikacji, ale już trudno.
11. W zakładce Komendy możesz zmieniać komendy np zamiast F dać FORWARD czy na odwrót lub dodać własne przyciski
12. W zakładce Steruj masz pilota do sterowania, który po przytrzymaniu wysyła komendę jazdy a po puszczeniu wysyła STOP
13. W zakładce Tekst masz terminal, możesz wpisywać komendy i zobaczyć również jeśli odbierze jakąś
14. Jeśli masz jakieś pytania to możesz się mnie zapytać

W NASTĘPNEJ CZĘŚCI POSTAWIMY WŁASNY SERWER HTML!!!
