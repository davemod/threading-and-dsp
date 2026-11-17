"""Generate repeatable PCM assets without storing large binaries in Git."""
import math
import sys
import wave
from array import array
from pathlib import Path

folder = Path(sys.argv[1])
folder.mkdir(parents=True, exist_ok=True)
for name, rate, seconds, channels in [('long', 48000, 600, 2), ('one-shot', 192000, 5, 24)]:
    with wave.open(str(folder / (name + '.wav')), 'wb') as output:
        output.setparams((channels, 2, rate, 0, 'NONE', ''))
        for second in range(1 if name == 'long' else seconds):
            block = array('h')
            for i in range(rate):
                t = second + i / rate
                envelope = min(1, t * 80) * math.exp(-0.8 * t) * min(1, (seconds - t) * 40)
                amplitude = 4500 * envelope * math.sin(2 * math.pi * 220 * t)
                block.extend((int(amplitude),) * channels)
            if sys.byteorder != 'little':
                block.byteswap()
            for _ in range(seconds if name == 'long' else 1):
                output.writeframesraw(block)
