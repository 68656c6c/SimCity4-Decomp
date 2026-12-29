struct G20Str { char pad_0xad[4]; int begin; int end; };
struct G20Obj { char pad_0xad[8]; G20Str s; };
struct G20Url { void F00823a90(int a, G20Str *s); void Change(int a, G20Obj *p); };
#pragma code_seg(".text$00823ED0")
void G20Url::Change(int a, G20Obj *p)
{
	if (p) {
		G20Str *s = &p->s;
		if (s->end - s->begin != 0) {
			F00823a90(a, s);
			return;
		}
	}
	F00823a90(a, 0);
}
#pragma code_seg()
