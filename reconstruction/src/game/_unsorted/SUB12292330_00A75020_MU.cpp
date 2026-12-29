// Five buffers at file scope: the initialiser 00A75020 only registers the exit destructor 00A7D340.
void RZSTLFree(void *block);
struct cOwnedBuffer_00B4BC9C
{
    char *first, *last, *limit;
    ~cOwnedBuffer_00B4BC9C()
    {
        if (first)
            RZSTLFree(first);
    }
};
#pragma code_seg(".text$00A75020")
__declspec(selectany) cOwnedBuffer_00B4BC9C gBuffers_00B4BC9C[5];
#pragma code_seg()
