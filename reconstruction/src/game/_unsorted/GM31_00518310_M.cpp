struct G31Obj { char pad[0xa8]; float f; };
struct G31Y { int pad[4]; G31Obj *o; float GetRadius(); void F82ABE0(); };
extern const float DAT_00a81054;
#pragma code_seg(".text$00518310")
float G31Y::GetRadius() { return o ? o->f : DAT_00a81054; }
#pragma code_seg()
#pragma code_seg()
