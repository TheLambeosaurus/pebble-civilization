#pragma once

// If Pebble Health is unavailable, a minute of the day advances the same
// distance as ten steps, beginning at 06:00 and reaching orbit at 21:00.
enum { CAMP, TEMPLE, CASTLE, FACTORY, CITY, SPACE, AGE_COUNT };
static const int milestones[AGE_COUNT] = {0, 1000, 2500, 4500, 6500, 9000};

static inline int progress(int steps, int minutes) {
  if (steps >= 0) return steps;
  return minutes > 360 ? (minutes - 360) * 10 : 0;
}

static inline int age_for(int score) {
  int i = 0;
  while (i < SPACE && score >= milestones[i + 1]) ++i;
  return i;
}
