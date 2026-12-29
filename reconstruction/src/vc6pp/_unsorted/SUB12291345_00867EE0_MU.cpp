// flags: vc6pp
typedef void (__cdecl *StageFn)(void *, int);
typedef void (__cdecl *StageFn3)(void *, int, int);
struct SndVoice_00867EE0 {
    char pad_0x00[0x10];
    int sampleCount;
    char pad_0x14[4];
    unsigned short azimuth;
    char pad_0x1a[2];
    short rate;
    unsigned char codec;
    unsigned char channels;
    unsigned short flags;
    char pad_0x22[0x26];
    short chanAzimuth[4];
    char pad_0x50[6];
    short effectSend;
    char pad_0x58[6];
    unsigned short ratio;
    char pad_0x60[0x1e];
    unsigned short playback;
};
struct DriverEntry_00867EE0 {
    char pad_0x00[0x1c];
    char stage[0x18];
    unsigned short f34;
    char pad_0x36[0x2e];
    char stream[0x48];
    void *ac, *b0, *b4, *b8, *bc, *c0, *c4, *c8, *cc, *d0;
    void *list;
    StageFn d8;
    StageFn dc;
    StageFn e0;
    StageFn e4;
    StageFn3 e8;
    StageFn ec;
    StageFn f0;
    StageFn f4;
    StageFn f8;
    StageFn fc;
    StageFn f100;
};
struct StreamParams_00867EE0 {
    short rate;
    short index;
    unsigned char codec;
    unsigned char channels;
    short pad_0x06;
    int loopStart;
    int loopEnd;
    int sampleCount;
    int in;
    int readerData;
};
struct DSound_00867EE0;
struct DSBuffer_00867EE0;
struct StreamOpen_00867EE0 {
    DSound_00867EE0 *ds;
    DSBuffer_00867EE0 *source;
    short rate;
    unsigned char looping;
    unsigned char wantEax;
};
struct MixParams_00867EE0 {
    short rate;
    short index;
    unsigned char channels;
    unsigned char codec;
    short pad_0x06;
    int pad_0x08;
    int loopStart;
    int loopEnd;
    int sampleCount;
    int in[6];
    int extra;
    int readerData[6];
    short azimuth[6];
};
union StageParams_00867EE0 {
    StreamParams_00867EE0 s;
    StreamOpen_00867EE0 d;
    MixParams_00867EE0 m;
};
struct SoundSlot_00867EE0 { void *data; DSBuffer_00867EE0 *buffer; char pad_0x08[0x10]; };
struct SoundInfo_00867EE0 { int pad_0x00; int slot; };
extern "C" {
extern char *DAT_00b50900_00867EE0;
extern char *DAT_00b50ae4_00867EE0;
extern DSound_00867EE0 *DAT_00b50fe0_00867EE0;
extern unsigned char DAT_00b50ff9_00867EE0;
extern SoundSlot_00867EE0 DAT_00b51038_00867EE0[];
SoundInfo_00867EE0 *__cdecl FUN_0086ab60_00867EE0(int id);
void __cdecl FUN_0086d4b0_00867EE0(void *stream, StreamParams_00867EE0 *p);
int __cdecl FUN_0086cb80_00867EE0(void *stage, StreamOpen_00867EE0 *p);
void __cdecl FUN_0086d5a0_00867EE0(void *stream);
void __cdecl FUN_0086cff0_00867EE0(void *stage, MixParams_00867EE0 *p);
void __cdecl FUN_00867b50_00867EE0(int index);
void __cdecl FUN_0086d140_00867EE0(void *list, void *stage);
int __cdecl FUN_0086cd00_00867EE0(void *stage);
int __cdecl FUN_0086d0d0_00867EE0(void *stage);
void __cdecl FUN_0086ceb0_00867EE0(void *, int);
void __cdecl FUN_0086cdd0_00867EE0(void *, int, int);
void __cdecl FUN_0086cf30_00867EE0(void *, int);
void __cdecl FUN_0086cf90_00867EE0(void *, int);
void __cdecl FUN_0086cef0_00867EE0(void *, int);
void __cdecl FUN_0086cfd0_00867EE0(void *, int);
void __cdecl FUN_0086d100_00867EE0(void *, int);
void __cdecl FUN_0086ce40_00867EE0(void *, int);
void __cdecl FUN_0086d2b0_00867EE0(void *, int);
void __cdecl FUN_0086d3b0_00867EE0(void *, int);
void __cdecl FUN_0086d280_00867EE0(void *, int);
void __cdecl FUN_0086d480_00867EE0(void *, int);
void __cdecl FUN_0086c9e0_00867EE0(void *, int);
void __cdecl FUN_0086c980_00867EE0(void *, int);
void __cdecl FUN_0086c8d0_00867EE0(void *, int, int);
void __cdecl FUN_0086c8a0_00867EE0(void *, int);
void __cdecl FUN_0086ca20_00867EE0(void *, int);
void __cdecl FUN_0086cd90_00867EE0(void *, int);
void __cdecl FUN_0086c940_00867EE0(void *, int);
void __cdecl FUN_0086ca00_00867EE0(void *, int);
}
#pragma code_seg(".text$00867EE0")
extern "C" int __cdecl SNDDRV_play(int index, int loopStart, int loopEnd, int unused4, int unused5, int lowPass, int highPass,
                                    int *in, int extra, int *readerData, int soundId)
{
    int b = loopEnd;
    SndVoice_00867EE0 *d = (SndVoice_00867EE0 *)(DAT_00b50ae4_00867EE0 + index * sizeof(SndVoice_00867EE0));
    DriverEntry_00867EE0 *v = (DriverEntry_00867EE0 *)(DAT_00b50900_00867EE0 + index * sizeof(DriverEntry_00867EE0));
    void *stage = v->stage;
    StageParams_00867EE0 p;
    int i, r;
    v->f100 = 0;
    v->ac = stage;
    v->b0 = stage;
    v->b4 = stage;
    v->b8 = stage;
    v->bc = stage;
    v->c0 = stage;
    v->c4 = stage;
    v->c8 = stage;
    v->cc = stage;
    v->d0 = stage;
    if (d->flags & 0x10)
    {
        if (d->channels > 1)
            return -7;
        if (d->flags & 1)
        {
            if (soundId == 0)
                return -15;
            SoundInfo_00867EE0 *info = FUN_0086ab60_00867EE0(soundId);
            if (info == 0)
                return -9;
            p.d.source = DAT_00b51038_00867EE0[info->slot].buffer;
            v->ec = 0;
            v->f0 = 0;
            v->e0 = 0;
            v->fc = FUN_0086c9e0_00867EE0;
        }
        else
        {
            p.s.index = (short)index;
            p.s.in = *in;
            p.s.readerData = *readerData;
            p.s.codec = d->codec;
            p.s.rate = d->rate;
            p.s.loopStart = loopStart;
            p.s.loopEnd = b;
            p.s.channels = d->channels;
            p.s.sampleCount = d->sampleCount;
            FUN_0086d4b0_00867EE0(v->stream, &p.s);
            v->bc = v->stream;
            v->c0 = v->stream;
            v->c4 = v->stream;
            v->c8 = v->stream;
            v->ec = FUN_0086d2b0_00867EE0;
            v->f0 = FUN_0086d3b0_00867EE0;
            v->e0 = FUN_0086d280_00867EE0;
            v->fc = FUN_0086d480_00867EE0;
            p.d.source = 0;
        }
        p.d.ds = DAT_00b50fe0_00867EE0;
        p.d.rate = d->rate;
        p.d.looping = b > 0;
        p.d.wantEax = DAT_00b50ff9_00867EE0;
        if (!FUN_0086cb80_00867EE0(stage, &p.d))
        {
            if (d->flags & 2)
                FUN_0086d5a0_00867EE0(v->stream);
            return -9;
        }
        v->dc = FUN_0086c980_00867EE0;
        v->e8 = FUN_0086c8d0_00867EE0;
        v->f4 = FUN_0086c8a0_00867EE0;
        v->f8 = FUN_0086ca20_00867EE0;
        v->d8 = FUN_0086cd90_00867EE0;
        v->e4 = FUN_0086c940_00867EE0;
        if (d->flags & 2)
        {
            v->f34 = 0;
            FUN_0086d140_00867EE0(&v->list, stage);
        }
    }
    else if (d->flags & 4)
    {
        p.m.index = (short)index;
        p.m.codec = d->codec;
        p.m.channels = d->channels;
        p.m.rate = d->rate;
        p.m.loopStart = loopStart;
        p.m.loopEnd = b;
        p.m.sampleCount = d->sampleCount;
        v->dc = FUN_0086ceb0_00867EE0;
        v->e8 = FUN_0086cdd0_00867EE0;
        v->ec = FUN_0086cf30_00867EE0;
        v->f0 = FUN_0086cf90_00867EE0;
        v->e0 = FUN_0086cef0_00867EE0;
        v->fc = FUN_0086cfd0_00867EE0;
        v->f4 = 0;
        v->f8 = 0;
        v->d8 = FUN_0086d100_00867EE0;
        v->e4 = FUN_0086ce40_00867EE0;
        p.m.extra = extra;
        for (i = 0; i < d->channels; i++)
        {
            p.m.in[i] = in[i];
            p.m.readerData[i] = readerData[i];
            p.m.azimuth[i] = d->chanAzimuth[i];
        }
        FUN_0086cff0_00867EE0(stage, &p.m);
    }
    v->dc(v->b8, d->playback);
    FUN_00867b50_00867EE0(index);
    v->e8(v->ac, d->azimuth, 0);
    if (v->ec)
        v->ec(v->c0, lowPass);
    if (v->f0)
        v->f0(v->c0, highPass);
    if (v->e0)
        v->e0(v->bc, ((SndVoice_00867EE0 *)(DAT_00b50ae4_00867EE0 + index * sizeof(SndVoice_00867EE0)))->ratio);
    if (v->f4)
        v->f4(v->d0, 100);
    if (d->flags & 0x10)
        r = FUN_0086cd00_00867EE0(stage);
    else
        r = FUN_0086d0d0_00867EE0(stage);
    if (r >= 0)
    {
        v->e4(v->b4, d->effectSend);
        if (d->flags & 1)
            v->f100 = FUN_0086ca00_00867EE0;
        return 0;
    }
    if (d->flags & 2)
        FUN_0086d5a0_00867EE0(v->stream);
    return r;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
