// d26 draft batch: tiny getters / helpers 0x424AE0-0x427470
struct d26V3_00424C80 { int x, y, z; };
struct d26Vw_00424C80 { char unknown_0x00[0x48]; d26V3_00424C80 pos; char pad_0x54[0x5a - 0x54]; char f5a; char pad_0x5b[0x70 - 0x5b]; char f70;
    void GetPos_424C80(d26V3_00424C80 *out); char F5a_424CA0(); char F70_424CB0(); };

#pragma code_seg()

#pragma code_seg()

#pragma code_seg(".text$00424C80")
void d26Vw_00424C80::GetPos_424C80(d26V3_00424C80 *out)
{
    out->x = pos.x;
    out->y = pos.y;
    out->z = pos.z;
}
#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()
