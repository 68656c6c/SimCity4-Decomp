//@@block 00432900
struct T323_00432900 { unsigned a, b, c; };
struct N323_00432900 { int p[5]; T323_00432900 v; };
struct M323_00432900 { N323_00432900 *head; unsigned char Find_006C0030(N323_00432900 **out, const int *key); };
struct O323_00432900 { char pad_0xad[0x14e]; M323_00432900 map; T323_00432900 *G(T323_00432900 *r, int k); };
#pragma code_seg(".text$00432900")
T323_00432900 *O323_00432900::G(T323_00432900 *r, int k)
{
    int key = k;
    N323_00432900 *it;
    map.Find_006C0030(&it, &key);
    if (it != map.head)
    {
        r->a = it->v.a;
        r->b = it->v.b;
        r->c = it->v.c;
    }
    else
    {
        r->a = 0;
        r->b = 0;
        r->c = 0;
    }
    return r;
}
#pragma code_seg()

