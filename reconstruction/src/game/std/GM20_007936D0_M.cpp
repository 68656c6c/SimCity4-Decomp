struct G20E { void F00793380(); };
struct G20N { G20N *next, *prev; G20E e; };
void RZSTLFree(void *block);
struct G20L { G20N *head; ~G20L(); };
#pragma code_seg(".text$007936D0")
G20L::~G20L()
{
	G20N *n = head->next;
	while (n != head) {
		G20N *cur = n;
		n = n->next;
		cur->e.F00793380();
		RZSTLFree(cur);
	}
	head->next = head;
	head->prev = head;
}
#pragma code_seg()
