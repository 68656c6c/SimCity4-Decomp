struct Sa79_005ECCC0 { int cap; void *heap; int inl[8]; void *New(unsigned n); };
#pragma code_seg(".text$005ECCC0")
void *Sa79_005ECCC0::New(unsigned n)
{
	if (cap == -1) {
		cap = n;
		if (n < 8) return inl;
		return heap = operator new(n * 4);
	}
	return operator new(n * 4);
}
#pragma code_seg()
