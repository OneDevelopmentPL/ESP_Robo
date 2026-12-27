# ESP Robo przez WiFi

[← Wróć do głównego README](README.md) · [Poradnik BLE](README_BLE.md)

W tym poradniku uruchomimy punkt dostępowy na ESP32, połączymy z nim telefon
i wyślemy pierwsze komendy do robota. Pokażemy też, jak odesłać odpowiedź z
ESP32 do aplikacji.

## Co będzie potrzebne?

- Płytka ESP32 z obsługą WiFi.
- Biblioteka Arduino **SimpleESPWifi**.
- Aplikacja **ESP Robo** na Androida — [pobierz ją z Releases](https://github.com/OneDevelopmentPL/ESP_Robo/releases).
- Arduino IDE lub inne środowisko obsługujące biblioteki Arduino.

> Na pierwsze uruchomienie unieś koła robota nad podłoże. Dzięki temu przypadkowa
> komenda nie wprawi go w ruch.

## Zainstaluj bibliotekę

W Arduino IDE otwórz **Sketch → Include Library → Manage Libraries…** i wyszukaj
`SimpleESPWifi`. Jeśli chcesz użyć najnowszego kodu z tego repozytorium, możesz
zainstalować archiwum [`arduino-lib/SimpleESPWifi.zip`](arduino-lib/SimpleESPWifi.zip)
przez **Sketch → Include Library → Add .ZIP Library…**.

## Uruchom punkt dostępowy i serwer TCP

`begin()` tworzy sieć WiFi ESP32 i uruchamia serwer TCP. Domyślny port to `23`;
możesz podać własny jako trzeci argument.

```cpp
#include <SimpleESPWifi.h>

SimpleESPWifi wifi;

const char* AP_SSID = "ESP-Robo";
const char* AP_PASSWORD = "12345678";  // Hasło do zabezpieczonej sieci: co najmniej 8 znaków
constexpr uint16_t TCP_PORT = 23;

void setup() {
    Serial.begin(115200);

    if (!wifi.begin(AP_SSID, AP_PASSWORD, TCP_PORT)) {
        Serial.println("Nie udało się uruchomić punktu dostępowego i serwera TCP.");
        return;
    }

    Serial.print("Połącz telefon z siecią: ");
    Serial.println(AP_SSID);
    Serial.print("Adres serwera TCP: ");
    Serial.print(wifi.getAPIP());
    Serial.print(':');
    Serial.println(TCP_PORT);
}

void loop() {
}
```

Adres IP i port wpiszesz później w aplikacji. Nie trzeba dodawać opóźnienia
`delay(2000)` przed odczytem adresu — po udanym `begin()` możesz od razu użyć
`getAPIP()`.

## Odbierz komendę i odeślij odpowiedź

Aplikacja kończy komendy znakiem nowej linii. `available()` zwraca liczbę
kompletnych komend czekających w kolejce, a `readText()` pobiera jedną z nich.
Końcowy `\n` (i ewentualny `\r`) jest usuwany, więc porównuj np. z
`"FORWARD"`, a nie z `"FORWARD\n"`.

```cpp
#include <SimpleESPWifi.h>

SimpleESPWifi wifi;

void setup() {
    Serial.begin(115200);

    if (!wifi.begin("ESP-Robo", "12345678")) {
        Serial.println("Nie udało się uruchomić WiFi/TCP.");
        return;
    }

    Serial.print("Połącz się z ESP-Robo. Adres TCP: ");
    Serial.print(wifi.getAPIP());
    Serial.println(":23");
}

void loop() {
    if (wifi.available() == 0) {
        return;
    }

    const String command = wifi.readText();

    if (command == "FORWARD") {
        Serial.println("Otrzymano FORWARD");

        if (!SEND_TEXT(wifi, "ACK:FORWARD\n")) {
            Serial.println("Nie udało się odesłać odpowiedzi TCP.");
        }
    } else if (command == "STOP") {
        Serial.println("Otrzymano STOP");
        SEND_TEXT(wifi, "ACK:STOP\n");
    } else {
        SEND_TEXT(wifi, "ERR:UNKNOWN_COMMAND\n");
    }
}
```

Makro `SEND_TEXT(obiektWiFi, tekst)` wysyła tekst przez aktualne połączenie TCP.
Zwraca `true`, jeśli cały tekst został zapisany, i `false`, gdy klient jest
rozłączony lub zapis się nie powiedzie. Wysyła dokładnie podany tekst, dlatego
`"\n"` trzeba dopisać samodzielnie, jeśli chcesz zakończyć odpowiedź nową linią.

`ACK` oznacza „potwierdzenie”. `ACK:FORWARD` to po prostu treść odpowiedzi
zaproponowana w tym przykładzie — możesz użyć np. `"OK\n"`. Aplikacja nie wymaga
prefiksu `ACK:`.

## Połącz aplikację z ESP32

1. Wgraj program na ESP32 i otwórz **Serial Monitor**.
2. W ustawieniach WiFi telefonu połącz się z siecią `ESP-Robo`. Jeśli Android
   ostrzeże, że sieć nie ma dostępu do Internetu, pozostań z nią połączony.
3. Otwórz ESP Robo, wybierz **WiFi** i potwierdź, że telefon jest już połączony
   z siecią ESP.
4. W ekranie połączenia wpisz adres IP z Serial Monitora oraz port `23`
   (albo port podany w `begin()`), a następnie wybierz **Połącz**.
5. W zakładce **Tekst** wyślij `FORWARD`. W konsoli powinno pojawić się
   `ACK:FORWARD`.

W zakładce **Komendy** możesz zmienić komendy wysyłane przez aplikację. W
zakładce **Steruj** przytrzymanie kierunku wysyła komendę ruchu, a puszczenie
przycisku wysyła `STOP`.

## Gdy coś nie działa

- **Nie widać sieci ESP:** sprawdź wynik `wifi.begin()`, SSID i hasło. Hasło
  zabezpieczonej sieci powinno mieć co najmniej 8 znaków.
- **Aplikacja nie łączy się:** upewnij się, że telefon nadal jest połączony z
  WiFi ESP, a adres i port są zgodne z tymi z Serial Monitora.
- **ESP32 nie rozpoznaje komendy:** sprawdź wielkość liter i zakończenie
  wiadomości znakiem nowej linii. Komendy domyślne aplikacji to
  `FORWARD`, `BACKWARD`, `LEFT`, `RIGHT` i `STOP`.
- **Aplikacja nic nie odbiera:** firmware musi sam wysłać odpowiedź, np.
  `SEND_TEXT(wifi, "OK\n")`. Samo odebranie komendy przez ESP32 nie generuje
  odpowiedzi automatycznie.

Serwer TCP z tej biblioteki obsługuje jednego klienta naraz. Wywołanie
`wifi.begin()` uruchamia serwer TCP; samo `startAP()` go nie uruchamia.
