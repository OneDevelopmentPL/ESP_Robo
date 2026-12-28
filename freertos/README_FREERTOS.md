# FreeRTOS na ESP32 — proste wprowadzenie

[← Wróć do głównego README](/README.md)

FreeRTOS pomaga uruchamiać kilka części programu niezależnie od siebie.
Możesz na przykład zrobić osobne **zadanie** do migania diodą i osobne do
odczytu czujnika.

Nie musisz samodzielnie instalować FreeRTOS — jest już częścią pakietu ESP32
w Arduino IDE.

## Co to jest zadanie?

Zadanie to funkcja, która działa niezależnie od `loop()`. Na ESP32 program
może przełączać się między zadaniami, żeby każde z nich mogło wykonać swoją
pracę.

`setup()` i `loop()` nadal działają normalnie. Arduino uruchamia `loop()` jako
zadanie, a my możemy dodać kolejne.

## Pierwszy przykład: migająca dioda

Podłącz diodę z rezystorem do GPIO 2 albo zmień `LED_PIN` na pin, którego
używasz.

```cpp
#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

const int LED_PIN = 2;

void migajDioda(void *parameter) {
  pinMode(LED_PIN, OUTPUT);
  bool stan = false;

  while (true) {
    stan = !stan;
    digitalWrite(LED_PIN, stan);

    // Zrób przerwę, a potem wykonaj zadanie ponownie.
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void setup() {
  Serial.begin(9600);

  // Uruchom zadanie migające diodą.
  BaseType_t wynik = xTaskCreate(
    migajDioda,       // funkcja zadania
    "Miganie dioda",  // nazwa zadania
    2048,             // miejsce na stos zadania
    nullptr,          // dodatkowe dane
    1,                // priorytet
    nullptr           // nie zapisujemy uchwytu zadania
  );

  if (wynik != pdPASS) {
    Serial.println("Nie udalo sie uruchomic zadania");
  }
}

void loop() {
  // Tutaj możesz dodać inne czynności programu.
  vTaskDelay(pdMS_TO_TICKS(1000));
}
```

Po uruchomieniu programu dioda powinna zmieniać stan co pół sekundy.

## Najważniejsze elementy

- `xTaskCreate(...)` — uruchamia nowe zadanie.
- `migajDioda(...)` — funkcja wykonywana przez zadanie.
- `vTaskDelay(...)` — robi przerwę i pozwala działać innym zadaniom.
- `pdMS_TO_TICKS(500)` — zamienia 500 milisekund na czas używany przez
  FreeRTOS.
- Priorytet `1` — na początek możesz zostawić tę wartość.

## Ważna zasada

W zadaniu nie rób pętli, która cały czas pracuje bez przerwy:

```cpp
while (true) {
  // Ciągła praca bez przerwy może obciążyć ESP32.
}
```

Dodaj `vTaskDelay(...)`, gdy zadanie może chwilę poczekać. Nie twórz też
nowego zadania za każdym obiegiem `loop()` — zwykle wystarczy uruchomić je
raz w `setup()`.

> W przykładzie `2048` określa miejsce na stos zadania. Jeśli zadanie będzie
> wykonywać więcej skomplikowanych operacji, może potrzebować większego stosu.

## Co dalej?

Gdy opanujesz zadania i przerwy, możesz poznać kolejki i mutexy. Pomagają one
bezpiecznie przekazywać dane między zadaniami.
