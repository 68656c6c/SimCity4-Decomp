// flags: vc6pp
// The sound layer's shared state as far as this function uses it (as in 00868C20).
typedef void (*TickCallback_00868BF0)();
struct SndState_00868BF0 { char initialised; char pad_0x01[3]; signed char count; char pad_0x05[0xb]; TickCallback_00868BF0 callbacks[16]; };
extern SndState_00868BF0 DAT_00b50a78_00868BF0;
#pragma code_seg(".text$00868BF0")
// Adds a callback to the list that the sound output calls 100 times a second.
void __cdecl G46P_00868BF0(TickCallback_00868BF0 callback)
{
    if (DAT_00b50a78_00868BF0.initialised) {
        DAT_00b50a78_00868BF0.callbacks[DAT_00b50a78_00868BF0.count] = callback;
        DAT_00b50a78_00868BF0.count++;
    }
}
#pragma code_seg()
