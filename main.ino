// Arduino Smart Lamp RGB 💡
// Kontrol warna RGB dengan potensiometer dan tombol

const int redPin = 9;    // Pin LED merah
const int greenPin = 10; // Pin LED hijau
const int bluePin = 11;  // Pin LED biru

const int potPin = A0;    // Pin potensiometer
const int buttonPin = 2;  // Pin tombol

bool autoMode = false;   // Mode otomatis / manual
int lastButtonState = LOW;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP); // internal pull-up
  Serial.begin(9600);
}

void loop() {
  int buttonState = digitalRead(buttonPin);
  // Toggle mode saat tombol ditekan
  if (buttonState == LOW && lastButtonState == HIGH) {
    autoMode = !autoMode;
    delay(200); // debouncing
  }
  lastButtonState = buttonState;

  if (autoMode) {
    // Mode otomatis: warna transisi
    for (int i = 0; i <= 255; i++) {
      setColor(i, 255 - i, (i/2));
      delay(20);
    }
  } else {
    // Mode manual: kontrol pakai potensiometer
    int potValue = analogRead(potPin); // 0 - 1023
    int redVal = map(potValue, 0, 1023, 0, 255);
    int greenVal = 255 - redVal;
    int blueVal = (redVal + greenVal)/2;
    setColor(redVal, greenVal, blueVal);
  }
}

void setColor(int r, int g, int b) {
  analogWrite(redPin, r);
  analogWrite(greenPin, g);
  analogWrite(bluePin, b);
}
