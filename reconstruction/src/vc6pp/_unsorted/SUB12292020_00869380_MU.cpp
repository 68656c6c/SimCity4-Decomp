// flags: vc6pp
// Origin: EA sound library (SNDSYS/AEMS), inferred; written from the binary, names inferred unless noted.
// The scheme (add with carry over six words, then an increment) resembles the random number generator in EA's Command & Conquer
// Generals source (GPL), its likely relative. This text was written from the binary.
// 192-bit generator state at 0xB50B44, most significant word first.
extern unsigned DAT_00b50b44_00869380[6];
#pragma code_seg(".text$00869380")
// Adds the words together with carry, then increments the whole state. Returns the top word.
unsigned FUN_00869380()
{
    unsigned carry, sum;
    carry = (sum = DAT_00b50b44_00869380[5] + DAT_00b50b44_00869380[4]) < DAT_00b50b44_00869380[5] || sum < DAT_00b50b44_00869380[4];
    DAT_00b50b44_00869380[4] = sum;
    sum += DAT_00b50b44_00869380[3] + carry;
    carry = sum < DAT_00b50b44_00869380[3];
    DAT_00b50b44_00869380[3] = sum;
    sum += DAT_00b50b44_00869380[2] + carry;
    carry = sum < DAT_00b50b44_00869380[2];
    DAT_00b50b44_00869380[2] = sum;
    sum += DAT_00b50b44_00869380[1] + carry;
    carry = sum < DAT_00b50b44_00869380[1];
    DAT_00b50b44_00869380[1] = sum;
    sum += DAT_00b50b44_00869380[0] + carry;
    DAT_00b50b44_00869380[0] = sum;
    if (++DAT_00b50b44_00869380[5] == 0 && ++DAT_00b50b44_00869380[4] == 0 && ++DAT_00b50b44_00869380[3] == 0 && ++DAT_00b50b44_00869380[2] == 0 && ++DAT_00b50b44_00869380[1] == 0)
        DAT_00b50b44_00869380[0] = ++sum;
    return sum;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
