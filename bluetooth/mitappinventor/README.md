# Aplikacja BLE w MIT App Inventor

[← Wróć do głównego README](README.md) · [Poradnik BLE dla Arduino](README_BLE.md)

W tym poradniku zrobisz aplikację, która połączy się z ESP32, wyśle komendę
i pokaże odpowiedź.

## 1. Dodaj rozszerzenie BLE

1. Otwórz projekt w [MIT App Inventor](https://ai2.appinventor.mit.edu/).
2. W **Designer** otwórz **Extensions** i wybierz **Import extension**.
3. Wklej link do [rozszerzenia BluetoothLE (.aix)](https://iot.appinventor.mit.edu/assets/resources/edu.mit.appinventor.ble-20240822.aix) i zaimportuj je.
4. Przeciągnij komponent **BluetoothLE** na ekran. Pojawi się pod podglądem
   aplikacji — to normalne, jest niewidoczny.

## 2. Użyj UUID biblioteki

UUID to identyfikatory, które pozwalają aplikacji znaleźć odpowiednie kanały
w ESP32. `SimpleBleSerial` ma już gotowe UUID:

| Co to jest | UUID | Do czego służy |
| --- | --- | --- |
| Usługa | `6E400001-B5A3-F393-E0A9-E50E24DCCA9E` | Wspólna dla obu kanałów |
| RX | `6E400002-B5A3-F393-E0A9-E50E24DCCA9E` | Wysyłanie z aplikacji do ESP32 |
| TX | `6E400003-B5A3-F393-E0A9-E50E24DCCA9E` | Odbieranie z ESP32 w aplikacji |

Na początek użyj tych wartości bez zmian.

### Jeśli chcesz własne UUID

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
- komponent `BluetoothLE`.

W ustawieniach `BluetoothLE` ustaw `NullTerminateStrings` na `false`.
Dzięki temu do ESP32 trafi sama komenda, bez dodatkowego znaku.

## 4. Połącz się z ESP32

W zakładce **Blocks** ustaw bloki:

1. Po kliknięciu `ButtonPolacz` wywołaj:

   ```text
   BluetoothLE.ConnectWithName("ESP-Robo")
   ```

2. Gdy pojawi się zdarzenie `BluetoothLE.Connected`, ustaw status na
   „Połączono” i wywołaj:

   ```text
   BluetoothLE.RegisterForStrings(UUID_USLUGI, UUID_TX, false)
   ```

   Wstaw UUID usługi i TX z tabeli. Ostatnie `false` zostaw bez zmian.

Dodaj też zdarzenia `ConnectionFailed` i `Disconnected`. Dzięki nim możesz
wyświetlić informację, gdy połączenie się nie uda lub zostanie przerwane.

Nazwa `ESP-Robo` musi być taka sama jak nazwa podana w
`bt.begin("ESP-Robo")` w programie ESP32.

## 5. Wyślij tekst do ESP32

W zdarzeniu kliknięcia `ButtonWyslij` użyj bloku `WriteStrings`:

- UUID usługi: UUID usługi z tabeli;
- UUID kanału: UUID RX z tabeli;
- UTF-16: `false`;
- tekst: `TextBoxKomenda.Text` jako **jedyny element listy**.

Wpisz w polu tekstowym `F`. Po kliknięciu przycisku aplikacja wyśle tę literę
do ESP32.

## 6. Odbierz odpowiedź

Dodaj zdarzenie `BluetoothLE.StringsReceived`. Ustaw w nim tekst etykiety
`LabelStatus` na pierwszy element listy `stringValues`.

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

Jeśli używasz własnych UUID, dodaj `bt.setUUID(...)` przed `bt.begin(...)`.

## 8. Przetestuj aplikację

1. Wgraj program na ESP32.
2. Uruchom aplikację na telefonie i zezwól jej na dostęp do urządzeń w pobliżu.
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
