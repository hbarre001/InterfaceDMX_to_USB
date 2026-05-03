/*
 * Convertisseur DMX vers USB - Version Optimisée pour Arduino Mega 2560
 * Détection matérielle du BREAK via le registre UCSR2A
 */


 #include <Arduino.h>
void setup() {
  // Serial : Communication avec le PC (Processing)
  // On utilise 250 000 bauds pour éviter toute latence
  Serial.begin(250000);

  // Serial2 : Communication avec le module RS485 (DMX)
  // Broche 17 (RX2) de la Mega
  Serial2.begin(250000);
}

void loop() {
  // 1. DÉTECTION DU BREAK (SIGNAL DE DÉBUT DE TRAME DMX)
  // On interroge directement le registre UCSR2A du processeur ATmega2560.
  // FE2 correspond à une "Framing Error" sur le port Serial2, ce qui
  // indique la présence d'un BREAK DMX (signal plus long qu'un octet).
  if (UCSR2A & (1 << FE2)) {
    Serial2.read();      // Nettoie l'octet vide associé au BREAK
    Serial.write(0xFE);  // Envoie le top départ synchro à Processing (254)[cite: 1]
  }

  // 2. TRANSFERT DES DONNÉES DMX VERS L'USB
  if (Serial2.available()) {
    uint8_t b = Serial2.read();

    // SÉCURITÉ : On s'assure qu'une valeur de canal (0-255)
    // ne soit pas confondue avec notre marqueur de synchro 0xFE[cite: 1].
    if (b == 0xFE) {
      b = 0xFF; // On transforme 254 en 255 (invisible à l'œil nu)[cite: 1]
    }

    // Envoi de la donnée propre vers Processing
    Serial.write(b);
  }
}