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


class OwnHints(unittest.TestCase):
    """two functions with the same bytes, in a library placed apart (tools/placeown.py)"""
    CODE = bytes(range(0x10, 0x30))
    TEXT = b'\xcc' * 16 + CODE + b'\xcc' * 16 + CODE + b'\xcc' * 16

    def located(self, hints=None, lo=0, hi=0x1000, code=CODE):
        p = placeown.OwnPlacer(Image(self.TEXT), [obj(('_f', code))], BASE + lo, BASE + hi, [], {}, set(), hints)
        p.locate()
        return [va - BASE for va in p.va.values()]

    def test_ambiguous_without_a_hint(self):
        self.assertEqual(self.located(), [])

    def test_hint_decides(self):
        self.assertEqual(self.located({'_f': BASE + 64}), [64])
        self.assertEqual(self.located({'_g': BASE + 64}), [])

    def test_hint_whose_bytes_differ_counts_for_nothing(self):
        self.assertEqual(self.located({'_f': BASE + 20}), [])
        self.assertEqual(self.located({'_f': BASE + 20}, hi=48), [16])         # (its only copy in the range)

    def test_hint_outside_the_range_counts_for_nothing(self):
        self.assertEqual(self.located({'_f': BASE + 64}, hi=48), [16])


class TwinOfAPlacedSymbol(unittest.TestCase):
    """map lines for a name that is in the symbol table twice, first undefined (default of the weak ??_E), then defined"""
    def lines(self, live, names):
        table = {0: coff.Symbol(0, '??_GA@@UAEPAXI@Z', 0, 0, 0x20, EXTERNAL), 1: coff.Symbol(1, '??_EA@@UAEPAXI@Z', 0, 0, 0x20, WEAK),
                 2: coff.Symbol(2, '??_GA@@UAEPAXI@Z', 0, 1, 0x20, EXTERNAL), 3: coff.Symbol(3, '_other', 0, 0, 0x20, EXTERNAL)}
        table[1].weak_default = 0
        p = placeown.OwnPlacer(Image(b''), [SimpleNamespace(symbols=table, sections=[])], 0, 0, [], {}, set())
        p.live, p.names, p.weak = live, names, {(0, 1): BASE}
        return p.map_lines(0)

    def test_placed(self):
        self.assertEqual(self.lines({(0, 1): BASE}, {}), ['D _other __pl_unused\n'])

    def test_placed_under_another_name(self):
        self.assertEqual(self.lines({(0, 1): BASE}, {(0, 2): 'new'}), ['D ??_GA@@UAEPAXI@Z new\n'] * 2 + ['D _other __pl_unused\n'])

    def test_not_placed(self):
        self.assertEqual(self.lines({}, {}), ['D ??_GA@@UAEPAXI@Z __pl_unused\n', 'D _other __pl_unused\n'])


class ExternalData1(unittest.TestCase):
    """a constant with external linkage in the .data1 of an Intel C++ object, behind a jump table"""
    VA, CODE_VA = 0x600010, 0x401100
    CONSTANT = bytes(range(1, 13))

    def problem(self, name='.data1', intel=True, change=None, symbol=('_weights', 8, 0), elsewhere=(), taken=(), target=0x24):
        text = coff.Section(1, '.text$%08X' % self.CODE_VA, 0x40, b'\x90' * 0x40, [], CODE)
        label = coff.Symbol(0, '_f', 0, 1, 0x20, EXTERNAL)
        text.symbols.append(label)
        table = (0x10).to_bytes(4, 'little') + (0x24).to_bytes(4, 'little')
        data = coff.Section(2, name, 20, table + self.CONSTANT, [(0, 0, coff.REL_DIR32), (4, 0, coff.REL_DIR32)], 0xc0600040)
        sym = coff.Symbol(1, symbol[0], symbol[1], 2, symbol[2], EXTERNAL)
        data.symbols.append(sym)
        note = coff.Section(3, '.drectve', 0, b'-?comment:"Intel(R) C++ Compiler for 32-bit applications"' if intel else b'', [], 0xa00)
        o = SimpleNamespace(sections=[text, data, note], symbols={0: label, 1: sym})
        original = bytearray((self.CODE_VA + 0x10).to_bytes(4, 'little') + (self.CODE_VA + target).to_bytes(4, 'little') + self.CONSTANT)
        if change is not None:
            original[change] ^= 1
        img = Image(b'')
        img.data = bytes(0x10) + bytes(original) + bytes(0x10)
        img.secs = [(name, 0x600000, len(img.data), 0, len(img.data))]
        return place.external_data1_problem(img, o, data, self.VA, elsewhere, taken)

    def test_accepted(self):
        self.assertIsNone(self.problem())
        self.assertIsNone(self.problem(elsewhere={'_other'}, taken=[(0x600000, 0x10), (0x600024, 4)]))

    def test_one_wrong_byte(self):
        for i in range(20):
            self.assertIn('not the original', self.problem(change=i))

    def test_wrong_target_of_a_relocated_word(self):
        self.assertIn('0x00600014', self.problem(target=0x20))

    def test_other_sections_stay_refused(self):
        for name in ('.data', '.rdata', '.data1$00600010'):
            self.assertIn('not a plain .data1', self.problem(name=name))

    def test_other_compilers_stay_refused(self):
        self.assertIn('not from Intel', self.problem(intel=False))

    def test_symbol_defined_elsewhere(self):
        self.assertIn('elsewhere', self.problem(elsewhere={'_weights'}))

    def test_symbol_that_is_no_data_here(self):
        self.assertIn('not data', self.problem(symbol=('_weights', 8, 0x20)))
        self.assertIn('not data', self.problem(symbol=('_weights', 20, 0)))

    def test_range_another_source_places(self):
        self.assertIn('overlaps', self.problem(taken=[(0x600020, 4)]))


if __name__ == '__main__':
    unittest.main()
