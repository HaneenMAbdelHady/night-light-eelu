/*
  Night Light - v1.0 (high accuracy)
  LDR (A0) + Potentiometer (A1) -> Arduino Uno -> LED (D9, PWM)

  Wiring: LDR between 5V and A0, 10k from A0 to GND (higher reading = brighter).
          Pot: 5V - wiper to A1 - GND.   LED + 220 ohm on D9.

  Accuracy / stability features:
   1. Oversampling   : each reading is the average of NUM_SAMPLES ADC reads,
                       with one dummy read first so the ADC input settles.
   2. Smoothing      : exponential moving average (EMA) on both channels.
   3. Hysteresis     : separate ON / OFF levels around the pot threshold.
   4. Confirm time   : a change must persist CONFIRM_MS before the LED switches,
                       so a passing shadow or flash is ignored.
   5. Soft fade      : the LED fades in/out with PWM instead of snapping.
   6. Non-blocking   : timing uses millis(), no delay(), so the loop stays responsive.
*/

// ---------- Pins ----------
const uint8_t LDR_PIN = A0;   // LDR voltage divider output
const uint8_t POT_PIN = A1;   // Threshold potentiometer wiper
const uint8_t LED_PIN = 9;    // PWM-capable pin

// ---------- Tuning ----------
const uint8_t       NUM_SAMPLES       = 16;    // ADC reads averaged per reading
const float         EMA_ALPHA         = 0.25;  // 0..1, lower = smoother but slower
const int           HYSTERESIS        = 40;    // Half band width (0-1023 scale)
const unsigned long CONFIRM_MS        = 300;   // Change must hold this long
const unsigned long SAMPLE_INTERVAL   = 10;    // ms between sensor updates
const unsigned long FADE_INTERVAL     = 10;    // ms between PWM steps
const uint8_t       FADE_STEP         = 5;     // PWM change per step
const uint8_t       LED_MAX_BRIGHT    = 255;   // 0..255
const unsigned long PRINT_INTERVAL    = 200;   // ms between Serial prints
const long          BAUD_RATE         = 9600;

// ---------- State ----------
float lightFiltered     = 0;
float thresholdFiltered = 0;
bool  ledOn             = false;
bool  changePending     = false;
unsigned long changeSince = 0;
uint8_t brightness      = 0;

unsigned long lastSample = 0;
unsigned long lastFade   = 0;
unsigned long lastPrint  = 0;

// Average several ADC reads of one pin.
// The first read is discarded: after the multiplexer switches channel,
// the first conversion can be affected by the previous channel.
int readAveraged(uint8_t pin) {
  analogRead(pin);
  long sum = 0;
  for (uint8_t i = 0; i < NUM_SAMPLES; i++) {
    sum += analogRead(pin);
  }
  return (int)((sum + NUM_SAMPLES / 2) / NUM_SAMPLES);   // rounded
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  analogWrite(LED_PIN, 0);
  Serial.begin(BAUD_RATE);

  // Start filters at the real values to avoid a false start-up reaction.
  lightFiltered     = readAveraged(LDR_PIN);
  thresholdFiltered = readAveraged(POT_PIN);
  ledOn      = (lightFiltered < thresholdFiltered);
  brightness = ledOn ? LED_MAX_BRIGHT : 0;
  analogWrite(LED_PIN, brightness);

  Serial.println(F("Night Light v1.0 started"));
}

void loop() {
  unsigned long now = millis();

  // ----- 1. Read and filter sensors -----
  if (now - lastSample >= SAMPLE_INTERVAL) {
    lastSample = now;

    int rawLight = readAveraged(LDR_PIN);
    int rawThres = readAveraged(POT_PIN);

    lightFiltered     += EMA_ALPHA * (rawLight - lightFiltered);
    thresholdFiltered += EMA_ALPHA * (rawThres - thresholdFiltered);

    int light = (int)(lightFiltered + 0.5);
    int thres = (int)(thresholdFiltered + 0.5);

    // ----- 2. Hysteresis decision -----
    bool wantOn = ledOn;
    if (!ledOn && light < thres - HYSTERESIS) {
      wantOn = true;       // dark enough -> turn ON
    } else if (ledOn && light > thres + HYSTERESIS) {
      wantOn = false;      // bright enough -> turn OFF
    }

    // ----- 3. Confirm time (ignore short disturbances) -----
    if (wantOn != ledOn) {
      if (!changePending) {
        changePending = true;
        changeSince = now;
      } else if (now - changeSince >= CONFIRM_MS) {
        ledOn = wantOn;
        changePending = false;
      }
    } else {
      changePending = false;
    }
  }

  // ----- 4. Soft fade toward target brightness -----
  if (now - lastFade >= FADE_INTERVAL) {
    lastFade = now;
    uint8_t target = ledOn ? LED_MAX_BRIGHT : 0;
    if (brightness < target) {
      brightness = min((int)target, brightness + FADE_STEP);
    } else if (brightness > target) {
      brightness = max((int)target, brightness - FADE_STEP);
    }
    analogWrite(LED_PIN, brightness);
  }

  // ----- 5. Debug output (Serial Plotter friendly) -----
  if (now - lastPrint >= PRINT_INTERVAL) {
    lastPrint = now;
    int light = (int)(lightFiltered + 0.5);
    int thres = (int)(thresholdFiltered + 0.5);
    Serial.print(F("Light:"));      Serial.print(light);
    Serial.print(F(",Threshold:")); Serial.print(thres);
    Serial.print(F(",OnBelow:"));   Serial.print(thres - HYSTERESIS);
    Serial.print(F(",OffAbove:"));  Serial.print(thres + HYSTERESIS);
    Serial.print(F(",LED:"));       Serial.println(ledOn ? F("ON") : F("OFF"));
  }
}
