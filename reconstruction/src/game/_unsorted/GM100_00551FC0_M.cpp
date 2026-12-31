void RZSTLFree(void *block);
struct G100I_00551FC0 { virtual void v0(); virtual void v1(); virtual void Release(); };
struct G100N_00551FC0 { G100N_00551FC0 *next, *prev; char unknown_0x08[0x2c]; G100I_00551FC0 *obj; };
struct G100C_00551FC0 { G100N_00551FC0 *head; void Clear(); };
#pragma code_seg(".text$00551FC0")
void G100C_00551FC0::Clear()
{
	G100N_00551FC0 *n = head->next;
	while (n != head) {
		G100N_00551FC0 *cur = n;
		n = n->next;
		G100I_00551FC0 *o = cur->obj; if (o) o->Release();
		RZSTLFree(cur);
	}
	head->next = head;
	head->prev = head;
}
#pragma code_seg()

