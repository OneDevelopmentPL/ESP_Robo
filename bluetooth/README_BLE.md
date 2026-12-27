# ESP Robo przez Bluetooth LE

[← Wróć do głównego README](README.md) · [Poradnik WiFi](README_WIFI.md)

Tutorial, jak wgrać kod, znajdziesz [tutaj](/JAK_WGRAC_KOD.md).

W tym poradniku uruchomimy ESP32 jako urządzenie BLE, połączymy je z aplikacją
i wymienimy krótkie komendy. BLE pozwala przesyłać dane bez łączenia telefonu
z siecią WiFi ESP32.

## Co będzie potrzebne?

Przygotuj ESP32 obsługujące BLE, Arduino IDE, bibliotekę **SimpleBleSerial**
i aplikację **ESP Robo** na Androida
([pobierz z Releases](https://github.com/OneDevelopmentPL/ESP_Robo/releases)).
Nie każdy układ ESP32 obsługuje Bluetooth — na przykład ESP32-S2 go nie ma.

W Arduino IDE wyszukaj `SimpleBleSerial` w Library Managerze. Możesz też
skopiować folder [`arduino-lib/SimpleBleSerial`](arduino-lib/SimpleBleSerial)
do katalogu `Documents/Arduino/libraries` i ponownie uruchomić IDE.

## 1. Uruchom BLE na ESP32

Utwórz obiekt `SimpleBleSerial` i wywołaj `bt.begin("ESP-Robo")`. Podana nazwa
pojawi się na liście urządzeń w aplikacji. Callbacki poniżej służą tylko do
sprawdzenia połączenia — dzięki nim zobaczysz w Serial Monitorze, kiedy telefon
się połączy lub rozłączy.

```cpp
#include <SimpleBleSerial.h>

SimpleBleSerial bt;

void onConnected() {
    Serial.println("Telefon połączony");
}

void onDisconnected() {
    Serial.println("Telefon rozłączony");
}

void setup() {
    Serial.begin(9600);

    bt.onConnect(onConnected);
    bt.onDisconnect(onDisconnected);
    bt.begin("ESP-Robo");
}

void loop() {
}
```

Wgraj szkic i otwórz Serial Monitor z prędkością `9600`. W ESP Robo wybierz
**Bluetooth**, rozpocznij skanowanie i połącz się z `ESP-Robo`. Gdy w monitorze
pojawi się komunikat o połączeniu, ESP32 jest gotowe na dane.

## 2. Dodaj odbieranie komend i odpowiedź

`bt.available()` sprawdza, czy w buforze są dane, a `bt.readText()` pobiera
aktualny tekst. W aplikacji BLE domyślne przyciski wysyłają `F` (przód) i
`S` (stop), więc na nich oprzemy przykład. `trim()` usuwa ewentualne spacje
i końcowe znaki nowej linii.

Gdy ESP32 rozpozna komendę, `bt.sendText()` odeśle odpowiedź. Cały szkic
wygląda tak:

```cpp
#include <SimpleBleSerial.h>

SimpleBleSerial bt;

void onConnected() {
    Serial.println("Telefon połączony");
}

void onDisconnected() {
    Serial.println("Telefon rozłączony");
}

void setup() {
    Serial.begin(9600);

    bt.onConnect(onConnected);
    bt.onDisconnect(onDisconnected);
    bt.begin("ESP-Robo");
}

void loop() {
    if (bt.available() == 0) {
        return;
    }

    String command = bt.readText();
    command.trim();

    if (command == "F") {
        Serial.println("Otrzymano F — jedź do przodu");
        if (bt.isConnected()) {
            bt.sendText("ACK:F\n");
        }
    } else if (command == "S") {
        Serial.println("Otrzymano S — zatrzymaj się");
        if (bt.isConnected()) {
            bt.sendText("ACK:S\n");
        }
    } else {
        Serial.print("Otrzymano inną komendę: ");
        Serial.println(command);
    }
}
```

`bt.isConnected()` sprawdza, czy telefon nadal jest połączony. `ACK:F` i `ACK:S`
to zwykłe odpowiedzi tekstowe — możesz zmienić je np. na `"OK\n"`. Odpowiedzi
zobaczysz w zakładce **Tekst** aplikacji.

## 3. Przetestuj program

Połącz aplikację z `ESP-Robo`, a potem przejdź do **Steruj**. Przytrzymanie
przycisku kierunku wysyła `F`; puszczenie wysyła `S`. Sprawdź Serial Monitor:
powinien pokazać odebrane komendy. W zakładce **Tekst** pojawią się odpowiedzi
`ACK:F` i `ACK:S`.

Możesz też otworzyć zakładkę **Tekst** i wysłać ręcznie `F` lub `S`. Aplikacja
automatycznie wybiera kanał do zapisu i włącza odbiór powiadomień. Jeśli
korzystasz z urządzenia o innym profilu BLE, kanały można wybrać ręcznie.

## Krótko o przesyłanych danych

BLE przesyła bajty, nie gotowe wiadomości. Dla krótkich komend `F` i `S`
przykład jest wystarczający. Przy dłuższych tekstach dane mogą przyjść w kilku
częściach, dlatego warto ustalić separator, np. znak `\n`. Biblioteka dzieli
też dłuższy tekst wysyłany przez `sendText()` na mniejsze fragmenty.

Więcej przykładów znajdziesz w folderze
[`arduino-lib/SimpleBleSerial/examples`](arduino-lib/SimpleBleSerial/examples).
