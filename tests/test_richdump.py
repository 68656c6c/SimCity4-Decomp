"""Tests of tools/richdump.py on a made-up header and, where there is one, an exe of our own build: python tests/test_richdump.py [-v]."""
import os
import struct
import sys
import unittest

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import richdump                                                # noqa: E402

OWN = os.path.join(ROOT, 'buildroot', 'SC4000Projects', 'Ep1', 'out', 'ReleaseSRT', 'linked.exe')
START = b'MZ' + b'\0' * 0x3A + struct.pack('<I', 0x200)


def rol(v, n):
    n &= 31
    return ((v << n) | (v >> (32 - n))) & 0xFFFFFFFF if n else v


def made(entries):
    """an exe's first 0x400 bytes with this Rich header, as link.exe writes it"""
    d = bytearray(START + b'stub' * 16)
    at = len(d)
    key = at + sum(rol(d[i], i) for i in range(at) if not 0x3C <= i < 0x40) + sum(rol(t << 16 | b, n) for t, b, n in entries)
    key &= 0xFFFFFFFF
    for w in [0x536E6144, 0, 0, 0] + [x for t, b, n in entries for x in (t << 16 | b, n)]:
        d += struct.pack('<I', w ^ key)
    return bytes(d + b'Rich' + struct.pack('<I', key)).ljust(0x400, b'\0')


class Decode(unittest.TestCase):
    ENTRIES = [(0x60, 3077, 712), (0x31, 9044, 142), (0, 0, 120)]

    def test_made(self):
        self.assertEqual(richdump.decode(made(self.ENTRIES)), (self.ENTRIES, True, 0x80))

    def test_edited(self):
        d = bytearray(made(self.ENTRIES))
        d[0x94] ^= 1
        self.assertFalse(richdump.decode(bytes(d))[1])

    def test_zeroed(self):
        self.assertIsNone(richdump.decode(START + b'\0' * 0x400))

    @unittest.skipUnless(os.path.exists(OWN), 'no build here')
    def test_own_build(self):
        with open(OWN, 'rb') as f:
            entries, ok, _ = richdump.decode(f.read())
        self.assertTrue(ok)
        self.assertIn((0x5A, 3077, 1), entries)


if __name__ == '__main__':
    unittest.main()
