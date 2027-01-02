/*
 * mksyms - writes a COFF object that defines absolute symbols.
 *
 * Decompiled code calls functions and uses globals that still live in the
 * scaffold (or in data blobs). Those have fixed addresses, so each is exported
 * as an absolute symbol (section number IMAGE_SYM_ABSOLUTE); the linker then
 * resolves calls and data references to exactly the original address.
 *
 * usage: mksyms syms.obj [-own objects\*.obj ...] symbols.txt [more.txt ...]
 *   Each line: "<hex VA> <F|D> <linker name>", '#' starts a comment.
 *   F marks code (call/jmp targets), D marks data, X reserves a name that
 *   decompiled source defines itself: no symbol is written for it, and later
 *   files cannot define it either (symbols_src.txt is read first). Link 7.10 resolves REL32
 *   fix-ups against an absolute symbol as if its value were an RVA but DIR32
 *   fix-ups as a plain VA, so code symbols are written as RVAs (VA - image
 *   base). Taking the address of an F symbol therefore needs a constant cast.
 *   -own <pattern>: the objects that will be linked. A placeholder (address 0,
 *   for names only discarded code mentions) is left out when one of them defines
 *   the name: next to a library member with the same COMDAT, link 7.10 reports
 *   LNK2005 for such a pair, or crashes in LIB::Search when an object given
 *   directly has the COMDAT as well. An absolute symbol with an address is always
 *   written, so a real clash stays an error.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define IMAGE_BASE 0x00400000
#define MAX_SYMS 200000

static IMAGE_SYMBOL g_syms[MAX_SYMS];
static char *g_strtab;
static DWORD g_strsize = 4, g_strcap;

static DWORD add_string(const char *s)
{
	DWORD len = (DWORD)strlen(s) + 1, off;
	if (g_strsize + len > g_strcap) {
		g_strcap = (g_strcap + len) * 2;
		g_strtab = (char *)realloc(g_strtab, g_strcap);
	}
	off = g_strsize;
	memcpy(g_strtab + off, s, len);
	g_strsize += len;
	return off;
}

/* open-addressing set of symbol names already defined */
#define SEEN_SIZE (1 << 19)
static char *g_seen[SEEN_SIZE];

static unsigned long hash_name(const char *s)
{
	unsigned long h = 5381;
	while (*s)
		h = h * 33 + (unsigned char)*s++;
	return h;
}

static int seen(const char *name)
{
	unsigned long i = hash_name(name) & (SEEN_SIZE - 1);
	while (g_seen[i]) {
		if (strcmp(g_seen[i], name) == 0)
			return 1;
		i = (i + 1) & (SEEN_SIZE - 1);
	}
	return 0;
}

static void remember(const char *name)
{
	unsigned long i = hash_name(name) & (SEEN_SIZE - 1);
	while (g_seen[i])
		i = (i + 1) & (SEEN_SIZE - 1);
	g_seen[i] = _strdup(name);
}

/* open-addressing set of the names the linked objects define (-own) */
#define OWN_SIZE (1 << 21)
static char *g_own[OWN_SIZE];
static long g_nown, g_skipped;

static int own(const char *name, int add)
{
	unsigned long i = hash_name(name) & (OWN_SIZE - 1);
	while (g_own[i]) {
		if (strcmp(g_own[i], name) == 0)
			return 1;
		i = (i + 1) & (OWN_SIZE - 1);
	}
	if (add) {
		if (++g_nown > OWN_SIZE / 4 * 3) {
			fprintf(stderr, "mksyms: too many names\n");
			exit(1);
		}
		g_own[i] = _strdup(name);
	}
	return 0;
}

static void read_object(const char *path)
{
	IMAGE_FILE_HEADER *fh;
	IMAGE_SYMBOL *sym;
	char *d, *strtab, shortname[9];
	long size;
	DWORD i;
	FILE *f = fopen(path, "rb");

	if (!f) {
		fprintf(stderr, "mksyms: cannot open %s\n", path);
		exit(1);
	}
	fseek(f, 0, SEEK_END);
	size = ftell(f);
	fseek(f, 0, SEEK_SET);
	d = (char *)malloc(size + 1);
	if (size < (long)sizeof(*fh) || fread(d, 1, size, f) != (size_t)size) {
		fprintf(stderr, "mksyms: cannot read %s\n", path);
		exit(1);
	}
	fclose(f);
	d[size] = 0;
	fh = (IMAGE_FILE_HEADER *)d;
	if (fh->Machine != IMAGE_FILE_MACHINE_I386 ||
	    fh->PointerToSymbolTable + fh->NumberOfSymbols * IMAGE_SIZEOF_SYMBOL > (DWORD)size) {
		fprintf(stderr, "mksyms: %s is not an object\n", path);
		exit(1);
	}
	sym = (IMAGE_SYMBOL *)(d + fh->PointerToSymbolTable);
	strtab = (char *)(sym + fh->NumberOfSymbols);
	for (i = 0; i < fh->NumberOfSymbols; i += 1 + sym[i].NumberOfAuxSymbols) {
		/* defined, or COMMON (undefined with a size as value) */
		if (sym[i].StorageClass != IMAGE_SYM_CLASS_EXTERNAL || sym[i].SectionNumber < 0 ||
		    (sym[i].SectionNumber == IMAGE_SYM_UNDEFINED && !sym[i].Value))
			continue;
		if (sym[i].N.Name.Short) {
			memcpy(shortname, sym[i].N.ShortName, 8);
			shortname[8] = 0;
			own(shortname, 1);
		} else
			own(strtab + sym[i].N.Name.Long, 1);
	}
	free(d);
}

static void read_objects(const char *pattern)
{
	WIN32_FIND_DATA fd;
	char path[MAX_PATH * 2];
	const char *slash = strrchr(pattern, '\\');
	int dir = slash ? (int)(slash + 1 - pattern) : 0;
	HANDLE h = FindFirstFile(pattern, &fd);

	if (h == INVALID_HANDLE_VALUE)
		return;                 /* (a build without decompiled sources has none) */
	do {
		sprintf(path, "%.*s%s", dir, pattern, fd.cFileName);
		read_object(path);
	} while (FindNextFile(h, &fd));
	FindClose(h);
}

static int read_symbols(const char *path, int n)
{
	FILE *in = fopen(path, "r");
	char line[4096], name[2048], kind[4];
	unsigned long addr;

	if (!in) {
		fprintf(stderr, "mksyms: cannot open %s\n", path);
		exit(1);
	}
	while (fgets(line, sizeof(line), in)) {
		char *hash = strchr(line, '#');
		IMAGE_SYMBOL *sym;
		if (hash)
			*hash = 0;
		if (sscanf(line, "%lx %3s %2047s", &addr, kind, name) != 3)
			continue;
		if (!addr && kind[0] == 'D' && own(name, 0)) {
			g_skipped++;
			continue;
		}
		if (kind[0] == 'F')
			addr -= IMAGE_BASE;
		else if (kind[0] == 'X') {
			if (!seen(name))
				remember(name);
			continue;
		} else if (kind[0] != 'D') {
			fprintf(stderr, "mksyms: %s: bad kind '%s' for %s\n", path, kind, name);
			exit(1);
		}
		if (n == MAX_SYMS) {
			fprintf(stderr, "mksyms: too many symbols\n");
			exit(1);
		}
		/* the first file that names a symbol wins: symbols.txt is read first and
		   overrides placeholder values from the library placement */
		if (seen(name))
			continue;
		remember(name);
		sym = &g_syms[n++];
		memset(sym, 0, sizeof(*sym));
		if (strlen(name) <= 8)
			strncpy((char *)sym->N.ShortName, name, 8);
		else
			sym->N.Name.Long = add_string(name);
		sym->Value = addr;
		sym->SectionNumber = IMAGE_SYM_ABSOLUTE;
		sym->Type = kind[0] == 'F' ? 0x20 : 0;
		sym->StorageClass = IMAGE_SYM_CLASS_EXTERNAL;
	}
	fclose(in);
	return n;
}

int main(int argc, char **argv)
{
	FILE *out;
	IMAGE_FILE_HEADER fh;
	int n = 0, arg;

	if (argc < 3) {
		fprintf(stderr, "usage: mksyms syms.obj symbols.txt [more.txt ...]\n");
		return 1;
	}
	g_strcap = 1 << 20;
	g_strtab = (char *)malloc(g_strcap);
	for (arg = 2; arg < argc; arg++) {
		if (strcmp(argv[arg], "-own") == 0 && arg + 1 < argc)
			read_objects(argv[++arg]);
		else
			n = read_symbols(argv[arg], n);
	}

	memset(&fh, 0, sizeof(fh));
	fh.Machine = IMAGE_FILE_MACHINE_I386;
	fh.PointerToSymbolTable = sizeof(fh);
	fh.NumberOfSymbols = n;
	*(DWORD *)g_strtab = g_strsize;

	out = fopen(argv[1], "wb");
	if (!out) {
		fprintf(stderr, "mksyms: cannot write %s\n", argv[1]);
		return 1;
	}
	fwrite(&fh, sizeof(fh), 1, out);
	fwrite(g_syms, IMAGE_SIZEOF_SYMBOL, n, out);
	fwrite(g_strtab, 1, g_strsize, out);
	fclose(out);
	printf("mksyms: %d symbols, %ld placeholders left out\n", n, g_skipped);
	return 0;
}
