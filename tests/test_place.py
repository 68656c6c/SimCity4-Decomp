"""Tests of the placement of library objects (tools/place.py, tools/placeown.py): python tests/test_place.py [-v].
Small made-up objects and a made-up image; needs no compiler and no original."""
import os
import sys
import unittest
from types import SimpleNamespace

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import coff                                                    # noqa: E402
import place                                                   # noqa: E402
import placeown                                                # noqa: E402

BASE = 0x401000
CODE = coff.IMAGE_SCN_CNT_CODE
EXTERNAL, STATIC, WEAK = 2, 3, 105


class Image(place.Image):
    def __init__(self, text):
        self.data = text
        self.secs = [(n, BASE if n == '.text' else 0x500000 + 0x1000 * i, len(text) if n == '.text' else 0, 0, len(text))
                     for i, n in enumerate(('.text', '.rdata', '.data'))]


def obj(*functions):
    """an object with one code section per (name, bytes)"""
    o = SimpleNamespace(path='made_up.obj', sections=[], symbols={})
    for i, (name, code) in enumerate(functions):
        sec = coff.Section(i + 1, '.text', len(code), code, [], CODE)
        sym = coff.Symbol(i, name, 0, i + 1, 0x20, EXTERNAL)
        sec.symbols.append(sym)
        o.sections.append(sec)
        o.symbols[i] = sym
    return o


def placed(img, objs, hints=None):
    p = place.Placer(img, objs, hints=hints)
    p.run()
    p.validate({})
    p.resolve_overlaps({})
    return {p.key_sec(k).symbols[0].name: va - BASE for k, va in p.va.items()}


class Hints(unittest.TestCase):
    LONG = bytes(range(0x10, 0x30))
    TAIL = LONG[-6:]
    TEXT = b'\xcc' * 16 + LONG + b'\xcc' * 16 + bytes(range(0x40, 0x60)) + b'\xcc' * 16

    def test_hint_beats_a_byte_match_inside_it(self):
        # (the case of _strcoll, whose last bytes were placed as a small function of STLport)
        objs = [obj(('_tail', self.TAIL)), obj(('_long', self.LONG))]
        self.assertEqual(placed(Image(self.TEXT), objs), {})                           # neither is certain
        self.assertEqual(placed(Image(self.TEXT), objs, {'_long': BASE + 16}), {'_long': 16})
        self.assertEqual(placed(Image(self.TEXT), objs[::-1], {'_long': BASE + 16}), {'_long': 16})

    def test_hint_drops_only_what_it_overlaps(self):
        objs = [obj(('_long', self.LONG)), obj(('_other', bytes(range(0x40, 0x60))))]
        self.assertEqual(placed(Image(self.TEXT), objs, {'_long': BASE + 16}), {'_long': 16, '_other': 64})

    def test_hint_whose_bytes_differ_counts_for_nothing(self):
        # a wrong hint must not push out the right function
        objs = [obj(('_wrong', bytes(range(0x70, 0x90)))), obj(('_long', self.LONG))]
        self.assertEqual(placed(Image(self.TEXT), objs, {'_wrong': BASE + 16}), {'_long': 16})

    def test_two_hints_decide_nothing(self):
        objs = [obj(('_tail', self.TAIL)), obj(('_long', self.LONG))]
        self.assertEqual(placed(Image(self.TEXT), objs, {'_long': BASE + 16, '_tail': BASE + 16 + 26}), {})


class DefaultOfWeakExternal(unittest.TestCase):
    def default(self, *symbols):
        """of the weak external at index 0, whose default is index 1; symbols: (name, section, class) from index 1 on"""
        table = {0: coff.Symbol(0, '??_EA@@UAEPAXI@Z', 0, 0, 0x20, WEAK)}
        table[0].weak_default = 1
        for i, (name, secnum, cls) in enumerate(symbols, 1):
            table[i] = coff.Symbol(i, name, 0, secnum, 0x20, cls)
        p = placeown.OwnPlacer(Image(b''), [SimpleNamespace(symbols=table, sections=[])], 0, 0, [], {}, set())
        return p.default_of(0, table[0]).index

    def test_defined_default_is_kept(self):
        self.assertEqual(self.default(('??_GA@@UAEPAXI@Z', 3, EXTERNAL), ('??_GA@@UAEPAXI@Z', 4, EXTERNAL)), 1)

    def test_undefined_default_finds_the_definition(self):
        self.assertEqual(self.default(('??_GA@@UAEPAXI@Z', 0, EXTERNAL), ('??_GB@@UAEPAXI@Z', 3, EXTERNAL),
                                      ('??_GA@@UAEPAXI@Z', 4, EXTERNAL)), 3)

    def test_static_of_the_same_name_is_not_it(self):
        self.assertEqual(self.default(('_f', 0, EXTERNAL), ('_f', 3, STATIC)), 1)
        self.assertEqual(self.default(('_f', 0, EXTERNAL), ('_f', 3, STATIC), ('_f', 4, EXTERNAL)), 3)

    def test_nothing_defined(self):
        self.assertEqual(self.default(('_f', 0, EXTERNAL), ('_g', 3, EXTERNAL)), 1)


if __name__ == '__main__':
    unittest.main()
