// Small /O2 framework methods in 0x990000-0x991FFF (class names inferred).

class cWin991
{
public:
	virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
	virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
	virtual void v10(); virtual void v11();
	virtual int V12(int a);   // +0x30
	virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
	virtual void v18(); virtual void v19();
	virtual void V20(int a, int b);   // +0x50
	void Call991950(int a, volatile int b);
};
#pragma code_seg(".text$00991950")
void cWin991::Call991950(int a, volatile int b)
{
	V20(b, V12(b));
}
#pragma code_seg()
