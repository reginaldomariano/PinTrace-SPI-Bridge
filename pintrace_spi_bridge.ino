#include <Arduino.h>
#include <SPI.h>

// Comandi protocollo Stm32SpiBridge.java
#define CMD_CS_LOW   0x01
#define CMD_CS_HIGH  0x02
#define CMD_SPI_XFER 0x03

#define MAX_XFER_BUF 1024

// Definizione pin CS (SPI0 di default su Pico e STM32)
#if defined(ARDUINO_ARCH_RP2040)
  // Raspberry Pi Pico (SPI0): SCK=GP18, MOSI=GP19, MISO=GP16, CS=GP17
  const uint8_t PIN_CS = 17;
#elif defined(ARDUINO_ARCH_STM32)
  // STM32F103 / F4x1 (SPI1): SCK=PA5, MOSI=PA7, MISO=PA6, CS=PA4
  const uint8_t PIN_CS = PA4;
#else
  const uint8_t PIN_CS = SS;
#endif

static uint8_t txBuf[MAX_XFER_BUF];
static uint8_t rxBuf[MAX_XFER_BUF];

// Legge esattamente 'len' byte dalla USB CDC attendendo tutti i pacchetti da 64 byte
bool readExactBytes(uint8_t* dst, size_t len, uint32_t timeoutMs = 2000) {
  size_t received = 0;
  uint32_t start = millis();
  while (received < len) {
    int avail = Serial.available();
    if (avail > 0) {
      size_t toRead = min((size_t)avail, len - received);
      size_t r = Serial.readBytes((char*)(dst + received), toRead);
      received += r;
      start = millis(); // reset timeout ad ogni pacchetto ricevuto
    } else if (millis() - start >= timeoutMs) {
      return false;
    }
  }
  return true;
}

void setup() {
  pinMode(PIN_CS, OUTPUT);
  digitalWrite(PIN_CS, HIGH); // CS a riposo (alto)

  Serial.begin(115200); // Su USB CDC nativo la velocità è sempre Full-Speed 12 Mbps

#if defined(ARDUINO_ARCH_RP2040)
  SPI.setRX(16);
  SPI.setCS(17);
  SPI.setSCK(18);
  SPI.setTX(19);
#endif

  SPI.begin();
}

void loop() {
  if (Serial.available() <= 0) {
    return;
  }

  uint8_t cmd = (uint8_t)Serial.read();

  if (cmd == CMD_CS_LOW) {
    // Avvia transazione SPI Mode 0 a 8 MHz (sicuro anche con pinza SOIC-8)
    SPI.beginTransaction(SPISettings(8000000, MSBFIRST, SPI_MODE0));
    digitalWrite(PIN_CS, LOW);
  } 
  else if (cmd == CMD_CS_HIGH) {
    digitalWrite(PIN_CS, HIGH);
    SPI.endTransaction();
  } 
  else if (cmd == CMD_SPI_XFER) {
    uint8_t lenBytes[2];
    if (!readExactBytes(lenBytes, 2)) {
      return;
    }

    uint16_t xferLen = (uint16_t)lenBytes[0] | ((uint16_t)lenBytes[1] << 8);
    if (xferLen == 0 || xferLen > MAX_XFER_BUF) {
      // Svuota eventuali residui e ignora pacchetto non valido
      while (Serial.available()) Serial.read();
      return;
    }

    if (!readExactBytes(txBuf, xferLen)) {
      return;
    }

    for (uint16_t i = 0; i < xferLen; i++) {
      rxBuf[i] = SPI.transfer(txBuf[i]);
    }

    Serial.write(rxBuf, xferLen);
    Serial.flush();
  }
}
