struct C86_005E2780 { char unknown_0x00[0x30]; char f30; char unknown_0x31[0x37]; int f68; int p4; int f70; char unknown_0x74[4]; char f78;
  bool M(int a, char b, int c); void F_005E1520(int a, char b, int *x, int *y); void F_005E1BC0(int a, int b, int c, int d, int e, int f); };
#pragma code_seg(".text$005E2780")
bool C86_005E2780::M(int a, char b, int c)
{
    f78 = b;
    f30 = 1;
    F_005E1520(a, b, &f68, &f70);
    F_005E1BC0(1, 1, c, 0, 0, 0);
    return true;
}
#pragma code_seg()
