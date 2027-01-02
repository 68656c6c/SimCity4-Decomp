// flags: o1
// Pointer adjust (0x009797CA): returns this+4 unless this == 4 (then NULL),
// computed without a branch (neg/sbb/and).
typedef unsigned int uint32_t;

class h13AdjustHolder
{
public:
	void *AsIGZPersistDBRecord();   // 0x009797CA
};

#pragma code_seg(".text$009797CA")
void *h13AdjustHolder::AsIGZPersistDBRecord()
{
	uint32_t self = (uint32_t)this;
	return (void *)((self - 4) ? self + 4 : 0);
}

#pragma code_seg()
