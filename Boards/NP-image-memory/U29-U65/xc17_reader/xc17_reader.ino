/* Read an XC17S40 (U29, U65 on JEOL board NP PP02183-1) with a 5 V Arduino, for example an Uno.
 *
 * It only reads. The chip needs 5 V, two fixed levels and a clock. Nothing here can program it.
 * LOAD THIS SKETCH BEFORE THE CHIP IS CONNECTED. Read the marking first: 17S40 is the 5 V type.
 * A 17S40L is a 3.3 V type and can be destroyed by 5 V. All steps: README.md, one folder up.
 * Wiring, with everything switched off. 1 kOhm in series in each of the lines to 2, 3, 4, 5 and 6:
 *   chip 1 DATA     - Arduino 2        chip 5 GND      - GND
 *   chip 2 CLK      - Arduino 3        chip 6 CEO      - Arduino 6
 *   chip 3 OE/RESET - Arduino 4        chip 7, 8 VCC   - both to 5 V, with 100 nF to GND. Never more than 5.25 V
 *   chip 4 CE       - Arduino 5
 * Use a 5 V board only. A 3.3 V board would be damaged by the 5 V on DATA.
 *
 * Serial monitor or terminal at 115200. Send one letter:
 *   r   read. OE/RESET is held high, as on the NP board
 *   R   read with OE/RESET held low. This is the factory setting, so try it if r gives only FF
 * Save what comes out as a text file and check it with check_copy.py.
 * At the end the chip itself reports on pin 6 whether it saw every clock. See "Pin 6" in README.md.
 * Timing: XC17S00 data sheet DS030, 5 V types. Everything here is far slower than required.
 * Pin 6 and the blank state: Xilinx, XC17S00 Device Programming Specification, rev. 2.1.
 */
const byte DATA = 2, CLK = 3, OE = 4, CE = 5, CEO = 6;
const unsigned long BYTES = 65536;   // the whole chip. The contents end after 41,164 bytes

void readChip(byte enabled) {
  digitalWrite(CE, HIGH); digitalWrite(CLK, LOW);
  digitalWrite(OE, !enabled); delay(1);      // address counter to 0
  digitalWrite(CE, LOW); delay(1);
  digitalWrite(OE, enabled); delay(1);       // the first bit is on DATA now
  uint16_t sum = 0;
  unsigned long low = 0;                     // number of the clock after which pin 6 went low
  Serial.println(F("BEGIN"));
  for (unsigned long n = 0; n < BYTES; n++) {
    byte b = 0;
    for (byte i = 0; i < 8; i++) {
      b = b << 1 | digitalRead(DATA);        // first bit = highest bit
      digitalWrite(CLK, HIGH); delayMicroseconds(2);
      digitalWrite(CLK, LOW); delayMicroseconds(2);
      if (!low && !digitalRead(CEO)) low = n * 8 + i + 1;
    }
    sum += b;
    if (b < 16) Serial.print('0');
    Serial.print(b, HEX);
    if (n % 32 == 31) Serial.println();
  }
  Serial.print(F("END ")); Serial.println(sum, HEX);
  Serial.print(F("Pin 6: "));
  if (low == BYTES * 8) Serial.println(F("OK, went low exactly at the end"));
  else if (low) { Serial.print(F("WRONG, low already after clock ")); Serial.println(low); }
  else Serial.println(F("STAYED HIGH. Try the other letter, or a clock was lost, or pin 6 is not connected"));
  digitalWrite(CE, HIGH);
}

void setup() {
  digitalWrite(CE, HIGH);
  pinMode(CE, OUTPUT); pinMode(OE, OUTPUT); pinMode(CLK, OUTPUT);
  pinMode(CEO, INPUT_PULLUP);
  pinMode(DATA, INPUT_PULLUP);               // a chip that is not enabled reads as FF
  Serial.begin(115200);
  Serial.println(F("XC17S40 reader. r = read, R = read with the other reset polarity"));
}

void loop() {
  int c = Serial.read();
  if (c == 'r') readChip(HIGH);
  if (c == 'R') readChip(LOW);
}
