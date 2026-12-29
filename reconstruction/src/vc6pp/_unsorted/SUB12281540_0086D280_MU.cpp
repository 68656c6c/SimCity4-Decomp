// flags: vc6pp
struct Obj86_0086D280 { short type; short slot; };
struct Slot86_0086D280 { int pad[4]; void *res; int rest[60]; };
extern Slot86_0086D280 *g_slots86_0086D280;
void FUN_008702c0_0086D280(void *res);
#pragma code_seg(".text$0086D280")
void FUN_0086d280_0086D280(Obj86_0086D280 *o)
{
    Slot86_0086D280 *s = &g_slots86_0086D280[o->slot];
    if (s->res)
        FUN_008702c0_0086D280(s->res);
}
#pragma code_seg()
// submitted: wave4-b; model claude-opus-5-5
