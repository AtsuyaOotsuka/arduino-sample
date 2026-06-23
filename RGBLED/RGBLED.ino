#include <FastLED.h>  // Include FastLED library
#define NUM_LEDS 8    // Number of LEDs in the chain
#define DATA_PIN 6    // Data pin for LED control
#define DELAY 100

CRGB leds[NUM_LEDS];  // Array to hold LED color data
  
void setup() {
  FastLED.addLeds<NEOPIXEL, DATA_PIN>(leds, NUM_LEDS);  // Initialize LEDs
}

void loop() {

    leds[0] = CRGB::Red;   // Set the current LED to blue
    FastLED.show();           // Update LEDs
    delay(DELAY);                // Wait for a short period before moving to the next LED
    leds[1] = CRGB::Orange;   // Set the current LED to blue
    FastLED.show();           // Update LEDs
    delay(DELAY);                // Wait for a short period before moving to the next LED
    leds[2] = CRGB::Yellow;   // Set the current LED to blue
    FastLED.show();           // Update LEDs
    delay(DELAY);                // Wait for a short period before moving to the next LED
    leds[3] = CRGB::Green;   // Set the current LED to blue
    FastLED.show();           // Update LEDs
    delay(DELAY);                // Wait for a short period before moving to the next LED
    leds[4] = CRGB::Blue;   // Set the current LED to blue
    FastLED.show();           // Update LEDs
    delay(DELAY);                // Wait for a short period before moving to the next LED
    leds[5] = CRGB::BlueViolet;   // Set the current LED to blue
    FastLED.show();           // Update LEDs
    delay(DELAY);                // Wait for a short period before moving to the next LED
    leds[6] = CRGB::Violet;   // Set the current LED to blue
    FastLED.show();           // Update LEDs
    delay(DELAY);                // Wait for a short period before moving to the next LED
    leds[7] = CRGB::White;   // Set the current LED to blue
    FastLED.show();           // Update LEDs
    delay(DELAY);                // Wait for a short period before moving to the next LED

  for (int dot = NUM_LEDS; dot >= 0; dot--) {
    leds[dot] = CRGB::Black;  // Clear the current LED
    FastLED.show();           // Update LEDs
    delay(DELAY);                // Wait for a short period before moving to the next LED
  }
}
