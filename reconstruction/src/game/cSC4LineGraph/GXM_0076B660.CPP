int DrawLineImpl(int, int, int, int, int, int, int, int);   // 0x00986670

struct cSC4LineGraph_0076B660 { void DrawLine(int a, int b, int c, int d, int e, int f, int g); };

#pragma code_seg(".text$0076B660")
void cSC4LineGraph_0076B660::DrawLine(int a, int b, int c, int d, int e, int f, int g)
{
	DrawLineImpl(a, b, c, d, e, f, g, 0);
}
#pragma code_seg()
