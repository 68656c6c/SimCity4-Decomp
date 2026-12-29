struct G312Rec_00657980 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void Release(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual unsigned Val(); };
struct G312Svc_00657980 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual bool Get(void* id, unsigned k, G312Rec_00657980** out, int x, int y); };
extern G312Svc_00657980* DAT_00b43ca8;
void FUN_005fd4f0(unsigned v, unsigned k, unsigned* out);
void FUN_005fd390(unsigned v, unsigned k, unsigned* out);
class cSC4UndergroundNetworkTool_00657980
{
public:
  void ReloadNetworkSpecificInfo(unsigned instanceID);

  char unknown_0x000[0x36c];
  unsigned unknown_0x36c;
  unsigned unknown_0x370;
  unsigned unknown_0x374;
  unsigned unknown_0x378;
};

#pragma code_seg(".text$00657980")
void cSC4UndergroundNetworkTool_00657980::ReloadNetworkSpecificInfo(unsigned instanceID)
{
	G312Rec_00657980* p;
	unsigned id[3];
	id[2] = instanceID;
	id[0] = 0x6534284a; id[1] = 0x84344e0;
	if (DAT_00b43ca8->Get(id, 0xa52160f5, &p, 0, 0)) {
		unsigned v = p->Val();
		FUN_005fd4f0(v, 0xa96e5641, (unsigned*)(&unknown_0x36c));
		FUN_005fd4f0(v, 0x496e564c, (unsigned*)(&unknown_0x370));
		FUN_005fd4f0(v, 0x96e5653, (unsigned*)(&unknown_0x378));
		FUN_005fd390(v, 0x496e5a36, (unsigned*)(&unknown_0x374));
		p->Release();
	}
}
#pragma code_seg()
