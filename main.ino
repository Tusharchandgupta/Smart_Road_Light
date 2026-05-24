// ----------- Pins -----------
#define PIR 14
#define LDR 34
#define THERMISTOR 35
#define RELAY_LIGHT 26
#define RELAY_FAN 27

// ----------- Constants -----------
const int LDR_THRESHOLD = 100;
const int FAN_ADC_THRESHOLD = 650;

// ----------- Variables -----------
int motion = 0;
int ldrValue = 0;
int thermValue = 0;

void setup() {
  Serial.begin(115200);

  pinMode(PIR, INPUT);
  pinMode(RELAY_LIGHT, OUTPUT);
  pinMode(RELAY_FAN, OUTPUT);

  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  digitalWrite(RELAY_LIGHT, LOW);
  digitalWrite(RELAY_FAN, LOW);

  Serial.println("System Started (RAW Thermistor Mode)");
}

void loop() {

  motion = digitalRead(PIR);

  if (motion == HIGH) {

    Serial.println("\n===== MOTION DETECTED =====");

    // ----------- LDR -----------
    ldrValue = analogRead(LDR);
    Serial.print("LDR Value        : ");
    Serial.println(ldrValue);

    if (ldrValue > LDR_THRESHOLD) {
      Serial.println("Light Condition  : DARK → Light ON");
      digitalWrite(RELAY_LIGHT, HIGH);
    } else {
      Serial.println("Light Condition  : BRIGHT → Light OFF");
      digitalWrite(RELAY_LIGHT, LOW);
    }

    // ----------- THERMISTOR -----------
    thermValue = analogRead(THERMISTOR);

    Serial.println("\n--- Thermistor Data ---");
    Serial.print("ADC Reading      : ");
    Serial.println(thermValue);

    Serial.print("Threshold        : ");
    Serial.println(FAN_ADC_THRESHOLD);

    // ----------- FAN LOGIC -----------
    if (thermValue < FAN_ADC_THRESHOLD) {
      Serial.println("Fan Condition    : ON (ADC below threshold)");
      digitalWrite(RELAY_FAN, HIGH);
    } else {
      Serial.println("Fan Condition    : OFF (ADC above threshold)");
      digitalWrite(RELAY_FAN, LOW);
    }

    Serial.println("------------------------");
  }

  else {
    Serial.println("\n>>> NO MOTION → EVERYTHING OFF");

    digitalWrite(RELAY_LIGHT, LOW);
    digitalWrite(RELAY_FAN, LOW);
  }

  delay(500);
}