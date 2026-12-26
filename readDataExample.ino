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
