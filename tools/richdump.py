"""Print the decoded Rich header of a PE file: one line per entry (tool id, build, object count).

    python tools/richdump.py <file.exe> [...]

What 1.1.641 has: docs/setup.md. The linker writes one entry per tool and build with the number of objects it made. Nothing else of the
file is printed, only sizes and whether the header's checksum fits (0x...: "ok" = not edited).
"""
import struct
import sys

# names: Microsoft tool ids as listed by the richprint project; only ids of the VC5-VC7.1 era
NAMES = {0x00: 'objects without an id (Intel C++, others)', 0x01: 'imports (DLL import objects)', 0x02: 'link 5.10', 0x04: 'link 6.00', 0x06: 'cvtres 5.00',
         0x0A: 'C, VC6 (12.00)', 0x0B: 'C++, VC6 (12.00)', 0x0E: 'masm 6.13', 0x12: 'masm 6.14', 0x13: 'link 5.12',
         0x15: 'C, VC6 std', 0x16: 'C++, VC6 std', 0x19: 'implib 7.00', 0x1C: 'C, VC 7.0 (13.00)', 0x1D: 'C++, VC 7.0 (13.00)',
         0x30: 'C, VC6 Processor Pack (12.20)', 0x31: 'C++, VC6 Processor Pack (12.20)', 0x3D: 'link 7.00', 0x40: 'masm 7.00',
         0x45: 'cvtres 7.00', 0x5A: 'link 7.10', 0x5D: 'implib 7.10', 0x5E: 'cvtres 7.10', 0x5F: 'C, VC 7.1 (13.10)',
         0x60: 'C++, VC 7.1 (13.10)', 0x0F: 'masm 7.10', 0x2A: 'masm 6.15 (VC6 Processor Pack)', 0x5C: 'export table 7.10', 0x63: 'C, VC 7.1 /GL (LTCG)',
         0x64: 'C++, VC 7.1 /GL (LTCG)', 0x69: 'alias object 7.10 (libcmt)'}


def decode(data):
    """(entries [(id, build, count)], checksum ok, offset) or None without a Rich header."""
    if data[:2] != b'MZ':
        raise ValueError('not an MZ file')
    pe = struct.unpack_from('<I', data, 0x3C)[0]
    end = data.rfind(b'Rich', 0, pe)
    if end < 0:
        return None
    key = struct.unpack_from('<I', data, end + 4)[0]
    words, at = [], end - 4
    while at >= 0x40:
        w = struct.unpack_from('<I', data, at)[0] ^ key
        if w == 0x536E6144:         # 'DanS'
            break
        words.append(w)
        at -= 4
    else:
        return None
    words = words[::-1][3:]
    entries = [(words[i] >> 16, words[i] & 0xFFFF, words[i + 1]) for i in range(0, len(words) - 1, 2)]
    rol = lambda v, n: ((v << (n & 31)) | (v >> (32 - (n & 31)))) & 0xFFFFFFFF if n & 31 else v
    c = at
    for i in range(at):
        if not 0x3C <= i < 0x40:
            c += rol(data[i], i)
    for t, b, n in entries:
        c += rol(t << 16 | b, n)
    return entries, (c & 0xFFFFFFFF) == key, at


def main(files):
    bad = 0
    for f in files:
        with open(f, 'rb') as h:
            data = h.read()
        r = decode(data)
        print('file of %d bytes' % len(data))
        if r is None:
            print('  no Rich header (a Steam copy has it zeroed)')
            bad = 1
            continue
        print('  checksum %s' % ('ok' if r[1] else 'does not fit'))
        for t, b, n in r[0]:
            print('  id 0x%02X  build %5d  objects %5d  %s' % (t, b, n, NAMES.get(t, '?')))
    return bad


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]) if len(sys.argv) > 1 else __doc__)
