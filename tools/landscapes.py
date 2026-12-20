"""Draw the six skylines and pack horizontal runs into watch resources.

Coordinates are for a 180-wide panorama. A 144-wide watch crops the ends.
No external dependencies. Run from the project directory with python3.
"""
from pathlib import Path
from random import Random

(clear, ink, navy, blue, far, mist, aqua, pine, green, lime, gold, white,
 plaster, stone, wood, red, orange, sand, shade, snow, lamp, brick) = range(22)


def box(x, y, w, h, c):
    left, right = max(0, x), min(180, x+w)
    if right > left:
        for j in range(max(y, 50), min(y+h, 130)):
            pixels[j-50][left:right] = [c] * (right-left)


def dot(x, y, c):
    box(x, y, 1, 1, c)


def stroke(x, y, x2, y2, c):
    n = max(1, abs(x2-x), abs(y2-y))
    for i in range(n+1):
        dot(x+(x2-x)*i//n, y+(y2-y)*i//n, c)


def peak(x, base, w, h, left, right, edge=ink):
    for i in range(h+1):
        width = i*w//h
        box(x-width, base-h+i, 2*width+1, 1, edge)
        box(x-width+1, base-h+i, width, 1, left)
        box(x+1, base-h+i, width-1, 1, right)


def tree(x, y, h):
    box(x-1, y-h, 2, h, ink)
    for i in range(3):
        peak(x, y-h//2+i*h//6, h//6+i, h//2, lime if i == 0 else green, pine)


def valley():
    for x, y, w in [(4, 72, 50), (52, 77, 42), (115, 73, 44),
                    (177, 68, 42), (33, 64, 34), (145, 67, 32)]:
        for j in range(107-y):
            d = j*w//(107-y)
            box(x-d, y+j, d+1, 1, mist)
            box(x+1, y+j, d, 1, far)
            if j <= 6:
                box(x-d, y+j, d*2+1, 1, snow)
            elif j <= 11:
                for k in [-d+2, 1, d//2]:
                    if rng.randrange(5) >= j-7:
                        box(x+k, y+j, 2, 1, snow)
    for x in range(180):
        h = 5 + abs(x-90)//6 + rng.randrange(4)
        box(x, 105-h, 1, h, far)
        box(x, 110-h, 1, h, pine)
    box(0, 104, 180, 16, green)
    box(0, 109, 180, 3, lime)
    for i in range(92):
        box(rng.randrange(180), rng.randrange(105, 111), rng.randrange(1, 5), 1, lime)
    for x in range(0, 180, 6):
        if abs(x-90) > 42:
            tree(x, rng.randrange(101, 109), rng.randrange(12, 26))


def foreground():
    for x in [3, 14, 22, 31, 147, 158, 169, 179]:
        tree(x, 111+rng.randrange(3), rng.randrange(14, 32))
    box(0, 113, 180, 5, sand)
    box(0, 117, 180, 1, wood)
    for _ in range(28):
        box(rng.randrange(180), rng.randrange(113, 117), rng.randrange(1, 5), 1, plaster)
    box(0, 118, 180, 3, pine)
    box(0, 121, 180, 9, blue)
    box(0, 121, 180, 1, aqua)
    for _ in range(62):
        box(rng.randrange(180), rng.randrange(122, 130), rng.randrange(2, 11), 1, rng.choice([aqua, far]))
    for x in range(180):
        if rng.randrange(3) == 0:
            box(x, 118, 2, rng.randrange(1, 4), green)
        if abs(x-90) > 65:
            h = rng.randrange(1, 5) + (abs(x-90)-65)//3
            box(x, 130-h, 1, h, ink)
            dot(x, 130-h, lime)


def camp():
    # A circle of standing stones beyond the tents.
    for x, h in [(57, 23), (67, 25), (78, 28), (90, 28), (101, 26), (113, 24)]:
        box(x, 104-h, 7, h, navy)
        box(x+1, 105-h, 4, h-1, stone)
        box(x+1, 105-h, 1, h-1, plaster)
        box(x-1, 100-h, 11, 5, ink)
        box(x, 101-h, 10, 3, stone)
        box(x, 101-h, 10, 1, plaster)
    for x, y, w in [(41,106,11), (115,104,14), (62,110,18), (131,111,15)]:
        for dx in [-1, 1]:
            stroke(x+dx*(w+2), y+1, x-dx*4, y-2*w-5, ink)
        peak(x, y, w, w*2, sand, wood)
        for j in range(7):
            box(x-j-6, y-w+j, 12+2*j, 1, red if j < 4 else orange)
        peak(x, y, w//2, w, ink, ink)
        stroke(x-w, y-2, x-1, y-w*2+3, plaster)
    for x in [81, 87, 94, 100]:
        box(x, 109+abs(90-x)//6, 5, 2, ink)
        box(x, 108+abs(90-x)//6, 4, 1, stone)
    box(86, 108, 13, 2, wood)


def temple():
    for x, y, w in [(54, 102, 25), (123, 104, 33)]:
        peak(x, y, w, w, sand, wood, brick)
        for i in range(0, w, 3):
            box(x-i, y-w+i, i, 1, plaster)
    for x in [42, 137]:
        peak(x, 82, 3, 7, gold, orange)
        box(x-3, 82, 7, 26, ink)
        box(x-2, 82, 3, 25, plaster)
        box(x+1, 82, 2, 25, sand)
        box(x-5, 105, 11, 4, wood)
    box(62, 82, 57, 25, ink)
    for x in range(63, 119, 10):
        box(x, 84, 5, 22, sand)
        box(x, 84, 2, 22, white)
        box(x-1, 84, 7, 3, plaster)
        box(x-1, 103, 7, 2, plaster)
    peak(90, 81, 33, 18, plaster, plaster)
    peak(90, 79, 24, 12, brick, wood)
    peak(90, 77, 5, 6, gold, orange, gold)
    box(58, 81, 65, 4, ink)
    box(59, 82, 63, 2, gold)
    for j in range(3):
        box(60-j*3, 105+j*2, 61+6*j, 2, wood)
        box(61-j*3, 105+j*2, 59+6*j, 1, plaster)


def house(x, y, w):
    box(x-w, y-13, 2*w+1, 14, ink)
    box(x-w+1, y-12, 2*w-1, 12, sand)
    box(x-w+1, y-8, w, 8, plaster)
    box(x-3, y-6, 5, 6, wood)
    box(x+4, y-7, 3, 4, lamp)
    peak(x, y-9, w+3, 10, orange, red)


def tower(x, y, w, flag=False):
    box(x-w, y, 2*w+1, 108-y, ink)
    box(x-w+1, y, 2*w-1, 107-y, stone)
    box(x-w+1, y, w+1, 107-y, plaster)
    for j in range(y+3, 102, 10):
        box(x-2, j, 3, 6, navy)
        box(x-1, j+1, 1, 4, lamp)
        box(x-w+2, j+5, 2, 1, stone)
    box(x-w-1, y, w*2+3, 2, ink)
    peak(x, y-1, w+3, w+7, red, brick)
    stroke(x-w, y-3, x, y-w-7, orange)
    if flag:
        box(x, y-w-16, 1, 9, ink)
        box(x+1, y-w-16, 10, 5, red)
        box(x+2, y-w-15, 6, 1, gold)
        box(x+11, y-w-15, 2, 3, red)


def castle():
    tower(76, 85, 6)
    tower(104, 83, 6)
    tower(90, 82, 9, True)
    box(61, 92, 59, 18, ink)
    box(62, 94, 57, 15, stone)
    for x in range(62, 118, 5):
        box(x, 89, 4, 5, ink)
        box(x+1, 90, 2, 4, plaster)
        box(x, 95, 4, 2, plaster)
    for x in [64, 116]:
        tower(x, 88, 7, True)
    for x in [49, 131]:
        house(x, 110, 9)
    box(82, 98, 17, 12, plaster)
    box(84, 99, 13, 11, ink)
    box(86, 98, 9, 12, ink)
    for x in [86, 89, 92, 95]:
        box(x, 102, 1, 8, wood)
    box(84, 104, 13, 1, stone)
    box(82, 110, 17, 3, sand)


def factory():
    for x, y in [(57, 73), (73, 65), (115, 74)]:
        box(x-4, y, 9, 38, ink)
        box(x-3, y, 7, 37, brick)
        box(x-3, y, 4, 37, red)
        for k in range(2, 22, 7):
            box(x-3, y+k, 7, 3, plaster)
        box(x-5, y, 11, 2, ink)
    for x in [46, 66, 86, 106]:
        for j in range(10):
            box(x+18-j*2, 84+j, j*2+2, 1, ink)
            box(x+19-j*2, 84+j, max(0, j*2-2), 1, aqua)
        box(x, 94, 20, 16, ink)
        box(x+1, 95, 19, 14, brick)
        for j in range(4):
            box(x+2+j*4, 98, 3, 7, ink)
            box(x+2+j*4, 98, 2, 5, lamp)
    house(132, 110, 10)
    for x in range(0, 180, 5):
        box(x, 113, 3, 4, wood)
    box(0, 114, 180, 1, ink)


def highrise(x, y, w):
    box(x, y, w, 110-y, ink)
    box(x+1, y+1, w-2, 108-y, navy)
    box(x+1, y+1, 2, 108-y, aqua)
    box(x+w-5, y+1, 4, 108-y, shade)
    for j in range(y+4, 108, 5):
        for i in range(x+4, x+w-3, 4):
            box(i, j, 2, 3, rng.choice([lamp, aqua, mist, blue]))


def city():
    for x in range(35, 146, 9):
        box(x, 79+rng.randrange(13), 8, 28, far)
    for x, y, w in [(48,75,18), (74,69,17), (115,72,16), (97,80,17),
                    (37,91,20), (60,84,19), (123,91,18)]:
        box(x+4, y-4, w-9, 5, navy)
        box(x+6, y-9, 1, 7, ink)
        dot(x+6, y-10, red)
        highrise(x, y, w)
    box(85, 88, 18, 22, ink)
    for y in range(89, 110, 4):
        box(86, y, 16, 2, aqua)
    box(0, 113, 180, 5, stone)
    for x in range(0, 180, 8):
        box(x, 115, 4, 1, white)


def space():
    for x, w in [(47, 15), (129, 19), (70, 17), (112, 13)]:
        for i in range(w+1):
            d = int((w*w - (w-i)**2)**0.5)
            box(x-d, 106-w+i, d*2+1, 1, ink)
            box(x-d+1, 106-w+i, d*2-1, 1, aqua)
            box(x-d+1, 106-w+i, d, 1, mist)
            dot(x-d//2, 106-w+i, white)
            dot(x+d//2, 106-w+i, blue)
        box(x-w, 105, 2*w+1, 5, navy)
    for j in range(73, 106, 8):
        box(100, j, 11, 9, ink)
        stroke(101, j, 109, j+7, orange)
        stroke(101, j+7, 109, j, red)
    box(97, 76, 14, 2, stone)
    box(72, 108, 39, 3, ink)
    box(76, 106, 31, 2, stone)


def encode():
    out = bytearray()
    for row in pixels:
        x = 0
        while x < len(row):
            n = 1
            while x+n < len(row) and row[x+n] == row[x]:
                n += 1
            out.append((min(7, n-1) << 5) | row[x])
            if n >= 8:
                out.append(n-8)
            x += n
    return out


if __name__ == '__main__':
    for draw in [camp, temple, castle, factory, city, space]:
        pixels = [[0]*180 for _ in range(80)]
        rng = Random(717)
        valley()
        draw()
        foreground()
        data = encode()
        assert len(data) <= 4096
        Path('resources/art', draw.__name__+'.rle').write_bytes(data)
        print(draw.__name__, len(data))
