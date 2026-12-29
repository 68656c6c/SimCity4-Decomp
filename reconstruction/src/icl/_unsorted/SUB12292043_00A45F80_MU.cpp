// flags: icl
// Gimex JPEG reader, memory manager (jmemansi.c of the IJG's JPEG library, release 6a, which is freely usable
// under the IJG licence): jpeg_mem_init returns the memory limit, DEFAULT_MAX_MEM, which EA set to 10,000,000 bytes.
struct jpeg_common_struct_00A45F80;
typedef jpeg_common_struct_00A45F80 *j_common_ptr_00A45F80;

#define DEFAULT_MAX_MEM 10000000L

#pragma code_seg(".text$00A45F80")
long jpeg_mem_init_00A45F80(j_common_ptr_00A45F80)
{
	return DEFAULT_MAX_MEM;   // just set max_memory_to_use
}
