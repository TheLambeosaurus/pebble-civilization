#include <assert.h>
#include <stdio.h>
#include "../src/c/ages.h"

int main(void) {
  // All six ages, with both inputs, including the moment of rollover.
  const int goals[] = {0,1000,2500,4500,6500,9000};
  for (int i = 0; i < AGE_COUNT; i++) {
    int minute = 360 + goals[i]/10;
    assert(age_for(progress(goals[i],0)) == i);
    assert(age_for(progress(-1,minute)) == i);
    if (i) {
      assert(age_for(progress(goals[i]-1,1439)) == i-1);
      assert(age_for(progress(-1,minute-1)) == i-1);
    }
  }
  assert(age_for(progress(-1,1439)) == SPACE);
  assert(age_for(progress(-1,0)) == CAMP);
  assert(age_for(progress(0,1439)) == CAMP);
  assert(age_for(progress(100000,0)) == SPACE);
  puts("Step and day-cycle milestones passed.");
}
