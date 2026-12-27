// flags: icl
// libjpeg marker reader in the style of jdmarker.c (get_app0), for the marker that Gimex writes.
struct jpeg_decompress_struct_00A0FFB0;
typedef jpeg_decompress_struct_00A0FFB0 *j_decompress_ptr_00A0FFB0;

struct jpeg_source_mgr_00A0FFB0 {
	const unsigned char *next_input_byte;
	int bytes_in_buffer;
	void (*init_source)(j_decompress_ptr_00A0FFB0 cinfo);
	int (*fill_input_buffer)(j_decompress_ptr_00A0FFB0 cinfo);
	void (*skip_input_data)(j_decompress_ptr_00A0FFB0 cinfo, long num_bytes);
};

struct jpeg_decompress_struct_00A0FFB0 {
	int pad_0x0[5];
	jpeg_source_mgr_00A0FFB0 *src;	// +0x14
};

extern "C" int strncmp(const char *, const char *, unsigned int);
extern int g_isGimexArgb_00A0FFB0;

#define MARKER_LEN 9

#define MAKE_BYTE_AVAIL_00A0FFB0(cinfo, action) \
	if (bytes_in_buffer == 0) { \
		if (!(*datasrc->fill_input_buffer)(cinfo)) { action; } \
		next_input_byte = datasrc->next_input_byte; \
		bytes_in_buffer = datasrc->bytes_in_buffer; \
	}

#define INPUT_BYTE_00A0FFB0(cinfo, V, action) \
	do { MAKE_BYTE_AVAIL_00A0FFB0(cinfo, action) \
		bytes_in_buffer--; \
		V = *next_input_byte++; } while (0)

#define INPUT_2BYTES_00A0FFB0(cinfo, V, action) \
	do { MAKE_BYTE_AVAIL_00A0FFB0(cinfo, action) \
		bytes_in_buffer--; \
		V = ((unsigned int)*next_input_byte++) << 8; \
		MAKE_BYTE_AVAIL_00A0FFB0(cinfo, action) \
		bytes_in_buffer--; \
		V += *next_input_byte++; } while (0)

#pragma code_seg(".text$00A0FFB0")
int lib_A0FFB0_00A0FFB0(j_decompress_ptr_00A0FFB0 cinfo)
{
	int length;
	char b[MARKER_LEN];
	int buffp;
	jpeg_source_mgr_00A0FFB0 *datasrc = cinfo->src;
	const unsigned char *next_input_byte = datasrc->next_input_byte;
	int bytes_in_buffer = datasrc->bytes_in_buffer;

	INPUT_2BYTES_00A0FFB0(cinfo, length, return 0);
	length -= 2;
	if (length >= MARKER_LEN) {
		for (buffp = 0; buffp < MARKER_LEN; buffp++)
			INPUT_BYTE_00A0FFB0(cinfo, b[buffp], return 0);
		length -= MARKER_LEN;
	}
	// As in the original, a shorter marker compares an unset buffer.
	if (strncmp(b, "GIMEXARGB", MARKER_LEN) == 0)
		g_isGimexArgb_00A0FFB0 = 1;
	datasrc->next_input_byte = next_input_byte;
	datasrc->bytes_in_buffer = bytes_in_buffer;
	if (length > 0)
		(*cinfo->src->skip_input_data)(cinfo, length);
	return 1;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
