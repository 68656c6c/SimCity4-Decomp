#include <list>
struct T1346_004F9610_004F9610 { int a, b; unsigned id; };
struct C1346_004F9610_004F9610 {
    char unknown_0x00[0x48];
    std::list<T1346_004F9610_004F9610 *> sounds;
    bool _StopSound_004F9610(unsigned id, int b);
    void _StopAllSounds(int b);
};
#pragma code_seg(".text$004F9610")
void C1346_004F9610_004F9610::_StopAllSounds(int b)
{
    while (!sounds.empty())
        _StopSound_004F9610(sounds.front()->id, b);
}
#pragma code_seg()
