struct Mesh_008025C0_008025C0 { int a, b, c; void Dtor(); };
struct Mat_008025C0_008025C0;
void __cdecl Destroy_008021f0_008025C0(Mat_008025C0_008025C0*, Mat_008025C0_008025C0*, char*);
void RZSTLFree(void *block);
struct Obj_008025C0_008025C0 {
    Mesh_008025C0_008025C0 *mf, *ml, *me;
    Mat_008025C0_008025C0 *tf, *tl, *te;
    void Dtor();
};
#pragma code_seg(".text$008025C0")
void Obj_008025C0_008025C0::Dtor()
{
    char tag;
    Destroy_008021f0_008025C0(tf, tl, &tag);
    if (tf)
        RZSTLFree(tf);
    Mesh_008025C0_008025C0* e = ml;
    for (Mesh_008025C0_008025C0* p = mf; p != e; ++p)
        p->Dtor();
    if (mf)
        RZSTLFree(mf);
}
#pragma code_seg()


