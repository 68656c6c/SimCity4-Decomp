struct cSC4DecalDescription_00588360 {
	char data[0x64];
	void Assign(const cSC4DecalDescription_00588360 &o);   // 0x005833F0
};

#pragma code_seg(".text$00588360")
void FillDecals(cSC4DecalDescription_00588360 *first, cSC4DecalDescription_00588360 *last, const cSC4DecalDescription_00588360 &v)
{
	for (; first != last; ++first)
		first->Assign(v);
}
#pragma code_seg()
