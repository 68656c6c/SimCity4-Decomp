typedef unsigned int uint;
typedef unsigned long long ulonglong_0041C1A0;
typedef signed char sbyte_0041C1A0;
typedef int code(...);
 typedef unsigned short wchar_t;
uint FUN_008793ec_0041C1A0(...);
uint FUN_0090ddf1_0041C1A0(...);
extern unsigned char DAT_00b207c0_0041C1A0;
extern unsigned char DAT_00b207dc_0041C1A0;
extern unsigned char DAT_00b43cec_0041C1A0;
extern unsigned char DAT_00b43d2c_0041C1A0;
extern unsigned char DAT_00b43d30_0041C1A0;
extern unsigned char DAT_00b43d8c_0041C1A0;
extern unsigned char DAT_00b43da8_0041C1A0;

/* mac: cSC4AdvisorTraffic::update_variables (mac 00335d98, string) */

void RZSTLFree(void *block);
#define GM513_V1_0041C1A0(n) virtual void v##n();
#define GM513_V4_0041C1A0(n) GM513_V1_0041C1A0(n##0) GM513_V1_0041C1A0(n##1) GM513_V1_0041C1A0(n##2) GM513_V1_0041C1A0(n##3)
#define GM513_V8_0041C1A0(n) GM513_V4_0041C1A0(n##0) GM513_V4_0041C1A0(n##1)
struct gm513_IU_0041C1A0 { virtual void u0_0041C1A0(); virtual void u1_0041C1A0(); virtual void Release(); };
struct gm513_IVec_0041C1A0 : gm513_IU_0041C1A0 { virtual void Set(float, float); };
struct gm513_Cheat_0041C1A0 {
  virtual void va00(); virtual void va01(); virtual void va02(); virtual void va03();
  virtual void va10(); virtual void va11(); virtual void va12(); virtual void va13();
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
  virtual void vc();
  virtual void SetF(const char*, double);
  virtual void SetV(const char*, double, gm513_IVec_0041C1A0*);
};
struct gm513_Grid_0041C1A0 {
  virtual void va0(); virtual void va1(); virtual void va2(); virtual void va3();
  virtual void vb(); virtual void vc(); virtual void vd();
  virtual unsigned char Get(int, int);
};
struct gm513_Sim_0041C1A0 {
  virtual void va00(); virtual void va01(); virtual void va02(); virtual void va03();
  virtual void va10(); virtual void va11(); virtual void va12(); virtual void va13();
  virtual void vb(); virtual void vc();
  virtual gm513_Grid_0041C1A0* GetGrid();
  virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
  virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
  virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
  virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
  virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
  virtual void vg(); virtual void vfn_0x80(); virtual void vfn_0x84();
  virtual char* GetStats();
};
struct gm513_Eff_0041C1A0 {
  virtual void va0(); virtual void va1(); virtual void va2(); virtual void va3();
  virtual void vb();
  virtual float* Get(float*);
};
struct gm513_Ports2_0041C1A0 {
  GM513_V8_0041C1A0(a) GM513_V8_0041C1A0(b) GM513_V8_0041C1A0(c) GM513_V8_0041C1A0(d) GM513_V8_0041C1A0(e) GM513_V8_0041C1A0(f) GM513_V8_0041C1A0(g)
  GM513_V8_0041C1A0(h) GM513_V8_0041C1A0(i) GM513_V4_0041C1A0(j)
  virtual gm513_Eff_0041C1A0* Slot76();
  virtual gm513_Eff_0041C1A0* Slot77();
};
struct gm513_Port_0041C1A0 : gm513_IU_0041C1A0 {
  virtual void va00(); virtual void va01(); virtual void va02(); virtual void va03();
  virtual void va10(); virtual void va11(); virtual void va12(); virtual void va13();
  virtual void vb00(); virtual void vb01(); virtual void vb02(); virtual void vb03();
  virtual void vb10(); virtual void vb11(); virtual void vb12(); virtual void vb13();
  virtual void vc(); virtual void vd();
  virtual void GetPos(int*, int*);
  virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
  virtual void vfn_0x68(); virtual void vg();
  virtual char IsX();
};
struct gm513_Vec_0041C1A0 {
  gm513_Port_0041C1A0** b; gm513_Port_0041C1A0** e; gm513_Port_0041C1A0** c;
  gm513_Vec_0041C1A0() : b(0), e(0), c(0) {}
  ~gm513_Vec_0041C1A0() { if (b) RZSTLFree((void *)((int)b)); }
};
struct gm513_PortMgr_0041C1A0 {
  virtual void va00(); virtual void va01(); virtual void va02(); virtual void va03();
  virtual void va10(); virtual void va11(); virtual void va12(); virtual void va13();
  virtual void Fill(gm513_Vec_0041C1A0*);
};
struct gm513_Rel_0041C1A0 { virtual void u0_0041C1A0(); virtual void u1_0041C1A0(); virtual void Release();
    virtual void va0(); virtual void va1(); virtual void va2(); virtual void va3();
    virtual char Pos(int*, int*); };
struct gm513_Node_0041C1A0 { gm513_Node_0041C1A0* next; gm513_Node_0041C1A0* prev; gm513_Rel_0041C1A0* data; };
struct gm513_Alloc_0041C1A0 {
  virtual void va(); virtual void vb(); virtual void vc();
  virtual gm513_Node_0041C1A0* Alloc(int);
  virtual void Free(void*);
};
struct gm513_Fw_0041C1A0 {
  virtual void va0(); virtual void va1(); virtual void va2(); virtual void va3();
  virtual void vb();
  virtual void GetSvc(unsigned, unsigned, gm513_Alloc_0041C1A0**);
};
struct gm513_Tmp_0041C1A0 { gm513_Alloc_0041C1A0* p; gm513_Tmp_0041C1A0() : p(0) {} ~gm513_Tmp_0041C1A0(); };
struct gm513_Gz_0041C1A0 {
  virtual void va(); virtual void vb(); virtual void vc();
  virtual void Create(unsigned, unsigned, void*);
};
__forceinline gm513_Alloc_0041C1A0* gm513_GetAlloc_0041C1A0() {
  if (*(gm513_Alloc_0041C1A0**)&DAT_00b207dc_0041C1A0 == 0) {
    gm513_Tmp_0041C1A0 t;
    gm513_Fw_0041C1A0* f = (gm513_Fw_0041C1A0*)FUN_008793ec_0041C1A0();
    if (f != 0) f->GetSvc(0x3ae4bea3, 0x3ae4beab, &t.p);
    *(gm513_Alloc_0041C1A0**)&DAT_00b207dc_0041C1A0 = t.p;
  }
  return *(gm513_Alloc_0041C1A0**)&DAT_00b207dc_0041C1A0;
}
struct gm513_List_0041C1A0 {
  gm513_Node_0041C1A0* head;
  __forceinline gm513_List_0041C1A0() : head(0) {
    gm513_Node_0041C1A0* n = gm513_GetAlloc_0041C1A0()->Alloc(12);
    n->next = n;
    n->prev = n;
    head = n;
  }
  ~gm513_List_0041C1A0();
};
struct gm513_Net_0041C1A0 {
  virtual void va00(); virtual void va01(); virtual void va02(); virtual void va03();
  virtual void va10(); virtual void va11(); virtual void va12(); virtual void va13();
  virtual void vb00(); virtual void vb01(); virtual void vb02(); virtual void vb03();
  virtual void vb10(); virtual void vb11(); virtual void vb12(); virtual void vb13();
  virtual void vc();
  virtual void GetConn(int, gm513_List_0041C1A0*);
};
struct gm513_Ref_0041C1A0 {
  gm513_IVec_0041C1A0* p;
  gm513_Ref_0041C1A0() : p(0) {}
  ~gm513_Ref_0041C1A0() { if (p) p->Release(); }
  __forceinline void New() {
    gm513_Gz_0041C1A0* gz = (gm513_Gz_0041C1A0*)FUN_0090ddf1_0041C1A0();
    if (p) { gm513_IVec_0041C1A0* t = p; p = 0; t->Release(); }
    gz->Create(0x6a26d049, 0x6a26d050, &p);
  }
};
struct gm513_Self_0041C1A0 {
  void update_variables();
  void Finish();
};
#define GM513_F_0041C1A0(o) (*(float*)(st + (o)))
#define GM513_I_0041C1A0(o) (*(int*)(st + (o)))
#define GM513_U_0041C1A0(o) (*(unsigned*)(st + (o)))
#define GM513_PCT_0041C1A0(n, o) cheat->SetF(n, GM513_F_0041C1A0(o) * 100.0f)
#define GM513_UTIL_0041C1A0(n, xo, yo, po) \
  ref.New(); \
  v = (int)(GM513_F_0041C1A0(po) * 100.0f); \
  ref.p->Set((float)GM513_I_0041C1A0(xo), (float)GM513_I_0041C1A0(yo)); \
  cheat->SetV(n, (double)v, ref.p)
#define GM513_CONG_0041C1A0(n1, po, n2, co) \
  GM513_PCT_0041C1A0(n1, po); \
  cheat->SetF(n2, (double)GM513_U_0041C1A0(co))
#define GM513_HEAT_0041C1A0(n, xo, yo, po) \
  ref.New(); \
  ref.p->Set((float)GM513_I_0041C1A0(xo), (float)GM513_I_0041C1A0(yo)); \
  cheat->SetV(n, GM513_F_0041C1A0(po) * 100.0f, ref.p)
#define GM513_NOROAD_0041C1A0(mgr, n) { \
  gm513_Vec_0041C1A0 vec; \
  bool found = false; \
  (mgr)->Fill(&vec); \
  while (vec.b != vec.e) { \
    gm513_Port_0041C1A0* port = vec.e[-1]; \
    if (!found && !port->IsX()) { \
      int px, py; \
      ref.New(); \
      port->GetPos(&px, &py); \
      ref.p->Set((float)px, (float)py); \
      found = true; \
      cheat->SetV(n, 1.0, ref.p); \
    } \
    port->Release(); \
    --vec.e; \
  } \
  if (!found) cheat->SetV(n, 0.0, 0); \
}
#define GM513_DRAIN_0041C1A0() \
  while (list.head->next != list.head) { \
    if (list.head->prev->data->Pos(&cx, &cy)) { \
      int val = grid->Get(cx, cy); \
      if (val > best) { bestx = cx; besty = cy; best = val; } \
    } \
    gm513_Node_0041C1A0* node = list.head->prev; \
    gm513_Node_0041C1A0* nn = node->next; \
    gm513_Node_0041C1A0* np = node->prev; \
    np->next = nn; \
    nn->prev = np; \
    gm513_Rel_0041C1A0* d = node->data; \
    if (d) d->Release(); \
    gm513_GetAlloc_0041C1A0()->Free(node); \
  }
#pragma code_seg(".text$0041C1A0")
void gm513_Self_0041C1A0::update_variables()
{
    gm513_Cheat_0041C1A0* cheat = *(gm513_Cheat_0041C1A0**)&DAT_00b207c0_0041C1A0;
    gm513_Sim_0041C1A0* sim = *(gm513_Sim_0041C1A0**)&DAT_00b43da8_0041C1A0;
    char* st = sim->GetStats();
    int v;
    GM513_PCT_0041C1A0("g_road_funding_p", 0x228);
    GM513_PCT_0041C1A0("g_masstransit_funding_p", 0x22c);
    cheat->SetF("g_transit_strike", (double)(int)(*(char*)(st + 0x230) != 0));
    cheat->SetF("ga_freight_trip_length", (double)*(unsigned char*)(st + 0x238));
    GM513_PCT_0041C1A0("ga_rail_congestion", 0x14);
    GM513_PCT_0041C1A0("ga_monorail_station_utilization_p", 0x18c);
    GM513_PCT_0041C1A0("ga_elevated_station_utilization_p", 0x178);
    GM513_PCT_0041C1A0("ga_bus_station_utilization_p", 0x13c);
    GM513_PCT_0041C1A0("ga_train_station_utilization_p", 0x150);
    GM513_PCT_0041C1A0("ga_subway_station_utilization_p", 0x164);
    GM513_PCT_0041C1A0("ga_elevated_station_utilization_p", 0x178);
    GM513_PCT_0041C1A0("ga_monorail_station_utilization_p", 0x18c);
    gm513_Ref_0041C1A0 ref;
    GM513_UTIL_0041C1A0("l_monorail_station_utilization_pl", 0x190, 0x194, 0x198);
    GM513_UTIL_0041C1A0("l_elevated_station_utilization_pl", 0x17c, 0x180, 0x184);
    GM513_UTIL_0041C1A0("l_bus_station_utilization_pl", 0x140, 0x144, 0x148);
    GM513_UTIL_0041C1A0("l_train_station_utilization_pl", 0x154, 0x158, 0x15c);
    GM513_UTIL_0041C1A0("l_subway_station_utilization_pl", 0x168, 0x16c, 0x170);
    GM513_UTIL_0041C1A0("l_elevated_station_utilization_pl", 0x17c, 0x180, 0x184);
    GM513_UTIL_0041C1A0("l_monorail_station_utilization_pl", 0x190, 0x194, 0x198);
    GM513_CONG_0041C1A0("ga_road_congestion", 0, "g_road_congestion_tile_count", 4);
    GM513_CONG_0041C1A0("ga_rail_congestion", 0x14, "g_rail_congestion_tile_count", 0x18);
    GM513_CONG_0041C1A0("ga_subway_congestion", 0x8c, "g_subway_congestion_tile_count", 0x90);
    GM513_CONG_0041C1A0("ga_elevated_congestion", 0xa0, "g_elevated_congestion_tile_count", 0xa4);
    GM513_CONG_0041C1A0("ga_monorail_congestion", 0xb4, "g_monorail_congestion_tile_count", 0xb8);
    GM513_CONG_0041C1A0("ga_street_congestion", 0x3c, "g_street_congestion_tile_count", 0x40);
    GM513_CONG_0041C1A0("ga_avenue_congestion", 0x78, "g_avenue_congestion_tile_count", 0x7c);
    GM513_CONG_0041C1A0("ga_bridge_congestion", 0x104, "g_bridge_congestion_tile_count", 0x108);
    GM513_HEAT_0041C1A0("l_road_congestion_h", 8, 0xc, 0x10);
    GM513_HEAT_0041C1A0("l_rail_congestion_h", 0x1c, 0x20, 0x24);
    GM513_HEAT_0041C1A0("l_subway_congestion_h", 0x94, 0x98, 0x9c);
    GM513_HEAT_0041C1A0("l_street_congestion_h", 0x44, 0x48, 0x4c);
    GM513_HEAT_0041C1A0("l_avenue_congestion_h", 0x80, 0x84, 0x88);
    GM513_HEAT_0041C1A0("l_elevated_congestion_h", 0xa8, 0xac, 0xb0);
    GM513_HEAT_0041C1A0("l_monorail_congestion_h", 0xbc, 0xc0, 0xc4);
    GM513_HEAT_0041C1A0("l_bridge_congestion_h", 0x10c, 0x110, 0x114);
    { float eff;
    cheat->SetF("ga_airport_efficiency", *(*(gm513_Ports2_0041C1A0**)&DAT_00b43cec_0041C1A0)->Slot77()->Get(&eff) * 100.0f); }
    { float eff;
    cheat->SetF("ga_seaport_efficiency", *(*(gm513_Ports2_0041C1A0**)&DAT_00b43cec_0041C1A0)->Slot76()->Get(&eff) * 100.0f); }
    GM513_NOROAD_0041C1A0(*(gm513_PortMgr_0041C1A0**)&DAT_00b43d2c_0041C1A0, "l_airport_no_road_access");
    GM513_NOROAD_0041C1A0(*(gm513_PortMgr_0041C1A0**)&DAT_00b43d30_0041C1A0, "l_seaport_no_road_access");
    gm513_Net_0041C1A0* net = *(gm513_Net_0041C1A0**)&DAT_00b43d8c_0041C1A0;
    gm513_List_0041C1A0 list;
    gm513_Grid_0041C1A0* grid = sim->GetGrid();
    int cx, cy;
    int bestx = 0;
    int besty = 0;
    int best = 0;
    net->GetConn(2, &list);

    GM513_DRAIN_0041C1A0();
    ref.New();
    ref.p->Set((float)bestx, (float)besty);
    cheat->SetV("l_road_connection_congestion_h", (double)best, ref.p);
    best = 0;
    net->GetConn(8, &list);
    GM513_DRAIN_0041C1A0();
    ref.New();
    ref.p->Set((float)bestx, (float)besty);
    cheat->SetV("l_avenue_connection_congestion_h", (double)best, ref.p);
    net->GetConn(1, &list);
    unsigned count = 0;
    for (gm513_Node_0041C1A0* q = list.head->next; q != list.head; q = q->next)
    {
        ++count;
    }
    cheat->SetF("g_rail_neighbor_connection_count", (double)count);
    Finish();
}
#pragma code_seg()
