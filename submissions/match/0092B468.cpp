// flags: o1
struct sStreamBuffer_0092B468
{
	unsigned char *next;
	int remaining;

	int Take()
	{
		unsigned char *current = next;
		--remaining;
		next = current + 1;
		return *current;
	}
};

class cStream_0092B468
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual int Underflow();   // +0x20

	int Get();

private:
	sStreamBuffer_0092B468 *buffer;
};

#pragma code_seg(".text$0092B468")
int cStream_0092B468::Get()
{
	if (buffer->remaining > 0)
		return buffer->Take();
	return Underflow();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/o1/cRZTextOStream/D36_Peek.cpp
// replaces-volatile: inline take helper on the buffer
