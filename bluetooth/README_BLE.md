# ESP Robo przez Bluetooth LE

[← Wróć do głównego README](README.md) · [Poradnik WiFi](README_WIFI.md)

Ten poradnik pokazuje podstawową komunikację między ESP32 a aplikacją ESP Robo
przez Bluetooth Low Energy (BLE): od uruchomienia urządzenia, przez odbieranie
komend, aż po wysyłanie odpowiedzi.

## Co będzie potrzebne?

- Płytka ESP32 obsługująca BLE. Nie każdy model to potrafi — na przykład
  ESP32-S2 nie ma Bluetooth.
- Biblioteka Arduino **SimpleBleSerial**.
- Aplikacja **ESP Robo** na Androida — [pobierz ją z Releases](https://github.com/OneDevelopmentPL/ESP_Robo/releases).
- Arduino IDE lub inne środowisko obsługujące biblioteki Arduino.

BLE to nie to samo co Bluetooth Classic. W tym projekcie używamy BLE.

> Na pierwsze uruchomienie unieś koła robota nad podłoże, jeśli program ma
> sterować silnikami.

## Zainstaluj bibliotekę

W Arduino IDE otwórz **Sketch → Include Library → Manage Libraries…** i wyszukaj
`SimpleBleSerial`. Możesz też skopiować folder
[`arduino-lib/SimpleBleSerial`](arduino-lib/SimpleBleSerial) do katalogu
bibliotek Arduino, zwykle `Documents/Arduino/libraries`, a potem ponownie
uruchomić IDE.

## Uruchom urządzenie BLE

Biblioteka rozpocznie reklamowanie urządzenia pod nazwą przekazaną do `begin()`.
Callbacki pozwolą zobaczyć w Serial Monitorze, kiedy telefon się połączy lub
rozłączy.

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
    Serial.begin(115200);

    bt.onConnect(onConnected);
    bt.onDisconnect(onDisconnected);
    bt.begin("ESP-Robo");

    Serial.println("Urządzenie BLE jest gotowe.");
}

void loop() {
}
```

Wgraj program, włącz Bluetooth w telefonie, otwórz ESP Robo i wybierz **Bluetooth**.
Rozpocznij skanowanie, wybierz `ESP-Robo` z listy i połącz się z urządzeniem.

## Odbieraj komendy i wysyłaj odpowiedź

`available()` zwraca liczbę bajtów czekających w buforze. `readText()` zwraca
całą aktualnie zbuforowaną treść i czyści bufor. Poniższy przykład obsługuje
krótkie komendy `FORWARD` i `STOP`, a następnie odsyła odpowiedź do aplikacji.

```cpp
#include <SimpleBleSerial.h>

SimpleBleSerial bt;

void setup() {
    Serial.begin(115200);
    bt.begin("ESP-Robo");
}

void loop() {
    if (bt.available() == 0) {
        return;
    }

    String command = bt.readText();
    command.trim();

    if (command == "FORWARD") {
        Serial.println("Otrzymano FORWARD");

        if (bt.isConnected()) {
            bt.sendText("ACK:FORWARD\n");
        }
    } else if (command == "STOP") {
        Serial.println("Otrzymano STOP");

        if (bt.isConnected()) {
            bt.sendText("ACK:STOP\n");
        }
    }
}
```

`ACK` to zwykły tekst oznaczający potwierdzenie — możesz zastąpić go np.
`"OK\n"`. Aplikacja wyświetli odpowiedź w konsoli tekstowej. W BLE dane trafiają
do aplikacji przez powiadomienia (notifications) charakterystyki TX; przy
połączeniu aplikacja konfiguruje odbiór automatycznie. Jeśli urządzenie używa
własnego profilu GATT, kanały zapisu i odbioru można wybrać w zakładce **Tekst**.

## Co warto wiedzieć o danych BLE?

BLE przesyła bajty, a nie gotowe wiadomości. `available()` liczy bajty, nie
wiadomości, a dłuższy tekst może dotrzeć w kilku fragmentach. Podobnie kilka
krótkich zapisów może być dostępnych razem. Powyższy przykład jest przeznaczony
do krótkich komend; przy bardziej rozbudowanej komunikacji ustal format ramek,
np. kończ każdą komendę znakiem `\n` i składaj bajty do momentu separatora.

`sendText()` dzieli dłuższy tekst na fragmenty BLE. Jeśli aplikacja wyświetla
odpowiedź w kilku częściach, to normalne — granice powiadomień nie muszą
pokrywać się z granicami wiadomości.

## Przydatne metody

| Metoda | Do czego służy |
| --- | --- |
| `bt.begin("Nazwa")` | Uruchamia BLE i reklamuje urządzenie pod podaną nazwą. |
| `bt.onConnect(callback)` | Rejestruje funkcję wywoływaną po połączeniu klienta. |
| `bt.onDisconnect(callback)` | Rejestruje funkcję wywoływaną po rozłączeniu klienta. |
| `bt.isConnected()` | Sprawdza, czy klient BLE jest połączony. |
| `bt.available()` | Zwraca liczbę bajtów w buforze odbiorczym. |
| `bt.readText()` | Zwraca i czyści aktualnie zbuforowany tekst. |
| `bt.sendText("tekst")` | Wysyła tekst do połączonego klienta. |
| `bt.clearBuffer()` | Czyści bufor odebranych danych. |

Więcej przykładów znajdziesz w folderze
[`arduino-lib/SimpleBleSerial/examples`](arduino-lib/SimpleBleSerial/examples).
