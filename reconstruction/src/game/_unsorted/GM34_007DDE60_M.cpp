struct H7DDE60 { char p[0xc]; char *arr; void S(int i, char v); };
#pragma code_seg(".text$007DDE60")
void H7DDE60::S(int i, char v) { arr[i * 32 + 0x1c] = v; }
#pragma code_seg()
