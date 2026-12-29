//@@block 005EEC00
struct Ctx_005EEC00 {
  char _p[0x11];
  int idx;
  void ResetModelViewTransform();
  void SetRenderState(void* rs);
  void SetModelShade(void* a, void* b);
  void SetTexture(int t, int s);
  int SetTexWrapModes(int a, int b, int c);
  void EnableBlendStateFlag(int f);
  void SetDepthOffset(int d);
  void SetTexTransform4(float* m, int s);
  void DrawPrims(int a, int b, int c, int d);
  void ClearTexTransform(int s);
  void ResetShade();
  void SetDefaultRenderState();
};
struct ViewU_005EEC00 { void ProjectPointToViewCoordinates(float* v); };
extern ViewU_005EEC00* g_b43dd8_005EEC00;
struct Burnt_005EEC00 { int Draw(Ctx_005EEC00* ctx, char flag); };
struct VBase0_005EEC00 { int a; };
struct VD0_005EEC00 : virtual VBase0_005EEC00 { };
struct VPad0_005EEC00 { char pad_u1[0x6c]; };
struct VFull_005EEC00 : VPad0_005EEC00, VD0_005EEC00 { };
#pragma code_seg(".text$005EEC00")
int Burnt_005EEC00::Draw(Ctx_005EEC00* ctx, char flag)
{
    char* s = (char*)this;
    if (flag || !(*(int*)(s - 0x1c)))
    {
        return 1;
    }
    int*** tbl = *(int****)(s - 0x40);
    if (tbl[ctx->idx] != 0)
    {
        ctx->ResetModelViewTransform();
        ctx->SetRenderState(s - 0x18);
        VBase0_005EEC00* sh = (VFull_005EEC00*)(s - 0xd4);
        ctx->SetModelShade(sh, s - 0x50);
        ctx->SetTexture(**(*(int****)(s - 0x40))[ctx->idx], 0);
        ctx->SetTexWrapModes(3, 3, 0);
        ctx->EnableBlendStateFlag(0);
        ctx->SetDepthOffset(5);
        float v[3];
        float m[16];
        m[0] = 1.0f;
        m[4] = 0.0f;
        m[8] = 0.0f;
        m[12] = 0.0f;
        m[1] = 0.0f;
        m[5] = 1.0f;
        m[9] = 0.0f;
        m[13] = 0.0f;
        m[2] = 0.0f;
        m[6] = 0.0f;
        m[10] = 1.0f;
        m[14] = 0.0f;
        m[3] = 0.0f;
        m[7] = 0.0f;
        m[11] = 0.0f;
        m[15] = 1.0f;
        v[0] = *(float*)(s - 0x10);
        v[1] = *(float*)(s - 0xc);
        v[2] = *(float*)(s - 8);
        g_b43dd8_005EEC00->ProjectPointToViewCoordinates(v);
        m[12] = v[0] * -0.0625f;
        m[0] = 0.0625f;
        m[13] = v[1] * 0.0625f;
        m[5] = -0.0625f;
        m[10] = 0.0625f;
        m[14] = v[2] * -0.0625f;
        ctx->SetTexTransform4(m, 0);
        ctx->DrawPrims(6, 2, 4, *(int*)(s - 0x1c));
        ctx->ClearTexTransform(0);
        ctx->ResetShade();
        ctx->SetDefaultRenderState();
        Ctx_005EEC00* c_17 = ctx;
        c_17->SetDepthOffset(0);
    }
    return 1;
}
#pragma code_seg()




