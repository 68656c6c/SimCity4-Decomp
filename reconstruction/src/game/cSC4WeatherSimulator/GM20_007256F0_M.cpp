struct G20Weather {
	char unknown_0x00[0xf8];
	float h;
	float GetHumidity(int a, int b);
};
#pragma code_seg(".text$007256F0")
float G20Weather::GetHumidity(int a, int b)
{
	return (*(const float *)0xa81228 - h) * *(const float *)0xa84d2c + h;
}
#pragma code_seg()
