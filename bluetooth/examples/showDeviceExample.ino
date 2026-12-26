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
