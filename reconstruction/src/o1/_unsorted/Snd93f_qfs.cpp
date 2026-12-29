// flags: o1
// Checksums and the QFS container header (0x10FB big-endian magic + 3-byte
// size). Names inferred. The CRC tables are built by 0x00932F06 (an empty
// class method here).
typedef unsigned int u32;

void __cdecl F99Construct1C(void *p, const void *v);                                      // 0x009A7610

#pragma code_seg(".text$009334F1")
void *__cdecl F99FillN1C(void *p, u32 n, const void *v)
{
	char *q = (char *)p;
	for (; n > 0; --n)
	{
		F99Construct1C(q, v);
		q += 0x1C;
	}
	return q;
}
#pragma code_seg()
