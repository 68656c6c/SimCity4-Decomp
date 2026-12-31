struct G20Ob { virtual void d1_a(); virtual void d2_a(); virtual void d3_a(); virtual void d4_a(); virtual void d5_a(); virtual void d6_a(); virtual void d7_a(); virtual void d8_a(); virtual void d9_a(); virtual void d10_a(); virtual void d11_a(); virtual void d12_a(); virtual void d13_a(); virtual void d14_a(); virtual void d15_a(); virtual void d16_a(); virtual void d17_a(); virtual void d18_a(); virtual void d19_a(); virtual void d20_a(); virtual void d21_a(); virtual void d22_a(); virtual void d23_a(); virtual void d24_a(); virtual void d25_a(); virtual void d26_a(); virtual void d27_a(); virtual void d28_a(); virtual void d29_a(); virtual void d30_a(); virtual void d31_a(); virtual void d32_a(); virtual void d33_a(); virtual void d34_a(); virtual void d35_a(); virtual void d36_a(); virtual void d37_a(); virtual void d38_a(); virtual void d39_a(); virtual void d40_a(); virtual void d41_a(); virtual void d42_a(); virtual void d43_a(); virtual void d44_a(); virtual void d45_a(); virtual void d46_a(); virtual void d47_a(); virtual void d48_a(); virtual void d49_a(); virtual void d50_a(); virtual void d51_a(); virtual void d52_a(); virtual void d53_a(); virtual void d54_a(); virtual void d55_a(); virtual void d56_a(); virtual void d57_a(); virtual void d58_a(); virtual void d59_a(); virtual void d60_a(); virtual void d61_a(); virtual void d62_a(); virtual void d63_a(); virtual void d64_a(); virtual void d65_a(); virtual void d66_a(); virtual void d67_a(); virtual void d68_a(); virtual void d69_a(); virtual void d70_a(); virtual void d71_a(); virtual void d72_a(); virtual void d73_a(); virtual void d74_a(); virtual void d75_a(); virtual void d76_a(); virtual void d77_a(); virtual void d78_a(); virtual void d79_a(); virtual void d80_a(); virtual void d81_a();  virtual void H(void *p); };
struct G20ND { G20ND *next, *prev; G20Ob *data; };
struct G20Mgr { char unknown_0x00[0x44]; G20ND *head; bool Handle(void *p); };
#pragma code_seg(".text$0050A670")
bool G20Mgr::Handle(void *p)
{
	for (G20ND *n = head->next; n != head; n = n->next) {
		G20Ob *o = n->data;
		if (o)
			o->H(p);
	}
	return true;
}
#pragma code_seg()
