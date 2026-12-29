struct G35A { char f; G35A* M(); };
#pragma code_seg(".text$0075C9D0")
G35A* G35A::M() { f = 1; return this; }
#pragma code_seg()
