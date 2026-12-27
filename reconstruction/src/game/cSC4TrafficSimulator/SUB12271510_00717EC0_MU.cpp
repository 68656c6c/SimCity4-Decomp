// cSC4TrafficSimulator_00717EC0: depth-first walk over the connected networks of one
// travel type. Each visited side of a cell is stamped with the current walk id;
// the id is advanced when anything was stamped.
#include <deque>
#include <vector>

struct NetworkNode_00717EC0 {
  int field_0x0;
  unsigned char connectionCount;
  unsigned char field_0x5;
  unsigned char type;
  unsigned char field_0x7;
  int field_0x8;
  unsigned short mark[4];   // last walk id, per side
  NetworkNode_00717EC0* next;
};

struct MapCell_00717EC0 {
  unsigned short connections[22];   // per travel type: bit (side + otherSide * 4)
  unsigned char flags;              // 2: has a link to another cell
  unsigned char field_0x2d;
};

typedef std::vector<std::vector<int> > IdGrid_00717EC0;

struct GridSource_00717EC0 {
  virtual void vfn_0x00_00717EC0(); virtual void vfn_0x04_00717EC0(); virtual void vfn_0x08_00717EC0(); virtual void vfn_0x0c_00717EC0();
  virtual void vfn_0x10_00717EC0(); virtual void vfn_0x14_00717EC0(); virtual void vfn_0x18_00717EC0(); virtual void vfn_0x1c_00717EC0();
  virtual void vfn_0x20_00717EC0(); virtual void vfn_0x24_00717EC0(); virtual void vfn_0x28_00717EC0(); virtual void vfn_0x2c_00717EC0();
  virtual void vfn_0x30_00717EC0(); virtual void vfn_0x34_00717EC0(); virtual void vfn_0x38_00717EC0(); virtual void vfn_0x3c_00717EC0();
  virtual void vfn_0x40_00717EC0(); virtual void vfn_0x44_00717EC0(); virtual void vfn_0x48_00717EC0(); virtual void vfn_0x4c_00717EC0();
  virtual void vfn_0x50_00717EC0(); virtual void vfn_0x54_00717EC0(); virtual void vfn_0x58_00717EC0(); virtual void vfn_0x5c_00717EC0();
  virtual IdGrid_00717EC0* GetIdGrid();   // +0x60
};

struct WalkKey_00717EC0 { unsigned char x; unsigned char z; unsigned char dir; unsigned char step; };

struct LinkNode_00717EC0 {
  LinkNode_00717EC0* next;
  unsigned short key;
  unsigned short pad_0x6;
  unsigned char x;
  unsigned char z;
  unsigned short typeMask;
};
struct LinkIterator_00717EC0 {
  LinkNode_00717EC0* node;
  void* table;
  LinkIterator_00717EC0(LinkNode_00717EC0* n, void* t) : node(n), table(t) {}
};
struct LinkMap_00717EC0 { LinkIterator_00717EC0 find(const unsigned short& key); };   // 0x60D170

struct CellRect_00717EC0 {
  int minX; int minZ; int maxX; int maxZ;
  bool Contains(int x, int z) const { return x >= minX && z >= minZ && x <= maxX && z <= maxZ; }
};

extern int gTypeBit_00717EC0[];        // 0xAB3244
extern int gDirX_00717EC0[];           // 0xAB325C
extern int gDirZ_00717EC0[];           // 0xAB326C
extern int gOppositeDir_00717EC0[];    // 0xAB3394

class cSC4TrafficSimulator_00717EC0 {
public:
  char pad_0x00[0x58];
  MapCell_00717EC0* cells;
  int pad_0x5c;
  unsigned short walkId;
  char pad_0x62[0x7c - 0x62];
  std::vector<std::vector<NetworkNode_00717EC0*> > nodes;
  char pad_0x88[0xc8 - 0x88];
  LinkMap_00717EC0 links;
  char pad_0xc9[0x18c - 0xc9];
  CellRect_00717EC0 bounds;
  char pad_0x19c[0x704 - 0x19c];
  GridSource_00717EC0* grid;

  // 0x70FB30; the binary inlines it at two of the five uses here
  NetworkNode_00717EC0* GetNode_00717EC0(unsigned int type, int x, int z)
  {
    NetworkNode_00717EC0* node = nodes[x][z];
    while (node) {
      if (node->type == type) return node;
      node = node->next;
    }
    return 0;
  }
  void WalkNetwork(int x, int z, int type, int dir);
};

#pragma code_seg(".text$00717EC0")
void cSC4TrafficSimulator_00717EC0::WalkNetwork(int x, int z, int type, int dir)
{
  std::deque<WalkKey_00717EC0> stack;
  int typeBit = gTypeBit_00717EC0[type];
  bool changed = false;
  NetworkNode_00717EC0* node = GetNode_00717EC0(type, x, z);
  if (!node) return;
  if (node->mark[dir] != 0) return;
  if (node->connectionCount > 2) return;
  if (cells[(x << 8) | z].flags & 2) return;
  IdGrid_00717EC0* ids = grid->GetIdGrid();
  WalkKey_00717EC0 key;
  key.x = (unsigned char)x;
  key.z = (unsigned char)z;
  key.dir = (unsigned char)dir;
  key.step = 0;
  int nextX, nextZ, nextDir;
  NetworkNode_00717EC0* nextNode;
  for (;;) {
    int cellX = key.x;
    int cellZ = key.z;
    MapCell_00717EC0* cell = &cells[(cellX << 8) | cellZ];
    bool found = false;
    for (; key.step < 4 && !found; ++key.step) {
      int from = key.dir;
      int to = key.step;
      if (cell->connections[typeBit] & (1 << (to + from * 4))) {
        node->mark[from] = walkId;
        changed = true;
        nextX = cellX + gDirX_00717EC0[to];
        nextZ = cellZ + gDirZ_00717EC0[to];
        if (bounds.Contains(nextX, nextZ)) {
          nextDir = gOppositeDir_00717EC0[to];
          nextNode = GetNode_00717EC0(type, nextX, nextZ);
          if (!nextNode) {
            // a multi-cell piece: go on to its far side
            int id = (*ids)[nextX][nextZ];
            if (!id) continue;
            do {
              nextZ += gDirZ_00717EC0[to];
              nextX += gDirX_00717EC0[to];
              if (!bounds.Contains(nextX, nextZ)) goto nextStep;
            } while ((*ids)[nextX][nextZ] == id);
            nextNode = GetNode_00717EC0(type, nextX, nextZ);
          }
          if (nextNode && nextNode->mark[nextDir] == 0) found = true;
        } else if ((cell->connections[typeBit] & (1 << (from + to * 4))) && node->mark[to] == 0) {
          nextDir = to;
          found = true;
          nextX = cellX;
          nextZ = cellZ;
          nextNode = node;
        }
      }
    nextStep:;
    }
    if (!found && key.step < 5 && (cell->flags & 2)) {
      key.step++;
      LinkIterator_00717EC0 it = links.find((unsigned short)((key.x << 8) | key.z));
      LinkNode_00717EC0* link = it.node;
      if (link && ((1 << typeBit) & link->typeMask)) {
        node->mark[key.dir] = walkId;
        nextX = link->x;
        nextZ = link->z;
        nextDir = key.dir;
        nextNode = GetNode_00717EC0(type, nextX, nextZ);
        if (nextNode && nextNode->mark[nextDir] == 0) found = true;
      }
    }
    if (found) {
      stack.push_back(key);
      key.x = (unsigned char)nextX;
      key.dir = (unsigned char)nextDir;
      key.z = (unsigned char)nextZ;
      key.step = 0;
      node = nextNode;
    } else {
      if (stack.empty()) break;
      key = stack.back();
      stack.pop_back();
      node = GetNode_00717EC0(type, key.x, key.z);
      if (!node) return;
    }
  }
  if (changed) walkId++;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
