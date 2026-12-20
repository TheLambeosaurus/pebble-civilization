#pragma once
#include <pebble.h>

void draw_watch(GContext *ctx, const struct tm *now, int steps, int battery,
                int preview_age, int frame);
