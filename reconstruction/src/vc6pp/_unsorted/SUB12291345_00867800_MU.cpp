// flags: vc6pp
#include <string.h>
struct BankInfo_00867800 { int handles[2]; char *name; int user; };
struct ModuleBank_00867800
{
    int pad_0x00;
    unsigned int size;                  // 0x04
    int pad_0x08[5];
    unsigned int firstBank;             // 0x1c  offset of the first sound bank, 0 if none
    unsigned int firstBankSize;         // 0x20
    unsigned int secondBank;            // 0x24  offset of the second sound bank, 0 if none
    unsigned int secondBankSize;        // 0x28
    int pad_0x2c;
    BankInfo_00867800 *info;                     // 0x30
};
typedef ModuleBank_00867800 *(__cdecl *BankRealloc)(ModuleBank_00867800 *bank, unsigned int newSize, unsigned int oldSize);
extern char DAT_00b50a78_00867800;
extern ModuleBank_00867800 **DAT_00b508a4_00867800;
int __cdecl FUN_0086b340_00867800(int *handle, void *data);
int __cdecl FUN_0086b2a0_00867800(int handle);
int __cdecl FUN_0086b240_00867800(void *dst, int handle);
void __cdecl FUN_00864f60_00867800(ModuleBank_00867800 *bank, const char *name, int user);
#pragma code_seg(".text$00867800")
int __cdecl SNDAEMSI_addmodulebank(ModuleBank_00867800 *source, const char *name, int user, BankRealloc reallocBank_00867800)
{
    ModuleBank_00867800 *bank = source;
    int firstHandle = -1;
    int secondHandle = -1;
    int firstKind = 0;
    int secondKind = 0;
    if (!DAT_00b50a78_00867800)
        return -10;
    ModuleBank_00867800 *current = bank;
    unsigned int size = bank->size;
    unsigned int header = size - bank->secondBankSize - bank->firstBankSize;
    int slot;
    for (slot = 0; 16 > slot; slot++)
    {
        if (DAT_00b508a4_00867800[slot] == 0)
            break;
    }
    if (bank->firstBank > 0)
    {
        firstKind = FUN_0086b340_00867800(&firstHandle, (char *)bank + bank->firstBank);
        if (firstKind < 0)
            return firstKind;
    }
    if (bank->secondBank > 0)
    {
        secondKind = FUN_0086b340_00867800(&secondHandle, (char *)bank + bank->secondBank);
        if (secondKind < 0)
            return secondKind;
    }
    unsigned int newSize;
    if (firstKind == 0 || secondKind == 0)
    {
        if (firstKind == 7)
            newSize = FUN_0086b2a0_00867800(firstHandle) + header;
        else if (secondKind == 7)
            newSize = FUN_0086b2a0_00867800(secondHandle) + header;
        else
            newSize = size;
    }
    else
        newSize = size;
    char *dst = (char *)reallocBank_00867800(bank, newSize, size);
    if (dst != (char *)bank)
    {
        memcpy(dst, bank, header);
        current = (ModuleBank_00867800 *)dst;
        dst += header;
        if (current->firstBank > 0)
            FUN_0086b240_00867800(dst, firstHandle);
        if (current->secondBank > 0 && secondKind >= 0)
        {
            // the original advances by the size of the second bank here, not the first
            dst += FUN_0086b2a0_00867800(secondHandle);
            FUN_0086b240_00867800(dst, secondHandle);
        }
    }
    FUN_00864f60_00867800(current, name, user);
    current->info->handles[0] = firstHandle;
    current->info->handles[1] = secondHandle;
    DAT_00b508a4_00867800[slot] = current;
    return slot;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
