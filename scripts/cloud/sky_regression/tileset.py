"""The dungeon tilesets are LZ-packed in the ROM (tools/lz_tilesets.py):
read one back as the game unpacks it."""
import struct


def unpacked(emu, syms, sym):
    """The bytes of `sym` (e.g. "sMtBristleTiles"), from its ...Lz stream."""
    at = syms[sym + "Lz"]
    size = struct.unpack("<I", emu.read(at, 4))[0] >> 8
    # an LZ77 stream is at most 9/8 of its data, and its 4-byte header
    data = emu.read(at, 4 + size + size // 8 + 8)
    out, pos = bytearray(), 4
    while len(out) < size:
        flags = data[pos]
        pos += 1
        for bit in range(7, -1, -1):
            if len(out) >= size:
                break
            if flags & (1 << bit):
                a, b = data[pos], data[pos + 1]
                pos += 2
                back = ((a & 0xF) << 8 | b) + 1
                for _ in range((a >> 4) + 3):
                    out.append(out[-back])
            else:
                out.append(data[pos])
                pos += 1
    return bytes(out[:size])
