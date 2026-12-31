// flags: vc6pp
struct Source_0086BF90 {
    int (__cdecl *render)(Source_0086BF90 *source, int count, void *workBuffer, float *buffer, int flags);
};
// Effects are arrays: 0086BF50 indexes the kind and the channel's target level by a run-time effect number. The count of one
// follows from the layout: one float each at 0x28 of a channel and at 0x160 of the mixer, with other fields right behind.
// Written without the loop over the channel's effects the code differs.
enum { kEffects_0086BF90 = 1 };
struct Channel_0086BF90 {
    char state;                     // 0x00  2: playing
    char changed;                   // 0x01  levels changed: ramp them
    char pad_0x02[0x12];
    float targetLevel[4];           // 0x14
    float effectLevel;              // 0x24
    float targetEffectLevel[kEffects_0086BF90];  // 0x28
    float lastSample;               // 0x2c
    Source_0086BF90 *processors;             // 0x30
    char pad_0x34[0x1c];
};
struct Mixer_0086BF90 {                      // 0xB52884
    unsigned char channelCount;     // 0x000
    unsigned char busCount;         // 0x001
    char pad_0x002[9];
    char effect[kEffects_0086BF90];          // 0x00b  kind of the active effect, 0: none
    char pad_0x00c[4];
    void (__cdecl *runEffect)(int count); // 0x010
    char pad_0x014[0x110];
    void *workBuffer;               // 0x124
    float *input;                   // 0x128
    char pad_0x12c[0x10];
    float *bus[4];                  // 0x13c
    char pad_0x14c[4];
    float residual[4];              // 0x150
    float effectResidual[kEffects_0086BF90];  // 0x160
    Source_0086BF90 *output[4];              // 0x164  converts a bus to 16 bit
    Source_0086BF90 *filter[4];              // 0x174
    char pad_0x184[0x70];
    Channel_0086BF90 *channels;              // 0x1f4
    void (__cdecl *mix)(int count, float level, float *in, float *out); // 0x1f8
};
extern Mixer_0086BF90 DAT_00b52884_0086BF90;
extern float DAT_00b53020_0086BF90[kEffects_0086BF90][256];   // effect input buffer
extern int DAT_00b53c20_0086BF90;            // buffers since the last effect input
void __cdecl FUN_0086b520_0086BF90(float *residual, float *buffer);
void __cdecl FUN_008688b0_0086BF90(void *data, int bytes);
int __cdecl FUN_0086b850_0086BF90(Channel_0086BF90 *channel);
void __cdecl FUN_0086be70_0086BF90(int channel);
#pragma code_seg(".text$0086BF90")
// Mixes one slice of all playing channels into the buses, runs the effect and converts every bus to its output.
void FUN_0086bf90_0086BF90(short **outputs, int count)
{
    int i, bus, effect;
    for (effect = 0; effect < kEffects_0086BF90; effect++) {
        if (DAT_00b52884_0086BF90.effect[effect] && DAT_00b52884_0086BF90.effectResidual[effect] != 0.0f)
            FUN_0086b520_0086BF90(&DAT_00b52884_0086BF90.effectResidual[effect], DAT_00b53020_0086BF90[effect]);
    }
    for (bus = 0; bus < DAT_00b52884_0086BF90.busCount; bus++) {
        FUN_008688b0_0086BF90(DAT_00b52884_0086BF90.bus[bus], count * 4);
        if (DAT_00b52884_0086BF90.residual[bus] != 0.0f)
            FUN_0086b520_0086BF90(&DAT_00b52884_0086BF90.residual[bus], DAT_00b52884_0086BF90.bus[bus]);
    }
    for (i = 0; i < DAT_00b52884_0086BF90.channelCount; i++) {
        Channel_0086BF90 *channel = &DAT_00b52884_0086BF90.channels[i];
        if (channel->state == 2) {
            int start, wanted;
            if (channel->changed) {
                start = FUN_0086b850_0086BF90(channel);
                wanted = count - start;
                channel->changed = 0;
            } else {
                start = 0;
                wanted = count;
            }
            if (wanted) {
                int rendered = channel->processors->render(channel->processors, wanted, DAT_00b52884_0086BF90.workBuffer, DAT_00b52884_0086BF90.input, 0);
                if (rendered < 0) {
                    FUN_0086be70_0086BF90(i);
                } else if (rendered) {
                    channel->lastSample = DAT_00b52884_0086BF90.input[rendered - 1];
                    for (bus = 0; bus < DAT_00b52884_0086BF90.busCount; bus++) {
                        if (channel->targetLevel[bus] != 0.0f)
                            DAT_00b52884_0086BF90.mix(rendered, channel->targetLevel[bus], DAT_00b52884_0086BF90.input, DAT_00b52884_0086BF90.bus[bus] + start);
                    }
                    for (effect = 0; effect < kEffects_0086BF90; effect++) {
                        if (DAT_00b52884_0086BF90.effect[effect] && channel->targetEffectLevel[effect] != 0.0f) {
                            DAT_00b52884_0086BF90.mix(rendered, channel->targetEffectLevel[effect], DAT_00b52884_0086BF90.input, DAT_00b53020_0086BF90[effect] + start);
                            DAT_00b53c20_0086BF90 = 0;
                        }
                    }
                }
            }
        }
    }
    if (DAT_00b52884_0086BF90.runEffect)
        DAT_00b52884_0086BF90.runEffect(count);
    for (bus = 0; bus < DAT_00b52884_0086BF90.busCount; bus++) {
        if (DAT_00b52884_0086BF90.filter[bus]) {
            DAT_00b52884_0086BF90.filter[bus]->render(DAT_00b52884_0086BF90.filter[bus], count, DAT_00b52884_0086BF90.bus[bus], (float *)DAT_00b52884_0086BF90.workBuffer, 0);
            DAT_00b52884_0086BF90.output[bus]->render(DAT_00b52884_0086BF90.output[bus], count, DAT_00b52884_0086BF90.workBuffer, (float *)outputs[bus], 0);
        } else {
            DAT_00b52884_0086BF90.output[bus]->render(DAT_00b52884_0086BF90.output[bus], count, DAT_00b52884_0086BF90.bus[bus], (float *)outputs[bus], 0);
        }
    }
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
