//@@block 0056D060
template <class T> struct W_prmw_0056D060 { T v; W_prmw_0056D060() {} W_prmw_0056D060(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_0056D060 &operator=(T x) { v = x; return *this; } };
struct G88R_0056D060_0056D060 { virtual void r0_0056D060(); virtual void AddRef(); virtual void Release(); };
struct G88N_0056D060_0056D060 { G88N_0056D060_0056D060 *next; W_prmw_0056D060<long> key; W_prmw_0056D060<int> pad; G88R_0056D060_0056D060 *val; };
struct G88X_0056D060_0056D060 { char pad[0xa8e]; G88N_0056D060_0056D060 **beg; G88N_0056D060_0056D060 **end;
  unsigned Sz_0056D060() { return end - beg; }
  void Done(G88R_0056D060_0056D060 *k, G88R_0056D060_0056D060 *v); };
inline void Clear_0056D060_0056D060(G88R_0056D060_0056D060 *&r) { G88R_0056D060_0056D060 *t = r; if (t) { r = 0; t->Release(); } }
#pragma code_seg(".text$0056D060")
void G88X_0056D060_0056D060::Done(G88R_0056D060_0056D060 *k, G88R_0056D060_0056D060 *v)
{
    if (k)
        k->AddRef();
    G88N_0056D060_0056D060 *p = (*(G88N_0056D060_0056D060 ** volatile*)&beg)[(unsigned)k % Sz_0056D060()];
    while (p && p->key != (long)k)
        p = p->next;
    if (k)
        k->Release();
    if (p && p->val == v)
        Clear_0056D060_0056D060(p->val);
}
#pragma code_seg()


