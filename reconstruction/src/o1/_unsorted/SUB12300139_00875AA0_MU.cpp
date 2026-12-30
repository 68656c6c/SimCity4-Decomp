// flags: o1
// 3D sound listener wrapper: hands the call on to the listener at +0x20.
// The arguments are inferred: the slot stands before SetOrientation (+0x24, six floats, 0x00875A55) as
// GetPosition stands before SetPosition, and this compiler sets up a frame for a forwarded call only
// from five arguments on (0x00875A98 with three has none, 0x009B293A with seven has one).

class cIGZSnd3DListener_00875AA0   // slots named after their use here
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void GetPosition(float *x, float *y, float *z);          // +0x18
	virtual void SetPosition(float x, float y, float z);             // +0x1c
	virtual void GetOrientation(float *frontX, float *frontY, float *frontZ, float *topX, float *topY, float *topZ);   // +0x20
	virtual void SetOrientation(float frontX, float frontY, float frontZ, float topX, float topY, float topZ);         // +0x24
};

class cSndListener3D_00875AA0
{
public:
	void GetOrientation(float *frontX, float *frontY, float *frontZ, float *topX, float *topY, float *topZ);

private:
	char pad_0x00[0x20];
	cIGZSnd3DListener_00875AA0 *listener;   // +0x20
};

#pragma code_seg(".text$00875AA0")
void cSndListener3D_00875AA0::GetOrientation(float *frontX, float *frontY, float *frontZ, float *topX, float *topY, float *topZ)
{
	listener->GetOrientation(frontX, frontY, frontZ, topX, topY, topZ);
}
#pragma code_seg()
