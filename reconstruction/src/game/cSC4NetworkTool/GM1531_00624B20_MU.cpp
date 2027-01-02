struct Ent624_00624B20 { char unknown_0x00[0x148]; void *a; void *b; char pad_0x150[0x178 - 0x150]; };
struct Tbl624_00624B20 { char unknown_0x00[0x30]; Ent624_00624B20 *ents; };
struct Obj624_00624B20 { char unknown_0x00[0x358]; Tbl624_00624B20 *t; bool GetBridgeBitmapKey(int i, void **pa, void **pb); };
#pragma code_seg(".text$00624B20")
bool Obj624_00624B20::GetBridgeBitmapKey(int i, void **pa, void **pb)
{
    Ent624_00624B20 *e = &t->ents[i];
    if (e->a && e->b) {
        *pa = e->a;
        *pb = e->b;
        return true;
    }
    return false;
}
#pragma code_seg()
