//@@block 00619A40
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)
void* __cdecl k619_new(int); void __cdecl k619_free(void*);
struct K619_E { unsigned char k; char pad_u1[3]; int v; };
struct K619_T { unsigned char n; char pad_u2[3]; unsigned char k0; char pad_u3[3]; int v0; K619_E* arr; void Set(unsigned char k, int v); };
#pragma code_seg(".text$00619A40")
void K619_T::Set(unsigned char k, int v)
{
    if (k == k0) { v0 = v; return; }
    if (v0 == 0) { k0 = k; v0 = v; return; }
    if (v == 0) {
        for (unsigned char i = 0; i < n; i++) {
            if (arr[i].k == k) {
                if (n == 1) { n = 0; k619_free(arr); arr = 0; }
                else { if (i != n - 1) arr[i] = arr[n - 1]; n--; }
            }
        }
        return;
    }
    for (unsigned char i = 0; i < n; i++) if (arr[i].k == k) { arr[i].v = v; return; }
    K619_E* na = (K619_E*)k619_new(n * 8 + 8);
    memcpy(na, arr, n * 8);
    na[n].k = k; na[n].v = v;
    k619_free(arr);
    arr = na; n++;
}
#pragma code_seg()






