struct G20Q { virtual void Q0(); virtual void AddRef(); bool QueryInterface(unsigned id, void **ppv); };
#pragma code_seg(".text$005F47C0")
bool G20Q::QueryInterface(unsigned id, void **ppv)
{
	if (id == 1 || id == 0x8aa22237) {
		*ppv = this;
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg()
