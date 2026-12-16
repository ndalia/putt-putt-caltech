"""Generate the restoration's original demo tones (no third-party recordings)."""
from pathlib import Path
import math
import struct
import wave

RATE = 22050
ROOT = Path(__file__).parent

def tone(name, frequencies, duration):
    samples = []
    for i in range(int(RATE * duration)):
        t = i / RATE
        frequency = frequencies[min(int(t / duration * len(frequencies)), len(frequencies) - 1)]
        envelope = min(1, t * 40) * min(1, (duration - t) * 20)
        samples.append(int(3500 * envelope * math.sin(2 * math.pi * frequency * t)))
    with wave.open(str(ROOT / name), 'wb') as output:
        output.setparams((1, 2, RATE, 0, 'NONE', 'not compressed'))
        output.writeframes(struct.pack('<' + 'h' * len(samples), *samples))

for name, notes in {
    'bounce.wav': [240, 180], 'hole.wav': [392, 523, 659],
    'friction.wav': [100, 80], 'coin.wav': [880, 1175],
    'freeze.wav': [660, 440, 220], 'bouncy_ball.wav': [220, 440],
}.items():
    tone(name, notes, .2)
for name, notes in {
    'music4.wav': [262, 330, 392, 330, 294, 349, 440, 349],
    'music1.wav': [294, 370, 440, 370, 330, 392, 494, 392],
    'music3.wav': [330, 392, 494, 392, 349, 440, 523, 440],
}.items():
    tone(name, notes, 4)
