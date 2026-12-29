//@@block 00706430
void __fastcall FUN_00706430_00706430_00706430(int arg1);
int FUN_0090cf63_00706430_00706430(...);




















































struct G706T1_00706430_00706430 { int *head; int size; void Erase(int); };
struct G706T2_00706430_00706430 { int *head; int size; void Erase(int); };
struct G706T3_00706430_00706430 { int *head; int size; void Erase(int); };
#pragma code_seg(".text$00706430")
void __fastcall FUN_00706430_00706430_00706430(int arg1)
{
  G706T1_00706430_00706430 *t1 = (G706T1_00706430_00706430 *)(arg1 + 0x8c);
  if (t1->size != 0) {
    t1->Erase(t1->head[1]);
    t1->head[2] = (int)t1->head;
    t1->head[1] = 0;
    t1->head[3] = (int)t1->head;
    t1->size = 0;
  }
  if (t1->head != 0) {
    FUN_0090cf63_00706430_00706430(t1->head);
  }
  if (*(int *)(arg1 + 100) != 0) {
    FUN_0090cf63_00706430_00706430(*(int *)(arg1 + 100));
  }
  G706T2_00706430_00706430 *t2 = (G706T2_00706430_00706430 *)(arg1 + 0x58);
  if (t2->size != 0) {
    t2->Erase(t2->head[1]);
    t2->head[2] = (int)t2->head;
    t2->head[1] = 0;
    t2->head[3] = (int)t2->head;
    t2->size = 0;
  }
  if (t2->head != 0) {
    FUN_0090cf63_00706430_00706430(t2->head);
  }
  G706T3_00706430_00706430 *t3 = (G706T3_00706430_00706430 *)(arg1 + 0x4c);
  if (t3->size != 0) {
    t3->Erase(t3->head[1]);
    t3->head[2] = (int)t3->head;
    t3->head[1] = 0;
    t3->head[3] = (int)t3->head;
    t3->size = 0;
  }
  if (t3->head != 0) {
    FUN_0090cf63_00706430_00706430(t3->head);
  }
  return;
}































