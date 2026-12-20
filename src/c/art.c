#include "art.h"
#include "ages.h"

// The middle 144 columns of a 180x168 panorama fit the original display.
// Round screens use the extra scenery and have 6 units more head/foot room.
#ifdef PBL_ROUND
#define X(n) ((n) * PBL_DISPLAY_WIDTH / 180)
#define Y(n) (((n)+6) * PBL_DISPLAY_HEIGHT / 180)
#else
#define X(n) (((n)-18) * PBL_DISPLAY_WIDTH / 144)
#define Y(n) ((n) * PBL_DISPLAY_HEIGHT / 168)
#endif
#if PBL_DISPLAY_WIDTH >= 200
#define SMALL FONT_KEY_GOTHIC_18_BOLD
#define LARGE FONT_KEY_GOTHIC_24_BOLD
#else
#define SMALL FONT_KEY_GOTHIC_14_BOLD
#define LARGE FONT_KEY_GOTHIC_18_BOLD
#endif

// The first 22 indexes are shared with tools/landscapes.py.
enum { CLEAR, INK, NAVY, BLUE, FAR, MIST, AQUA, PINE, GREEN, LIME, GOLD, WHITE,
       PLASTER, STONE, WOOD, RED, ORANGE, SAND, SHADE, SNOW, LAMP, BRICK,
       SKY, HAZE, HORIZON, CLOUD, LABEL, COLOR_COUNT };
#ifdef PBL_COLOR
// Two bits per channel, in RGB order, plus opaque alpha.
#define RGB(r,g,b) (192 + (r)*16 + (g)*4 + (b))
static const uint8_t day[COLOR_COUNT] = {
  0, RGB(0,0,0),RGB(0,0,1),RGB(0,1,2),RGB(0,2,2),RGB(2,2,3),RGB(1,3,3),
  RGB(0,1,1),RGB(0,2,1),RGB(2,3,1),RGB(3,3,1),RGB(3,3,3),RGB(3,3,2),
  RGB(2,2,2),RGB(2,1,0),RGB(3,0,0),RGB(3,2,0),RGB(3,2,1),RGB(1,1,2),
  RGB(3,3,3),RGB(3,3,1),RGB(2,0,0),RGB(0,2,3),RGB(1,2,3),RGB(2,3,3),
  RGB(3,3,3),RGB(0,0,1)
};
static const uint8_t night[COLOR_COUNT] = {
  0, RGB(0,0,0),RGB(0,0,1),RGB(0,0,2),RGB(1,1,2),RGB(1,1,3),RGB(1,2,3),
  RGB(0,1,1),RGB(0,2,1),RGB(1,2,1),RGB(3,3,1),RGB(3,3,3),RGB(2,2,3),
  RGB(1,1,2),RGB(1,0,1),RGB(3,0,1),RGB(3,1,0),RGB(2,1,1),RGB(1,0,2),
  RGB(2,2,3),RGB(3,2,0),RGB(2,0,1),RGB(0,0,1),RGB(0,0,2),RGB(1,1,3),
  RGB(1,1,2),RGB(3,3,3)
};
#else
static const uint8_t light[COLOR_COUNT] = {
  0, 0,0,0,0,1,1,0,1,1,1,1,1,1,0,0,1,1,0,1,1,0,1,1,1,1,0
};
#endif
static GColor palette[COLOR_COUNT];
static GContext *canvas;
static uint8_t runs[4096];
static size_t length;
static int loaded = -1;

static void box(int x, int y, int w, int h, int color) {
  if (w <= 0 || h <= 0) return;
  int left = X(x), top = Y(y);
  graphics_context_set_fill_color(canvas, palette[color]);
  graphics_fill_rect(canvas, GRect(left, top, X(x+w)-left, Y(y+h)-top), 0, GCornerNone);
}

static void landscape(int age) {
  static const uint32_t ids[] = {RESOURCE_ID_CAMP, RESOURCE_ID_TEMPLE, RESOURCE_ID_CASTLE,
                                 RESOURCE_ID_FACTORY, RESOURCE_ID_CITY, RESOURCE_ID_SPACE};
  if (age != loaded) {
    length = resource_load(resource_get_handle(ids[age]), runs, sizeof(runs));
    loaded = age;
  }
  // Five low bits identify the color, high bits encode lengths 1..7 or
  // an extended run. The generated resources never cross a scan line.
  int x = 0, y = 50;
  for (size_t i = 0; i < length; i++) {
    int c = runs[i] & 31, n = 1 + (runs[i] >> 5);
    if (n == 8 && i+1 < length) n += runs[++i];
    if (c && c < COLOR_COUNT) {
#ifdef PBL_BW
      // Separate mountain faces and give leaf shadows, roofs and timber
      // their own texture on 1-bit displays.
      if (c == FAR || c == MIST || c == PINE || c == WOOD || c == SAND || c == STONE) {
        bool dense = c == PINE || c == WOOD || c == FAR;
        box(x, y, n, 1, dense ? INK : WHITE);
        for (int j = (y*2 - x + 180) % 4; j < n; j+=4)
          box(x+j, y, 1, 1, dense ? WHITE : INK);
      } else
#endif
      box(x, y, n, 1, c);
    }
    x += n;
    if (x == 180) { x = 0; ++y; }
  }
}

static void disk(int x, int y, int r, int c) {
  graphics_context_set_fill_color(canvas, palette[c]);
  graphics_fill_circle(canvas, GPoint(X(x), Y(y)), X(90+r)-X(90));
}

static void sky(int hour, int frame) {
  bool dark = hour >= 20 || hour < 6;

  for (int i = 0; i < COLOR_COUNT; ++i) {
#ifdef PBL_COLOR
    palette[i].argb = dark ? night[i] : day[i];
#else
    palette[i] = light[i] ? GColorWhite : GColorBlack;
#endif
  }
#ifdef PBL_COLOR
  if (hour == 6 || hour == 18 || hour == 19) {
    palette[SKY] = GColorFromHEX(0x5500AA);
    palette[HAZE] = GColorFromHEX(0xFF5555);
    palette[HORIZON] = GColorFromHEX(0xFFAA55);
    palette[CLOUD] = GColorFromHEX(0xFFFFAA);
    palette[LABEL] = GColorWhite;
  }
#else
  if (dark) {
    palette[SKY] = palette[HAZE] = palette[HORIZON] = GColorBlack;
    palette[LABEL] = GColorWhite;
  }
#endif
  box(0, -6, 180, 51, SKY);
  box(0, 45, 180, 15, HAZE);
  box(0, 60, 180, 52, HORIZON);
  if (dark) {
    for (int i = 0; i < 46; ++i) {
      int x = (i*47+3)%180, y = (i*37+i*i+3)%70;
      if (y < 19 && x > 39 && x < 141) continue;
      box(x,y,1,1,WHITE);
      if ((i+frame/3)%17 == 0) {
        box(x-1,y,3,1,WHITE);
        box(x,y-1,1,3,WHITE);
      }
    }
    disk(151,57,9,PLASTER);
    disk(155,54,8,HAZE);
  } else {
    disk(151,57,10,PBL_IF_COLOR_ELSE(GOLD,INK));
    disk(151,57,8,WHITE);
    for (int i = 0; i < 3; ++i) {
      int x = (i*73+frame/3+46)%224-22, y = 58+i*4;
      box(x-20,y,37,3,CLOUD);
      box(x-13,y-3,25,4,CLOUD);
      box(x-5,y-6,11,5,CLOUD);
    }
    for (int i = 0; i < 3; i++) {
      int x = (frame+52+i*9)%190-4, y = 62+(i==1 ? 3 : 0);
      int d = (i+frame/2)%2;
      box(x-2,y-d,2,1,NAVY);
      box(x+2,y-d,2,1,NAVY);
      box(x,y,2,1,NAVY);
    }
  }
}

static void walker(int x, int y, int frame, int coat) {
  int stride = frame%2;
  box(x-2,y-10,5,5,INK);
  box(x-1,y-9,4,3,SAND);
  box(x+1,y-8,1,1,INK);
  box(x-3,y-5,6,4,INK);
  box(x-2,y-5,4,3,coat);
  box(x-1-stride,y-1,2,2,INK);
  box(x+1+stride,y-1,2,2,INK);
}

static void vehicle(int x, int y, int c, int frame) {
  box(x-6,y-7,11,6,INK);
  box(x-5,y-6,8,4,AQUA);
  box(x-9,y-4,19,5,INK);
  box(x-8,y-3,17,3,c);
  box(x+8,y-3,2,2,LAMP);
  for (int i = -5; i <= 5; i+=10) {
    disk(x+i,y,2,INK);
    box(x+i,y,1+frame%2,1,WHITE);
  }
}

static void smoke(int x, int y, int frame) {
  for (int i = 0; i < 5; i++) {
    int d = (frame+i*5)%25;
    disk(x+d/2,y-d,1+d/7, i%2 ? SNOW : STONE);
  }
}

static void animate(int age, int t, bool preview) {
  // Ripples and the traffic along the bank.
  for (int i = 0; i < 9; ++i)
    box((23*i+t)%180,122+(i*5)%7,2+(t+i)%7,1,WHITE);
  int x = (t*2+68)%222-18;
  if (age <= CASTLE) {
    walker((t+77)%190-5,115,t,RED);
    walker((t+123)%190-5,114,t+1,BLUE);
  }
  if (age == CAMP) {
    box(87,102,10,6,RED);
    box(88,100-(t%3),3,7,ORANGE);
    box(94,99+(t%4),2,7,ORANGE);
    box(90,103,4,5,GOLD);
    box(92,101-(t%3),1,5,WHITE);
    for (int i = 0; i < 4; ++i) box(86+(t+i*3)%11,97-(t+i*7)%12,1,2,GOLD);
  } else if (age == TEMPLE) {
    for (int p = 0; p < 2; p++) {
      int a = p ? 113 : 65;
      box(a-2,103,5,2,INK);
      box(a,102,1,9,INK);
      box(a-1,99,3,4,ORANGE);
      box(a,97+(p+t)%3,1,5,GOLD);
    }
  } else if (age == CASTLE) {
    for (int i = 0; i < 3; ++i) {
      int a = i==2 ? 90 : (i ? 116 : 64);
      int b = i==2 ? 57 : 65;
      box(a+9,b+(t/2+i)%2,6,4,RED);
      box(a+9,b+1+(t/2+i)%2,4,1,GOLD);
    }
  } else if (age == FACTORY) {
    smoke(57,72,t);
    smoke(73,64,t+4);
    smoke(115,73,t+6);
    vehicle(x-20,114,BRICK,t);
    vehicle(x,114,RED,t);
    box(x+3,102,4,11,INK);
    box(x+2,102,6,2,INK);
    box(x-8,103,8,8,INK);
    box(x-6,104,5,4,LAMP);
    smoke(x+4,101,t);
  } else if (age == CITY) {
    vehicle(x,114,RED,t);
    vehicle((x+104)%222,114,GOLD,t);
    int a = (t*3+25)%200-10;
    box(a-8,61,16,2,WHITE);
    box(a-8,58,2,4,RED);
    box(a-3,59,4,6,SNOW);
  } else {
    // The ship lifts clear of its launch tower before cycling back.
    int flight = t%28, y = 103;
    // Preview is only 15 frames long and should include a launch.
    if (preview) flight = t%15 + 7;
    if (flight > 11) y -= (flight-11)*(flight-11)/2;
    if (y < 19) return;
    for (int j = 0; j < 7; ++j) box(88-j,y-34+j*2,2*j+1,2,RED);
    box(82,y-21,13,22,INK);
    box(83,y-21,8,21,WHITE);
    box(91,y-21,3,21,STONE);
    disk(88,y-16,4,NAVY);
    disk(88,y-16,2,AQUA);
    for (int i = 0; i < 7; i++) {
      box(81-i,y-9+i*2,2+i,2,RED);
      box(94,y-9+i*2,2+i,2,RED);
    }
    box(84,y,9,3,INK);
    if (flight >= 8) {
      box(85,y+3,7,4+t%4,ORANGE);
      box(87,y+3,3,6+t%4,GOLD);
    }
  }
}

static void label(const char *text, int center, int y, bool big, int c) {
  GFont font = fonts_get_system_font(big ? LARGE : SMALL);
  graphics_context_set_text_color(canvas, palette[c]);
  graphics_draw_text(canvas, text, font,
    GRect(X(center)-PBL_DISPLAY_WIDTH/2, Y(y), PBL_DISPLAY_WIDTH, 38),
    GTextOverflowModeTrailingEllipsis, GTextAlignmentCenter, NULL);
}

// Each glyph is seven by ten square cells. Draw a single shadow pass first
// so adjacent cells meet without dark seams.
static const uint8_t digits[11][10] = {
  {62,127,99,99,99,99,99,99,127,62},
  {12,28,60,12,12,12,12,12,63,63},
  {62,127,99,3,7,14,28,56,127,127},
  {126,127,3,3,30,31,3,3,127,126},
  {6,14,30,54,102,102,127,127,6,6},
  {127,127,96,96,126,127,3,99,127,62},
  {30,62,96,96,126,127,99,99,127,62},
  {127,127,3,6,6,12,12,24,24,24},
  {62,127,99,99,62,127,99,99,127,62},
  {62,127,99,99,127,63,3,3,62,60},
  {0,0,3,3,0,0,3,3,0,0}
};

static void clock_face(const struct tm *now, int battery) {
  char date[26];
  strftime(date, sizeof(date), "%a %d %b", now);
  for (char *p = date; *p; p++) if (*p >= 'a' && *p <= 'z') *p -= 32;
  int top = PBL_IF_ROUND_ELSE(3,0);
  label(date, 77, top, false, LABEL);
  box(113,top+6,15,8,LABEL);
  box(128,top+8,2,4,LABEL);
  box(114,top+7,13,6,SKY);
  box(115,top+8,(11*battery+99)/100,4,LABEL);
  int h = now->tm_hour, m = now->tm_min;
  h = (h+11)%12+1;
  int glyphs[] = {h/10,h%10,10,m/10,m%10};
  int first = h < 10;
  label(now->tm_hour < 12 ? "AM" : "PM", first ? 141 : 152, top+28, false, LABEL);
  for (int bg = 1; bg >= 0; --bg) {
    int x = first ? 50 : 37;
    for (int i = first; i < 5; ++i) {
      int digit = glyphs[i];
      for (int row = 0; row < 10; row++) {
        int bits = digits[digit][row];
        int col = 0;
        while (bits) {
          if (!(bits&1)) { ++col; bits >>= 1; continue; }
          int start = col;
          while (bits&1) { ++col; bits >>= 1; }
          int w = (digit == 10 ? 2 : 7);
          box(x+3*(w-col)-bg,top+20+row*3-bg,3*(col-start)+bg*2,3+bg*4,
              bg ? INK : WHITE);
        }
      }
      x += (digit == 10 ? 10 : 25);
    }
  }
}

static void status(int age, int score, int steps, bool preview) {
  static const char *names[] = {"STONE AGE","ANCIENT","MEDIEVAL","INDUSTRIAL","MODERN","SPACE AGE"};
  char info[32];
  box(0,130,180,45,NAVY);
  label(names[age],90,127,true,GOLD);
  if (preview) {
    snprintf(info,sizeof(info),"TOUR %d / 6",age+1);
  } else if (steps < 0) {
    snprintf(info,sizeof(info),"DAY CYCLE");
  } else {
    snprintf(info,sizeof(info),"%d STEPS",steps);
  }
  label(info,90,149,false,WHITE);
  // Finished eras stay filled. The current segment records progress
  // to the next landmark, and fills in the guided tour.
  for (int i = 0; i < AGE_COUNT; ++i) {
    int x = 37+18*i;
    int filled = 0;
    if (i < age || (age == i && (i == SPACE || preview))) filled = 16;
    else if (age == i) filled = 1 + 15*(score-milestones[i])/(milestones[i+1]-milestones[i]);
    box(x,147,16,3,PBL_IF_COLOR_ELSE(SHADE,WHITE));
    box(x+1,148,14,1,PBL_IF_COLOR_ELSE(SHADE,NAVY));
    box(x,147,filled,3,i < age ? AQUA : GOLD);
  }
}

void draw_watch(GContext *ctx, const struct tm *now, int steps, int battery,
                int preview_age, int frame) {
  canvas = ctx;
  int score = progress(steps,now->tm_hour*60+now->tm_min);
  int age = preview_age < 0 ? age_for(score) : preview_age;
  graphics_context_set_antialiased(ctx, false);
  sky(now->tm_hour,frame);
  landscape(age);
  animate(age,frame,preview_age >= 0);
  clock_face(now,battery);
  status(age,score,steps,preview_age >= 0);
}
