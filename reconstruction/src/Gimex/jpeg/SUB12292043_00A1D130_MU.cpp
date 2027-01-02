// flags: icl
// Gimex JPEG reader, source manager (after jdatasrc.c of the IJG's JPEG library, release 6a, which is freely
// usable under the IJG licence): init_source marks the start of the file, so that an empty file is an error.
// The other methods of the source manager follow at 0x00A1D140.
struct jpeg_error_mgr_00A1D130;
struct jpeg_memory_mgr_00A1D130;
struct jpeg_progress_mgr_00A1D130;
struct jpeg_decompress_struct_00A1D130;
typedef jpeg_decompress_struct_00A1D130 *j_decompress_ptr_00A1D130;

struct jpeg_source_mgr_00A1D130
{
	const unsigned char *next_input_byte;
	unsigned bytes_in_buffer;
	void (*init_source)(j_decompress_ptr_00A1D130 cinfo);
	int (*fill_input_buffer)(j_decompress_ptr_00A1D130 cinfo);
	void (*skip_input_data)(j_decompress_ptr_00A1D130 cinfo, long num_bytes);
	int (*resync_to_restart)(j_decompress_ptr_00A1D130 cinfo, int desired);
	void (*term_source)(j_decompress_ptr_00A1D130 cinfo);
};

struct my_source_mgr_00A1D130
{
	jpeg_source_mgr_00A1D130 pub;
	void *infile;
	unsigned char *buffer;
	int start_of_file;       // +0x24
};

struct jpeg_decompress_struct_00A1D130
{
	jpeg_error_mgr_00A1D130 *err;
	jpeg_memory_mgr_00A1D130 *mem;
	jpeg_progress_mgr_00A1D130 *progress;
	int is_decompressor;
	int global_state;
	jpeg_source_mgr_00A1D130 *src;    // +0x14
};

#pragma code_seg(".text$00A1D130")
void init_source_00A1D130(j_decompress_ptr_00A1D130 cinfo)
{
	my_source_mgr_00A1D130 *src = (my_source_mgr_00A1D130 *)cinfo->src;
	src->start_of_file = 1;
}
