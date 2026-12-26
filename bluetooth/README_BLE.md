# ESP Robo 🤖

Repozytorium poświęcone projektowi ESP Robo, realizowanemu podczas drugiego półrocza zajęć Robocode.

W tej części nauczymy się obsługiwać **Bluetooth Low Energy (BLE)** na mikrokontrolerach ESP32. Wykorzystamy do tego bibliotekę `SimpleBleSerial`, która upraszcza komunikację bezprzewodową.

---

## Wszystkie przykłady kodu przedstawione w tym poradniku znajdziesz w folderze examples/ tego repozytorium.

## Jeśli nie znajdziesz SimpleBleSerial w Arduino IDE pobierz plik ZIP w folderze download/ tego repozytorium. Następnie w IDE wybierz Sketch -> Include library -> Add .ZIP library -> wybierz plik SimpleBleSerial-2.0.0.zip

---

# 📦 Czego potrzebujemy?

Przed rozpoczęciem przygotuj:

- **ESP32** – mikrokontroler obsługujący Bluetooth Low Energy.
- **SimpleBleSerial 2.x.x** – moja biblioteka dostępna w Arduino Library Registry. Jej składnia jest inspirowana bibliotekami szeregowymi, takimi jak `SoftwareSerial`.
- **Aplikacja ESP Robo na Androida** – umożliwia komunikację z ESP32 przez BLE. Pobierz ją (app-debug.apk) z sekcji Releases tego repozytorium.

> **Uwaga:** nie wszystkie układy z rodziny ESP32 obsługują BLE. Przykładowo ESP32-S2 nie posiada Bluetooth.

BLE (Bluetooth Low Energy) i Bluetooth Classic to dwa różne standardy. W tym projekcie korzystamy z BLE.

---

# 🔌 Jak przygotować Arduino IDE i wgrać kod?

Zanim zaczniemy programować ESP32, musimy dodać obsługę tych mikrokontrolerów do Arduino IDE.

## 1. Dodanie adresu płytek ESP32

Otwórz Arduino IDE i przejdź do:

**File → Preferences**

W polu **Additional boards manager URLs** wklej poniższy adres:

```text
https://espressif.github.io/arduino-esp32/package_esp32_index.json
```

Jeśli masz już inne adresy, możesz dodać go po przecinku lub w osobnej linii.

Zatwierdź zmiany przyciskiem **OK**.

## 2. Instalacja pakietu ESP32

1. Otwórz **Tools → Board → Boards Manager**.
2. Wyszukaj `esp32`.
3. Znajdź pakiet **esp32 by Espressif Systems**.
4. Kliknij **Install**.
5. Poczekaj na zakończenie instalacji.

Od teraz Arduino IDE obsługuje płytki ESP32.

## 3. Podłączenie i konfiguracja ESP32

Podłącz ESP32 do komputera za pomocą przewodu USB.

Następnie w Arduino IDE wybierz:

- **Tools → Board** – wybierz `ESP32 Dev Module` (powinno działać, jeśli nie - zapytaj się pana).
- **Tools → Port** – wybierz port, do którego podłączone jest ESP32.
- **Tools → Upload Speed** – ustaw prędkość 115200

Zalecana wartość **Upload Speed** dla ESP32 to `115200 baud`. Jeśli występują problemy z wgrywaniem programu, spróbuj zmniejszyć prędkość do `460800` lub `921600 baud`.

Jeśli port nie pojawia się na liście, sprawdź przewód USB. Niektóre przewody służą wyłącznie do ładowania i nie obsługują transmisji danych. Może być również potrzebny sterownik konwertera USB-UART.

## 4. Wgrywanie programu

Kiedy płytka jest już skonfigurowana:

1. Otwórz wybrany przykład z folderu `examples/`.
2. Upewnij się, że wybrana jest odpowiednia płytka i port.
3. Kliknij przycisk **Upload** (strzałka w prawo).
4. Poczekaj na skompilowanie i przesłanie programu.

Jeśli podczas wgrywania pojawi się komunikat `Connecting...`, a połączenie nie zostanie nawiązane, spróbuj przytrzymać przycisk **BOOT** na płytce do momentu rozpoczęcia przesyłania.

Po pojawieniu się komunikatu `Done uploading` program jest już wgrany na ESP32.

## 5. Sprawdzanie działania programu

Po wgraniu kodu możesz otworzyć **Tools → Serial Monitor** i ustawić prędkość komunikacji zgodną z programem, np. `9600 baud`.

Jeżeli program korzysta z BLE, uruchom również aplikację ESP Robo i połącz się z urządzeniem.

**Gotowe!** Możesz teraz przejść do instalacji biblioteki `SimpleBleSerial` i rozpocząć pracę z BLE. 🤖
---

# 🚀 Jak rozpocząć pracę?

## 1. Instalacja biblioteki

Otwórz Arduino IDE i zainstaluj bibliotekę **SimpleBleSerial** w wersji 2.x.x.

Możesz wyszukać ją w Library Managerze, wpisując `SimpleBleSerial`.

## 2. Utworzenie obiektu

Na początku programu dołączamy bibliotekę i tworzymy jej obiekt:

```cpp
#include <SimpleBleSerial.h>

SimpleBleSerial bt;
```

Od tej pory możemy korzystać z funkcji biblioteki, wywołując je przez obiekt `bt`, np. `bt.begin()` lub `bt.sendText()`.

## 3. Obsługa połączenia i rozłączenia

Biblioteka udostępnia dwie funkcje pozwalające reagować na zdarzenia połączenia:

- `onConnect()` – wywołuje przekazaną funkcję po połączeniu klienta BLE.
- `onDisconnect()` – wywołuje przekazaną funkcję po rozłączeniu klienta BLE.

Możemy przekazać do nich własne funkcje, które zostaną automatycznie wywołane w odpowiednim momencie.

## 4. Pierwszy program

Poniższy przykład uruchamia urządzenie BLE o nazwie `MojeUrzadzenie` i informuje przez Serial Monitor o połączeniu lub rozłączeniu klienta. <br>
(plik showDeviceExample.ino)
```cpp
#include <SimpleBleSerial.h>

SimpleBleSerial bt;

// Funkcja wywoływana po połączeniu klienta BLE
void poPodlaczeniu() {
    Serial.println("Podlaczono!");
}

// Funkcja wywoływana po rozłączeniu klienta BLE
void poRozlaczeniu() {
    Serial.println("Rozlaczono!");
}

void setup() {
    Serial.begin(9600);

    // Rejestracja callbacków
    bt.onConnect(poPodlaczeniu);
    bt.onDisconnect(poRozlaczeniu);

    // Uruchomienie BLE i rozpoczęcie reklamowania urządzenia pod nazwą "MojeUrzadzenie"
    bt.begin("MojeUrzadzenie");
}

void loop() {
    // Na razie nie musimy tutaj nic robić
}
```

## 5. Uruchomienie i testowanie

1. Wgraj program na ESP32.
2. Otwórz Serial Monitor z prędkością 9600 baud.
3. Uruchom aplikację ESP Robo na Androidzie.
4. Wyszukaj urządzenie `MojeUrzadzenie`.
5. Połącz się z nim.
6. Sprawdź, czy w Serial Monitorze pojawił się komunikat `Podlaczono!`.

Po rozłączeniu powinien pojawić się komunikat `Rozlaczono!`.

---

# 📡 Odbieranie i wysyłanie danych przez BLE

Po uruchomieniu komunikacji BLE możemy przejść do przesyłania danych pomiędzy ESP32 a aplikacją ESP Robo.

Biblioteka `SimpleBleSerial` udostępnia trzy podstawowe funkcje:

- `available()` – sprawdza liczbę dostępnych bajtów.
- `readText()` – odczytuje odebrany tekst.
- `sendText()` – wysyła tekst do podłączonego klienta BLE.

## 6. Sprawdzanie dostępnych danych – available()

Zanim odczytamy dane, warto sprawdzić, czy w buforze znajdują się jakieś bajty.

Służy do tego:

```cpp
bt.available()
```

Funkcja zwraca liczbę dostępnych bajtów.

Przykład:

```cpp
if (bt.available() > 0) {
    // W buforze znajdują się dane.
}
```

Jeżeli wynik jest większy od `0`, możemy przejść do odczytywania danych.

## 7. Odczytywanie tekstu – readText()

Do odczytywania wiadomości tekstowych służy:

```cpp
const String received = bt.readText();
```

Wynik zapisujemy w zmiennej typu `String`.

Przykład:

```cpp
if (bt.available() > 0) {
    const String received = bt.readText();

    Serial.println(received);
}
```

W ten sposób możemy wyświetlać wiadomości odebrane z aplikacji ESP Robo w Serial Monitorze.

**Dlaczego używamy `const String`?**

- `String` przechowuje odebrany tekst.
- `const` zabezpiecza zmienną przed przypadkową zmianą wartości.

W tym przypadku nie zamierzamy modyfikować odebranej wiadomości, dlatego `const` jest dobrym wyborem.

## 8. Wysyłanie tekstu – sendText()

Możemy również wysyłać wiadomości z ESP32 do aplikacji.

Służy do tego:

```cpp
bt.sendText("Wiadomosc");
```

Możemy wysłać zarówno tekst wpisany bezpośrednio w funkcji, jak i zawartość zmiennej:

```cpp
const String message = "Witaj z ESP32!";

bt.sendText(message);
```

Wiadomość zostanie przesłana do podłączonego klienta BLE. Aby ją odebrać, aplikacja musi mieć włączone powiadomienia (notifications) charakterystyki TX.

---

## 9. Przykładowy program – odbieranie i odpowiadanie

Połączymy teraz wszystkie trzy funkcje w jednym programie.

ESP32 będzie oczekiwać na wiadomość `A`. Po jej otrzymaniu wyświetli komunikat w Serial Monitorze i odeśle odpowiedź do aplikacji. <br>
(plik readDataExample.ino)
```cpp
#include <SimpleBleSerial.h>

SimpleBleSerial bt;

void setup() {
    Serial.begin(9600);

    bt.begin("MojeUrzadzenie");
}

void loop() {
    // Sprawdzamy, czy dostępne są dane
    if (bt.available() > 0) {

        // Odczytujemy wiadomość
        const String received = bt.readText();

        // Sprawdzamy odebraną komendę
        if (received == "A") {
            Serial.println("Otrzymano A. Robie to...");

            // Wysyłamy odpowiedź do aplikacji
            bt.sendText("Otrzymano A!");
        }
    }

    delay(2);
}
```

### Jak działa ten program?

1. ESP32 uruchamia komunikację BLE.
2. Program sprawdza, czy pojawiły się nowe dane.
3. Jeśli dane są dostępne, odczytuje tekst.
4. Sprawdza, czy odebrana wiadomość to `A`.
5. Jeśli tak, wypisuje komunikat w Serial Monitorze.
6. Wysyła odpowiedź `Otrzymano A!` do aplikacji.

---

# 📚 Podsumowanie funkcji

| Funkcja | Zastosowanie |
|---|---|
| `begin("Nazwa")` | Uruchamia BLE i reklamowanie urządzenia |
| `onConnect()` | Rejestruje callback połączenia |
| `onDisconnect()` | Rejestruje callback rozłączenia |
| `available()` | Sprawdza liczbę dostępnych bajtów |
| `readText()` | Odczytuje tekst |
| `sendText()` | Wysyła tekst |

> **Ważne:** `available()` zwraca liczbę bajtów, a nie liczbę wiadomości. BLE nie gwarantuje, że jedna wiadomość aplikacji zostanie odebrana jako jeden fragment. Przy bardziej rozbudowanej komunikacji warto zastosować własny protokół, np. zakończenie wiadomości znakiem `\n`.

---

# 🔜 Co dalej?

Po opanowaniu podstaw przejdziemy do bardziej zaawansowanych możliwości biblioteki:

- Odczytywania pojedynczych bajtów za pomocą `read()`.
- Podglądania danych przez `peek()`.
- Czyszczenia bufora.
- Wysyłania danych liczbowych.
- Tworzenia własnych komunikatów i protokołów.
- Wykorzystania BLE do sterowania robotem ESP Robo.

(część dalsza będzie w folderze czescdalsza)

**Powodzenia! 🚀**

---
Licencja MIT, więcej informacji w pliku LICENSE
