// 0xCORE LED test
// Board: ESP32-C3 SuperMini, LED data on GPIO10. Needs the FastLED library.
// Run this first: it shows whether every LED works and where each part starts.

#include <FastLED.h>

// How many LEDs are soldered in each part. Change these to match your build.
#define RING 24
#define TRIANGLE 15
#define CORE 6      // 5 in a circle + 1 in the middle (the drawings show 7)
#define N (RING + TRIANGLE + CORE)   // 45

CRGB leds[N];

void setup() {
  Serial.begin(115200);
  FastLED.addLeds<WS2812B, 10, GRB>(leds, N);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, 400);  // stay within a 500 mA USB 2 port
  FastLED.setBrightness(40);
}

void loop() {
  // 1) First LED green, last LED red
  FastLED.clear();
  leds[0] = CRGB::Green;
  leds[N - 1] = CRGB::Red;
  FastLED.show();
  Serial.println("First = green, last = red");
  delay(4000);

  // 2) Each part in its own colour
  fill_solid(leds, RING, CRGB::Blue);
  fill_solid(leds + RING, TRIANGLE, CRGB::Green);
  fill_solid(leds + RING + TRIANGLE, CORE, CRGB::Red);
  FastLED.show();
  Serial.println("Ring blue, triangle green, core red");
  delay(5000);

  // 3) One white dot walks through every LED
  for (int i = 0; i < N; i++) {
    FastLED.clear();
    leds[i] = CRGB::White;
    FastLED.show();
    Serial.print("LED ");
    Serial.println(i + 1);
    delay(300);
  }
}
