struct G20Ctl { bool F005fb100(unsigned id, void **ppv); void F004bdf00(); bool QueryInterface(unsigned id, void **ppv); };
#pragma code_seg(".text$004B8480")
bool G20Ctl::QueryInterface(unsigned id, void **ppv)
{
	if (id != 0x452294aa)
		return F005fb100(id, ppv);
	*ppv = this;
	F004bdf00();
	return true;
}
#pragma code_seg()
