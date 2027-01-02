struct G71_I_007CB9B0 { void M_7FF150(float a, float b); };
struct G71_007CB9B0 {
	char unknown_0x00[0xc]; G71_I_007CB9B0 *o; char pad_0x10[0x12c-0x10]; int w, h;
	void SetViewportSize(int w_, int h_);
};
#pragma code_seg(".text$007CB9B0")
void G71_007CB9B0::SetViewportSize(int w_, int h_)
{
	w = w_; h = h_;
	if (o) o->M_7FF150((float)w_, (float)h_);
}
#pragma code_seg()
