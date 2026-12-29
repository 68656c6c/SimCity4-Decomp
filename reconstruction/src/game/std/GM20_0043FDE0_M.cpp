struct G20Rect { int l, t, r, b; int Contains(int x, int y); };
#pragma code_seg(".text$0043FDE0")
int G20Rect::Contains(int x, int y)
{
	if (x < l || y < t || x > r || y > b)
		return 0;
	return 1;
}
#pragma code_seg()
