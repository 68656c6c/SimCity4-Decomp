//@@block 004DC710
void  FUN_004dc710_004DC710(int *arg1, int *arg2, int *arg3, int *arg4);

struct N_004DC710_004DC710 { N_004DC710_004DC710 *next; N_004DC710_004DC710 *prev; int v; };
struct It_004DC710_004DC710 { N_004DC710_004DC710 *p; It_004DC710_004DC710(N_004DC710_004DC710 *q) : p(q) {} };
#pragma code_seg(".text$004DC710")
It_004DC710_004DC710 FUN_004dc710_004DC710(N_004DC710_004DC710 *first, N_004DC710_004DC710 *last, const int &val)
{
    while (first != last && !(first->v == val))
        first = first->next;
    return It_004DC710_004DC710(first);
}
#pragma code_seg()







