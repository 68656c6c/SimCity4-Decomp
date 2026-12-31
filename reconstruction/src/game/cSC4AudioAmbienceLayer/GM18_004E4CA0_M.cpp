struct G18Occ { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void Rel(); };
struct G18Set { bool Remove(G18Occ *o); };
struct G18Layer { char unknown_0x00[0x28]; G18Set *set; char unknown_0x2c[0xf8]; int count; bool RemoveOccupant(G18Occ *o); };
#pragma code_seg(".text$004E4CA0")
bool G18Layer::RemoveOccupant(G18Occ *o)
{
  if (o && set->Remove(o)) {
    o->Rel();
    count--;
    return true;
  }
  return false;
}
#pragma code_seg()
