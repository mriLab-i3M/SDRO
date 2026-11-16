/*
 * SDRO Arduino Firmware
 * Controls the ZX76-31A-PPS+ digital step attenuator.
 *
 * Serial interface: 115200 baud
 * Input: attenuation command, 0-31 dB
 * Output: "Ready"
 *
 * Pin assignment:
 * Arduino 7 -> C16 (16 dB)
 * Arduino 6 -> C8  (8 dB)
 * Arduino 5 -> C4  (4 dB)
 * Arduino 4 -> C2  (2 dB)
 * Arduino 8 -> C1  (1 dB)
 * Arduino 9 -> LE  (Latch Enable)
 */

int cPins[] = {7, 6, 5, 4, 8, 9};
int nPins = 6;
int inputBits = 5;

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(100);

  for (int c = 0; c < nPins; c++) {
    pinMode(cPins[c], OUTPUT);
    digitalWrite(cPins[c], LOW);
  }
}

void loop() {
  if (Serial.available() > 0) {
    String attenuationStr = Serial.readString();
    attenuationStr.trim();

    unsigned int attenuation = attenuationStr.toInt();
    if (attenuation > 31) attenuation = 31;

    String state = toBinaryFixed(attenuation, inputBits);

    // Write data bits before latching.
    for (int c = 0; c < inputBits; c++) {
      digitalWrite(cPins[c], state.charAt(c) - '0');
    }

    // Latch pulse.
    digitalWrite(cPins[5], HIGH);
    delayMicroseconds(10);
    digitalWrite(cPins[5], LOW);

    Serial.println("Ready");
  }
}

String toBinaryFixed(unsigned int value, int digits) {
  String result = "";

  for (int i = digits - 1; i >= 0; i--) {
    result += (value >> i) & 1;
  }

  return result;
}
