# ESP Robo przez WiFi

[← Wróć do głównego README](README.md) · [Poradnik BLE](README_BLE.md)

Zobaczmy, jak połączyć aplikację z ESP32 przez WiFi, wysłać komendę i odebrać
odpowiedź. Nie musisz znać wcześniej TCP — wystarczy pamiętać, że telefon
najpierw łączy się z siecią ESP32, a potem z adresem IP i portem serwera.

## Przygotowanie

Potrzebujesz ESP32 z WiFi, Arduino IDE, biblioteki **SimpleESPWifi** oraz
aplikacji **ESP Robo** na Androida
([pobierz z Releases](https://github.com/OneDevelopmentPL/ESP_Robo/releases)).
W Arduino IDE znajdź bibliotekę `SimpleESPWifi` w Library Managerze. Aby użyć
makra `SEND_TEXT` z przykładu, zainstaluj aktualne archiwum
[`arduino-lib/SimpleESPWifi.zip`](arduino-lib/SimpleESPWifi.zip) przez
**Sketch → Include Library → Add .ZIP Library…**.

Na pierwsze uruchomienie unieś koła robota nad podłoże, jeśli program będzie
sterował silnikami.

## 1. Uruchom sieć i serwer

Wpisz nazwę sieci, hasło i port TCP na początku szkicu. `wifi.begin()` tworzy
punkt dostępowy WiFi i uruchamia serwer TCP. Jeśli wszystko się uda, wypiszemy
adres serwera w Serial Monitorze — później wpiszemy go w aplikacji.

```cpp
#include <SimpleESPWifi.h>

SimpleESPWifi wifi;
bool wifiReady = false;

const char* AP_SSID = "ESP-Robo";
const char* AP_PASSWORD = "12345678";
constexpr uint16_t TCP_PORT = 23;

void setup() {
    Serial.begin(115200);

    wifiReady = wifi.begin(AP_SSID, AP_PASSWORD, TCP_PORT);
    if (!wifiReady) {
        Serial.println("Nie udało się uruchomić WiFi i serwera TCP.");
        return;
    }

    Serial.print("Nazwa sieci: ");
    Serial.println(AP_SSID);
    Serial.print("Adres serwera: ");
    Serial.print(wifi.getAPIP());
    Serial.print(':');
    Serial.println(TCP_PORT);
}

void loop() {
    if (!wifiReady || wifi.available() == 0) {
        return;
    }

    const String command = wifi.readText();
    Serial.print("Odebrano: ");
    Serial.println(command);

    if (command == "FORWARD") {
        // W tym miejscu możesz uruchomić silniki.
        if (!SEND_TEXT(wifi, "ACK:FORWARD\n")) {
            Serial.println("Nie udało się wysłać odpowiedzi.");
        }
    } else if (command == "STOP") {
        // W tym miejscu zatrzymaj silniki.
        SEND_TEXT(wifi, "ACK:STOP\n");
    } else {
        SEND_TEXT(wifi, "ERR:UNKNOWN_COMMAND\n");
    }
}
```

Po wgraniu programu ustaw Serial Monitor na `115200`. Zobaczysz nazwę sieci i
adres, np. `192.168.4.1:23`. `AP_SSID` to nazwa, którą wybierzesz w ustawieniach
telefonu; `getAPIP()` zwraca adres IP. Hasło zabezpieczonej sieci musi mieć
co najmniej 8 znaków. Port możesz zmienić w `TCP_PORT`.

## 2. Co robi program?

W pętli `wifi.available()` sprawdza, czy przyszła kompletna komenda. Gdy
aplikacja wyśle `FORWARD`, biblioteka zbiera dane do znaku nowej linii (`\n`),
a `wifi.readText()` zwraca sam tekst komendy — bez końcowego znaku nowej linii.
Dlatego porównujemy z `"FORWARD"`, a nie z `"FORWARD\n"`.

Po rozpoznaniu komendy program może sterować silnikami i odsyła odpowiedź.
`SEND_TEXT(wifi, "ACK:FORWARD\n")` wysyła podany tekst przez aktywne połączenie
TCP. `ACK:FORWARD` to tylko przykładowa treść potwierdzenia; możesz wysłać np.
`"OK\n"`. Makro zwraca `false`, jeśli klient jest rozłączony albo zapis się nie
powiódł. `\n` dodajemy sami, bo makro wysyła tekst dokładnie w podanej postaci.

## 3. Połącz aplikację z robotem

Najpierw w ustawieniach WiFi telefonu wybierz `ESP-Robo` i wpisz hasło.
Jeśli Android poinformuje, że sieć nie ma dostępu do Internetu, pozostań z nią
połączony — do sterowania robotem Internet nie jest potrzebny.

Wróć do ESP Robo, wybierz **WiFi** i potwierdź, że telefon jest już w sieci
ESP32. Wpisz adres IP z Serial Monitora oraz port `23`, a następnie wybierz
**Połącz**. W zakładce **Tekst** wyślij `FORWARD`. Powinno zadziałać to tak:

1. Aplikacja wysyła komendę do ESP32.
2. Program wypisuje ją w Serial Monitorze.
3. ESP32 odsyła `ACK:FORWARD`, które pojawia się w konsoli aplikacji.

Domyślne komendy WiFi to `FORWARD`, `BACKWARD`, `LEFT`, `RIGHT` i `STOP`.
W zakładce **Komendy** możesz je zmienić. W zakładce **Steruj** przytrzymanie
kierunku wysyła komendę ruchu, a puszczenie przycisku wysyła `STOP`.

## Gdy nie działa

- **Nie widać sieci:** sprawdź komunikat po `wifi.begin()` oraz długość hasła.
- **Telefon jest w sieci ESP, ale aplikacja nie łączy się:** sprawdź adres IP
  i port. `wifi.begin()` uruchamia serwer TCP; samo `startAP()` tego nie robi.
- **ESP32 nie rozpoznaje komendy:** sprawdź jej pisownię i wielkość liter.
  Pamiętaj, że `readText()` zwraca tekst bez `\n`.
- **Aplikacja nie pokazuje odpowiedzi:** firmware musi ją wysłać przez
  `SEND_TEXT(...)`; samo odebranie komendy nie odsyła odpowiedzi.

Serwer SimpleESPWifi obsługuje jednego klienta TCP naraz. Komenda musi być
zakończona znakiem nowej linii, zanim pojawi się w `readText()`.
