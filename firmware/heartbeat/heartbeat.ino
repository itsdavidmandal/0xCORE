// 0xCORE Heartbeat
// The core beats like a real heart: lub-dub, pause, lub-dub, pause.
// Each beat spreads outwards from the core to the triangle to the ring.
// Board: ESP32-C3 SuperMini, LED data on GPIO10. Needs the FastLED library.

#include <FastLED.h>

// ---- Your build ----
// How many LEDs are soldered in each part. Change these to match your build.
#define RING 24
#define TRIANGLE 15
#define CORE 7      // 6 in a circle + 1 in the middle, as in the drawings
#define N (RING + TRIANGLE + CORE)   // 46

// ---- Settings to play with ----
#define COLOUR CRGB(50, 150, 255)    // icy blue. For a red heart use CRGB(255, 0, 0)
#define BRIGHTNESS 160               // 0 to 255
#define BPM 60                       // beats per minute, 40 to 85
#define SECOND_THUMP 60              // strength of the "dub", in % of the "lub"

// Glow between beats and brightness at the top of a beat, 0 to 255
#define CORE_REST 16
#define CORE_PEAK 255
#define TRIANGLE_REST 10
#define TRIANGLE_PEAK 90
#define RING_REST 8
#define RING_PEAK 45

// ---- Timing, in milliseconds ----
#define PERIOD (60000UL / BPM)       // one full lub-dub and pause
#define RISE 50                      // how fast a thump lights up
#define FADE 330                     // how slowly it fades
#define DUB_AT 250                   // the second thump starts this long after the first
#define TRIANGLE_DELAY 35            // the triangle follows the core
#define RING_DELAY 70                // the ring follows the triangle

#if BPM < 40 || BPM > 85
#error "Set BPM between 40 and 85, so one beat can finish before the next starts"
#endif

CRGB leds[N];

// Strength of one thump, from 0.0 to 1.0, t milliseconds after it starts
float thump(long t) {
  if (t < 0 || t > RISE + FADE) return 0;
  if (t < RISE) return (float)t / RISE;
  float left = 1.0f - (float)(t - RISE) / FADE;
  return left * left;   // drops quickly at first, then slowly
}

// Strength of the whole lub-dub for a part that starts `wait` milliseconds late
float heartbeat(unsigned long now, unsigned long wait) {
  long t = (now + PERIOD - wait) % PERIOD;
  float lub = thump(t);
  float dub = thump(t - DUB_AT) * SECOND_THUMP / 100.0f;
  return max(lub, dub);
}

// Light one part of the shape
void drawPart(int first, int count, int rest, int peak, float strength) {
  CRGB c = COLOUR;
  c.nscale8_video(rest + (peak - rest) * strength);
  fill_solid(leds + first, count, c);
}

void setup() {
  FastLED.addLeds<WS2812B, 10, GRB>(leds, N);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, 400);  // stay within a 500 mA USB 2 port
  FastLED.setBrightness(BRIGHTNESS);
  FastLED.setDither(DISABLE_DITHER);               // dithering can flicker on camera
}

void loop() {
  unsigned long now = millis();
  drawPart(0, RING, RING_REST, RING_PEAK, heartbeat(now, RING_DELAY));
  drawPart(RING, TRIANGLE, TRIANGLE_REST, TRIANGLE_PEAK, heartbeat(now, TRIANGLE_DELAY));
  drawPart(RING + TRIANGLE, CORE, CORE_REST, CORE_PEAK, heartbeat(now, 0));
  FastLED.show();
  delay(8);   // about 100 frames a second
}
