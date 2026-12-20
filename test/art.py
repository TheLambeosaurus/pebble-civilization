"""Decode every resource, checking bounds and run widths against its source."""
import sys
from pathlib import Path
sys.path.insert(0, 'tools')
import landscapes as art

for draw in (art.camp, art.temple, art.castle, art.factory, art.city, art.space):
    art.pixels = [[0]*180 for _ in range(80)]
    art.rng = art.Random(717)
    art.valley()
    draw()
    art.foreground()
    data = Path('resources/art', draw.__name__+'.rle').read_bytes()
    assert len(data) <= 4096
    stream = iter(data)
    for expected in art.pixels:
        decoded = []
        while len(decoded) < 180:
            b = next(stream)
            n = (b >> 5) + 1
            if n == 8:
                n += next(stream)
            decoded.extend([b & 31]*n)
        assert decoded == expected
    assert next(stream, None) is None
print('Six panoramas decoded successfully.')
