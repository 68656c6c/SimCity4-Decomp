// d26 draft batch: tree/vector helpers 0x418B10-0x418FB0

struct d26Rc { virtual void f0(); virtual void AddRef(); virtual void Release(); };
struct d26Hld { char unknown_0x00[0x74]; d26Rc **vb, **ve; int pad2[1]; int *arr;
    d26Rc *Top_418C10(); int GetDataTag(int i); d26Rc *Pop_418CE0(); };

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg(".text$00418C30")
int d26Hld::GetDataTag(int i)
{
    return arr[i];
}
#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()
