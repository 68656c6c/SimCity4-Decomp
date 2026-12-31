struct cRZCellMapBool { int f0; unsigned count; int f8, fc; void **data; void DestroyData(); };
#pragma code_seg(".text$00441A60")
void cRZCellMapBool::DestroyData()
{
	if (data != 0) {
		for (unsigned i = 0; i < count; i++)
			operator delete(data[i]);
		operator delete(data);
	}
}
#pragma code_seg()
