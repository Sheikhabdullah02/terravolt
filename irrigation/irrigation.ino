// Smart irrigation: waters a plant when the soil is dry. Arduino Uno, soil moisture sensor, relay, small pump.
const int SENSOR_PIN = A0;
const int RELAY_PIN = 8;  // LOW switches the relay on

// Higher readings mean drier soil. Measure your own soil dry and wet, then adjust.
// Two thresholds keep the pump from switching on and off around a single value.
const int DRY = 400;
const int WET = 350;

const unsigned long LONGEST_RUN_MS = 60000;   // limits flooding if the sensor fails or falls out
const unsigned long REST_MS = 10UL * 60000;   // lets the water soak in after a long run

bool pumping = false;
unsigned long changed = 0;
bool resting = false;

void setPump(bool on) {
  pumping = on;
  changed = millis();
  digitalWrite(RELAY_PIN, on ? LOW : HIGH);
  Serial.println(on ? "Soil is dry: pump on" : "Pump off");
}

void setup() {
  Serial.begin(9600);
  digitalWrite(RELAY_PIN, HIGH);  // set before OUTPUT so the pump doesn't start for a moment
  pinMode(RELAY_PIN, OUTPUT);
}

void loop() {
  int moisture = analogRead(SENSOR_PIN);
  unsigned long elapsed = millis() - changed;
  if (resting && elapsed >= REST_MS) resting = false;

  if (pumping && (moisture < WET || elapsed >= LONGEST_RUN_MS)) {
    resting = moisture >= WET;
    setPump(false);
  } else if (!pumping && !resting && moisture > DRY) {
    setPump(true);
  }
  Serial.println(moisture);
  delay(1000);
}
