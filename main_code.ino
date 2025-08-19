#include <IRremote.h> // Include the IR remote library

// Pin assignments for the 7-segment display
byte segments[] = {2, 3, 4, 5, 6, 7, 8};  // Pins connected to a, b, c, d, e, f, g

// LED and Relay pins
const int blinkLedPin = 9;  // LED that blinks during countdown
const int endLedPin = 10;   // LED that glows for 2 seconds at the end
const int relayPin = 12;    // Relay controlling the motor
const int irReceiverPin = 11;  // IR receiver connected to pin 11

// Set up the IR receiver
IRrecv irrecv(irReceiverPin);
decode_results results;

// Code to start countdown (replace with your remote button's code)
const unsigned long START_COUNTDOWN_CODE = 0x1FE48B7; // Example code (use actual code for your remote)

// Digit patterns for numbers 0-9 (for common anode display)
int numberPatterns[10][7] = {
  {LOW, LOW, LOW, LOW, LOW, LOW, HIGH}, // 0
  {HIGH, LOW, LOW, HIGH, HIGH, HIGH, HIGH}, // 1
  {LOW, LOW, HIGH, LOW, LOW, HIGH, LOW}, // 2
  {LOW, LOW, LOW, LOW, HIGH, HIGH, LOW}, // 3
  {HIGH, LOW, LOW, HIGH, HIGH, LOW, LOW}, // 4
  {LOW, HIGH, LOW, LOW, HIGH, LOW, LOW}, // 5
  {LOW, HIGH, LOW, LOW, LOW, LOW, LOW}, // 6
  {LOW, LOW, LOW, HIGH, HIGH, HIGH, HIGH}, // 7
  {LOW, LOW, LOW, LOW, LOW, LOW, LOW}, // 8
  {LOW, LOW, LOW, LOW, HIGH, LOW, LOW}  // 9
};

void setup() {
  // Initialize 7-segment display pins as output
  for (byte i = 0; i < 7; i++) {
    pinMode(segments[i], OUTPUT);
  }

  // Initialize LEDs, relay, and IR receiver
  pinMode(blinkLedPin, OUTPUT);
  pinMode(endLedPin, OUTPUT);
  pinMode(relayPin, OUTPUT);
  irrecv.enableIRIn(); // Start the IR receiver

  // Ensure the relay is off initially
  digitalWrite(relayPin, HIGH);
}

void displayNumber(int number) {
  // Display the given number on the 7-segment display
  for (int i = 0; i < 7; i++) {
    digitalWrite(segments[i], numberPatterns[number][i]);
  }
}

void blinkLED(int count, int duration) {
  // Blink the LED 'count' times with each blink lasting 'duration' milliseconds
  for (int i = 0; i < count; i++) {
    digitalWrite(blinkLedPin, HIGH);  // Turn LED on
    delay(duration);
    digitalWrite(blinkLedPin, LOW);   // Turn LED off
    delay(duration);
  }
}

void countdown() {
  // Start countdown from 9 to 0
  for (int i = 9; i >= 0; i--) {
    displayNumber(i);

    // Calculate blink count and duration based on countdown value
    int blinkCount = map(i, 9, 0, 1, 5);      // Increase blinks from 1 at 9 to 5 at 0
    int blinkDuration = map(i, 9, 0, 300, 100); // Decrease blink duration as countdown progresses

    if (i > 0) {
      // Blink progressively more as we approach 0
      blinkLED(blinkCount, blinkDuration);
      delay(1000); // Wait 1 second before the next number
    } else {
      // When the countdown reaches 0, turn on relay and end LED
      digitalWrite(endLedPin, HIGH);  // Turn on end LED
      digitalWrite(relayPin, LOW);   // Activate relay (start motor)
      delay(2000);                    // Keep them on for 2 seconds
      digitalWrite(endLedPin, LOW);   // Turn off end LED
      digitalWrite(relayPin, LOW);    // Deactivate relay (stop motor)
    }
  }
}

void loop() {
  // Check if a signal is received from the IR remote
  if (irrecv.decode(&results)) {
    if (results.value == START_COUNTDOWN_CODE) { // Check for the start countdown code
      countdown(); // Start the countdown if the specified button is pressed
    }
    irrecv.resume(); // Receive the next value
  }
}
