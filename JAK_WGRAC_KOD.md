[<- WRÓĆ DO GŁÓWNEGO README](README.md)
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
4. !!! WYBIERZ WERSJĘ 3.3.7 !!! Następnie kliknij **Install**.
5. Poczekaj na zakończenie instalacji.

Od teraz Arduino IDE obsługuje płytki ESP32.

## 3. Podłączenie i konfiguracja ESP32

Podłącz ESP32 do komputera za pomocą przewodu USB.

Następnie w Arduino IDE wybierz:

- **Tools → Board** – wybierz `ESP32 Dev Module` (powinno działać).
- **Tools → Port** – wybierz port, do którego podłączone jest ESP32.
- **Tools → Upload Speed** – ustaw prędkość 115200

Zalecana wartość **Upload Speed** dla ESP32 to `115200 baud`. Jeśli występują problemy z wgrywaniem programu, spróbuj zmniejszyć prędkość do `460800` lub `921600 baud`.

Jeśli port nie pojawia się na liście, sprawdź przewód USB. Niektóre przewody służą wyłącznie do ładowania i nie obsługują transmisji danych. Może być również potrzebny sterownik konwertera USB-UART.

## 4. Wgrywanie programu

Kiedy płytka jest już skonfigurowana:

1. Upewnij się, że wybrana jest odpowiednia płytka i port.
2. Kliknij przycisk **Upload** (strzałka w prawo).
3. Poczekaj na skompilowanie i przesłanie programu.
<br><br>** !!! WAŻNE !!! **
Jeśli podczas wgrywania pojawi się komunikat `Connecting...`, a połączenie nie zostanie nawiązane, spróbuj przytrzymać przycisk **BOOT** na płytce do momentu rozpoczęcia przesyłania.

Po pojawieniu się komunikatu `Hard resetting via RTS pin...` program jest już wgrany na ESP32.

## 5. Sprawdzanie działania programu

Po wgraniu kodu możesz otworzyć **Tools → Serial Monitor** i ustawić prędkość komunikacji zgodną z programem, np. `9600 baud`.

Jeżeli program korzysta z BLE, uruchom również aplikację ESP Robo i połącz się z urządzeniem.

**Gotowe!** Możesz teraz przejść do instalacji biblioteki `SimpleBleSerial` i rozpocząć pracę z BLE. 🤖
