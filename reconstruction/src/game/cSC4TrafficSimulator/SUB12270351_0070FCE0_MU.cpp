extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)
struct TrafficNode_0070FCE0 {
    char pad_0x00[6];
    unsigned char type;
    char pad_0x07[5];
    unsigned long volumes[2];         // +0x0c
    TrafficNode_0070FCE0* next;               // +0x14
};
struct TrafficRow_0070FCE0 { TrafficNode_0070FCE0** cells; int pad_0x04, pad_0x08; };
class cSC4TrafficSimulator_0070FCE0 {
public:
    char pad_0x00[0x60];
    short needsUpdate;               // +0x60
    char pad_0x62[0x1a];
    TrafficRow_0070FCE0* nodes;               // +0x7c
    char pad_0x80[0x114];
    int maxX;                        // +0x194
    int maxZ;                        // +0x198
    void ClearVolumes();
};
#pragma code_seg(".text$0070FCE0")
void cSC4TrafficSimulator_0070FCE0::ClearVolumes()
{
    needsUpdate = 1;
    for (int x = 0; x <= maxX; x++)
        for (int z = 0; z <= maxZ; z++)
            for (TrafficNode_0070FCE0* node = nodes[x].cells[z]; node; node = node->next)
                for (int i = 0; i < 2; i++)
                    node->volumes[i] = 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
