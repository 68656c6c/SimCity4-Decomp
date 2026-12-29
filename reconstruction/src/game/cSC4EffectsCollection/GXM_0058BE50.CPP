typedef unsigned int u32;
#define P(p,o) (*(u32*)((char*)(p)+(o)))
void FUN_0090cf63(void*);

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg(".text$0058BE50")
void FUN_0058be50(int a, int b)
{
	int i1, i3;
	int *p2, *p4, *p5;
	if (a != b) {
		p5 = (int*)(a + 0xc);
		do {
			if (p5[8] != 0) FUN_0090cf63((void*)p5[8]);
			i1 = p5[3];
			for (i3 = p5[2]; i3 != i1; i3 += 0x18)
				if (*(int*)(i3 + 4) != 0) FUN_0090cf63((void*)*(int*)(i3 + 4));
			if (p5[2] != 0) FUN_0090cf63((void*)p5[2]);
			p2 = (int*)*p5;
			for (p4 = (int*)p5[-1]; p4 != p2; p4 += 0x1b)
				if (*p4 != 0) FUN_0090cf63((void*)*p4);
			if (p5[-1] != 0) FUN_0090cf63((void*)p5[-1]);
			a += 0x38;
			p5 += 0xe;
		} while (a != b);
	}
}
#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()
