# Aplikacja BLE w MIT App Inventor

[← Wróć do głównego README](/README.md) · [Poradnik BLE dla Arduino](../README_BLE.md)

W tym poradniku zrobisz aplikację, która połączy się z ESP32, wyśle komendę
i pokaże odpowiedź.

## 1. Dodaj rozszerzenie BLE

1. Otwórz projekt w [MIT App Inventor](https://ai2.appinventor.mit.edu/).
2. W **Designer** otwórz **Extensions** i wybierz **Import extension**.
3. Wklej link do rozszerzenia BluetoothLE .aix (link podany niżej) i zaimportuj je.
4. Przeciągnij komponent **BluetoothLE** na ekran. Pojawi się pod podglądem
   aplikacji — to normalne, jest niewidoczny.
```cpp
https://iot.appinventor.mit.edu/assets/resources/edu.mit.appinventor.ble-20240822.aix

```
## 2. Użyj UUID biblioteki

UUID to identyfikatory, które pozwalają aplikacji znaleźć odpowiednie kanały
w ESP32. `SimpleBleSerial` ma już gotowe UUID:

| Co to jest | UUID | Do czego służy |
| --- | --- | --- |
| Usługa | `6E400001-B5A3-F393-E0A9-E50E24DCCA9E` | Wspólna dla obu kanałów |
| RX | `6E400002-B5A3-F393-E0A9-E50E24DCCA9E` | Wysyłanie z aplikacji do ESP32 |
| TX | `6E400003-B5A3-F393-E0A9-E50E24DCCA9E` | Odbieranie z ESP32 w aplikacji |

Na początek użyj tych wartości bez zmian.

### Jeśli chcesz własne UUID (zalecane jest użycie tych podanych wyżej)

Na [uuidgenerator.net](https://www.uuidgenerator.net/) wygeneruj trzy różne
UUID Version 4: dla usługi, RX i TX. W programie ESP32 ustaw je przed
`begin()`:

```cpp
bt.setUUID("UUID-USLUGI", "UUID-RX", "UUID-TX");
bt.begin("ESP-Robo");
```

Wstaw swoje UUID w miejsce przykładowych tekstów. Te same wartości wpisz
w blokach aplikacji.

## 3. Dodaj elementy aplikacji

W **Designer** dodaj:

- przycisk `ButtonPolacz`;
- pole tekstowe `TextBoxKomenda`;
- przycisk `ButtonWyslij`;
- etykietę `LabelStatus`;
- komponent `BluetoothLE1`.

Kliknij każdy element i sprawdź jego nazwę w polu **Name**. Jeśli komponent
BluetoothLE ma inną nazwę niż `BluetoothLE1`, użyj swojej nazwy w klockach.

W ustawieniach `BluetoothLE1` ustaw `NullTerminateStrings` na `false`.
Dzięki temu do ESP32 trafi sama komenda, bez dodatkowego znaku.

## 4. Połącz się z ESP32

W zakładce **Blocks** połącz klocki tak:

```text
when ButtonPolacz.Click
    call BluetoothLE1.ConnectMatchingName
        name: "ESP-Robo"

when BluetoothLE1.Connected
    set LabelStatus.Text to "Połączono"
    call BluetoothLE1.RegisterForStrings
        serviceUuid: "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
        characteristicUuid: "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"
        utf16: false

when BluetoothLE1.ConnectionFailed(reason)
    set LabelStatus.Text to "Nie udało się połączyć"

when BluetoothLE1.Disconnected
    set LabelStatus.Text to "Rozłączono"
```

Nazwa `ESP-Robo` musi być taka sama jak nazwa podana w
`bt.begin("ESP-Robo")` w programie ESP32.

## 5. Wyślij tekst do ESP32

Ułóż klocki wysyłania tak:

```text
when ButtonWyslij.Click
    call BluetoothLE1.WriteStrings
        serviceUuid: "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
        characteristicUuid: "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"
        utf16: false
        values: make a list
            TextBoxKomenda.Text
```

UUID wstaw jako klocki tekstowe. Jeśli używasz własnych UUID, wpisz je zamiast
tych z przykładu. W liście umieść `TextBoxKomenda.Text` jako jedyny element.

Wpisz w polu tekstowym `F`. Po kliknięciu przycisku aplikacja wyśle tę literę
do ESP32.

## 6. Odbierz odpowiedź

Ułóż klocki tak:

```text
when BluetoothLE1.StringsReceived(serviceUuid, characteristicUuid, stringValues)
    set LabelStatus.Text to
        select list item
            list: stringValues
            index: 1
```

W klocku `select list item` wybierz listę `stringValues` i ustaw indeks na
`1`. W App Inventor pierwszy element listy ma indeks `1`.

Żeby odpowiedź była odczytana jako tekst, musi kończyć się znakiem `NUL`.
W przykładzie poniżej ESP32 odpowiada `OK` i dodaje ten znak:

```cpp
const uint8_t odpowiedz[] = {'O', 'K', '\0'};
bt.sendBytes(odpowiedz, sizeof(odpowiedz));
```

## 7. Program do sprawdzenia połączenia

Wgraj ten program na ESP32. Gdy odbierze `F`, odeśle `OK`.

```cpp
#include <SimpleBleSerial.h>

SimpleBleSerial bt;

void setup() {
  Serial.begin(9600);
  // jeśli używasz własnych UUID to pamiętaj o bt.setUUID przed bt.begin
  bt.begin("ESP-Robo");
}

void loop() {
  if (bt.available() > 0) {
    String command = bt.readText();
    command.trim();

    if (command == "F") {
      const uint8_t answer[] = {'O', 'K', '\0'};
      bt.sendBytes(answer, sizeof(answer));
    }
  }
}
```

## 8. Przetestuj aplikację

1. Wgraj program na ESP32.
2. Uruchom aplikację na telefonie i zezwól jej na dostęp do urządzeń w pobliżu i lokalizacje
3. Kliknij przycisk połączenia.
4. Wpisz `F` i kliknij przycisk wysyłania.
5. Aplikacja powinna wyświetlić `OK`.

Jeśli aplikacja nie może się połączyć, sprawdź nazwę `ESP-Robo`. Jeśli
połączenie działa, ale tekst nie jest wysyłany lub odbierany, sprawdź UUID
w aplikacji i w programie ESP32.

## Przydatne linki

- [Dokumentacja BluetoothLE w MIT App Inventor](https://iot.appinventor.mit.edu/iot/reference/bluetoothle)
- [Pobierz rozszerzenie BluetoothLE](https://iot.appinventor.mit.edu/assets/resources/edu.mit.appinventor.ble-20240822.aix)
- [Wygeneruj własne UUID](https://www.uuidgenerator.net/)
