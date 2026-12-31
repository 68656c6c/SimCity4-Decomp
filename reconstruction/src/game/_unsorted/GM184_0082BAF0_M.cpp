void RZSTLFree(void *block);
struct G184K_0082BAF0 { virtual void d0(); virtual void Enter(); virtual void Leave(); };
struct G184N_0082BAF0 { G184N_0082BAF0 *next; G184N_0082BAF0 *prev; int v; };
struct cGZDrawSystem_0082BAF0 { char unknown_0x00[0x24]; G184N_0082BAF0 *head; char unknown_0x28[4]; G184K_0082BAF0 lock; void UnregisterBufferCache(int v); };
#pragma code_seg(".text$0082BAF0")
void cGZDrawSystem_0082BAF0::UnregisterBufferCache(int v)
{
    lock.Enter();
    G184N_0082BAF0 *n = head->next;
    G184N_0082BAF0 *l = head;
    for (; n != l; n = n->next) if (n->v == v) break;
    if (n != head) {
        G184N_0082BAF0 *nx = n->next;
        G184N_0082BAF0 *pv = n->prev;
        pv->next = nx;
        nx->prev = pv;
        RZSTLFree(n);
    }
    lock.Leave();
}
#pragma code_seg()
