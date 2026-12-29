struct G20Base { bool F005fec20(unsigned id); };
struct G20Net : G20Base {
	bool HasProperty(unsigned id);
};
#pragma code_seg(".text$00619500")
bool G20Net::HasProperty(unsigned id)
{
	if (id == 0x88696402)
		return true;
	return F005fec20(id);
}
#pragma code_seg()
