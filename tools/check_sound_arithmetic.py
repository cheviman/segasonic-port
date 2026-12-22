"""Over every input: the sound C's arithmetic on whole values against the processor's steps it replaces
(tools/core/z80/sound_tidy.py). Needs numpy. Says which differ and ends with 1, or ends with 0."""
import sys

import numpy as np


def shift_add(factor, value):
    """multiply_bytes as the processor does it: (result, its timing calls), factor and value bytes."""
    factor, word, calls = factor & 0xFF, value << 8, [35]
    for turn in range(8):
        carry, word = word >> 15, (word * 2) & 0xFFFF
        if turn < 7:
            if carry:
                word = (word + factor) & 0xFFFF
                calls.append(11)
            calls.append(21 if turn < 6 else 16)
        elif carry:
            word = (word + factor) & 0xFFFF
            calls.append(21)
        else:
            calls.append("6 cycles")
    return word, calls


def product(factor, value):
    """multiply_bytes as written."""
    calls = [35]
    for turn in range(7):
        if (value << turn) & 0x80:
            calls.append(11)
        calls.append(21 if turn < 6 else 16)
    calls.append(21 if value & 1 else "6 cycles")
    return (value * factor) & 0xFFFF, calls


def main():
    words = np.arange(0x10000, dtype=np.uint32)
    low, high = words & 0xFF, words >> 8
    bytes_ = np.arange(0x100, dtype=np.uint32)
    # every word against every byte
    word, byte = words[:, None], bytes_[None, :]
    detune = np.where(byte & 0x80, byte | 0xFF00, byte)
    found = {
        "multiply_bytes": all(shift_add(f, v) == product(f, v) for f in range(256) for v in range(256)),
        # retune_voice: fm_detune added with its sign, then the octave (the note's high nibble) into bits 11-13 up
        "detune": np.array_equal((word + (byte | np.where(byte >> 7, 0xFF00, 0))) & 0xFFFF, (word + detune) & 0xFFFF),
        "octave": np.array_equal((word & 0xFF) | (((((byte & 0xF0) >> 1) + (word >> 8)) & 0xFF) << 8),
                                 (word + ((byte & 0xF0) << 7)) & 0xFFFF),
        # a word shifted by bytes and carry
        "shift up": np.array_equal((((low << 1) & 0xFF) | ((((high << 1) | (low >> 7)) & 0xFF) << 8)),
                                   (words << 1) & 0xFFFF),
        "shift down": np.array_equal((((low >> 1) | ((high & 1) << 7)) | ((high >> 1) << 8)), words >> 1),
        # a byte turned four times is its nibbles swapped
        "nibbles": all(turned(b) == ((b >> 4) | (b << 4)) & 0xFF for b in range(256)),
        # a word of two bytes put together is the word; its parts added one by one are the word added
        "parts": np.array_equal((high << 8) | low, words)
        and np.array_equal((((word + (byte * 0x101 & 0x7FF)) & 0xFFFF) + (byte * 0x101 & 0xF800)) & 0xFFFF,
                           (word + byte * 0x101) & 0xFFFF),
        "masks before a shift": np.array_equal((words << 7) & 0x7800, (words & 0xF0) << 7),
    }
    for name, same in found.items():
        print(f"{name:22}{'the same' if same else 'DIFFERS'}")
    return 0 if all(found.values()) else 1


def turned(byte):
    for _ in range(4):
        byte = ((byte >> 1) | (byte << 7)) & 0xFF
    return byte


if __name__ == "__main__":
    sys.exit(main())
