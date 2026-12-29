//@@block 00704790
typedef unsigned int undefined4;

#pragma code_seg(".text$00704790")
typedef bool (*Cmp_704790)(undefined4, undefined4);
const undefined4 &Med_704790(const undefined4 &__a, const undefined4 &__b, const undefined4 &__c, Cmp_704790 __comp)
{
    if (__comp(__a, __b))
        if (__comp(__b, __c))
            return __b;
        else if (__comp(__a, __c))
            return __c;
        else
            return __a;
    else if (__comp(__a, __c))
        return __a;
    else if (__comp(__b, __c))
        return __c;
    else
        return __b;
}
#pragma code_seg()





