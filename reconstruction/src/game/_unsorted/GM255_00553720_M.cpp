struct G255Rel_00553720 { virtual void v0(); virtual void v1(); virtual void Release(); };
struct G255Loc_00553720 { G255Rel_00553720 *p; char rest[8]; ~G255Loc_00553720() { if (p) p->Release(); } };
void RZSTLFree(void *block);
struct G255Dq_00553720 {
  G255Loc_00553720 *cur, *first, *last; G255Loc_00553720 **node;
  void PopFront();
};
#pragma code_seg(".text$00553720")
void G255Dq_00553720::PopFront()
{
  if (cur != last - 1) {
    cur->~G255Loc_00553720();
    ++cur;
  } else {
    cur->~G255Loc_00553720();
    if (first) RZSTLFree(first);
    ++node;
    first = *node;
    last = first + 10;
    cur = first;
  }
}
#pragma code_seg()
