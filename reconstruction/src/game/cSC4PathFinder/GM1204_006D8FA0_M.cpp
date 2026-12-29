//@@block 006D8FA0
struct TripNode { unsigned key; TripNode *prev; float cost; float est; char inQ, closed; unsigned char dir; };
struct TripMap { TripNode *GetNode(unsigned key); };
struct TripPQ { void UpdateNode(TripNode *n); void Push(TripNode *n); };
struct cSC4PathFinder {
    char pad_0xad[0x14]; float hscale; char pad_0x18[0x70 - 0x18]; unsigned char flags; char pad_0x71[0xc8 - 0x71];
    unsigned counts[9]; unsigned char blocked; char pad_0xed[0x114 - 0xed]; TripPQ pq; char pad_0x115[0x128 - 0x115]; TripMap map;
    float Heuristic(unsigned a, unsigned b);
    void AddTripNode(unsigned a1, unsigned a2, unsigned char a3, unsigned char dir, float c, TripNode *prev, float limit, char flag);
};
#pragma code_seg(".text$006D8FA0")
void cSC4PathFinder::AddTripNode(unsigned a1, unsigned a2, unsigned char a3, unsigned char dir, float c, TripNode *prev, float limit, char flag)
{
    if (blocked & (1 << dir)) return;
    unsigned key = ((((unsigned)(unsigned char)prev->dir << 2 | a3) << 8 | dir) << 8 | (unsigned char)a1) << 8 | (unsigned char)a2;
    if (flag) key |= 0x80000000;
    if (prev->prev && prev->prev->key == key) return;
    float cost = c + prev->cost;
    if (!(flags & 1) && !(cost <= limit)) {
        if (++counts[dir] > 0x40) blocked |= (unsigned char)(1 << dir);
        return;
    }
    TripNode *n = map.GetNode(key);
    char inQ = n->inQ;
    if (inQ && cost >= n->cost) return;
    if (n->closed && cost >= n->cost) return;
    n->prev = prev;
    n->closed = 0;
    n->cost = cost;
    n->est = Heuristic(a1, a2) * hscale + cost;
    n->dir = a3;
    if (inQ) {
        pq.UpdateNode(n);
        return;
    }
    pq.Push(n);
    n->inQ = 1;
}
#pragma code_seg()








