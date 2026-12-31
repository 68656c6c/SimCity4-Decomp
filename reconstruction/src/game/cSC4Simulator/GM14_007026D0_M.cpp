struct G14Sim { char pad_u1[0x3c]; int cur; char unknown_0x40[4]; char en; 
 void Set2(int);
 bool SetSimSpeed(int v); };
#pragma code_seg(".text$007026D0")
bool G14Sim::SetSimSpeed(int v) { if (!en) return false; if (cur != v) Set2(v); return true; }
#pragma code_seg()
