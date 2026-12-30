// flags: vc6pp
struct QueueEntry
{
    int f00;
    int length : 31;            // 0x04
    int last : 1;
    int buffers[4];             // 0x08  one per channel
};
struct PacketPlayer
{
    int handle;                 // 0x00
    int f04;
    // volatile: the original reads these seven again after its own stores, or loads, changes and stores them in separate instructions.
    volatile short pos[4];               // 0x08  read index per channel; read again for the test against size
    volatile short count[4];             // 0x10  entries left per channel; read again after the decrement
    volatile short size;                 // 0x18  read again for each test
    volatile signed char releaseChannel; // 0x1a  the channel that releases entries; read again for each test
    char flag;                           // 0x1b
    volatile short release;              // 0x1c  next entry to release; read again after the increment
    short f1e;
    volatile int queuedSamples;          // 0x20  loaded, changed and stored; loaded on its own at 0x0086E390
    volatile int pendingSamples;         // 0x24  handed out, not yet released; the same
    int f28;
    int notifyRelease;          // 0x2c
    int notifySamples;          // 0x30
    char pad_0x34[0x4c - 0x34];
    QueueEntry entries[1];      // 0x4c
};
struct SndEvent { short type; short player; int value; };    // type 0: samples released, 1: buffer released
struct SndEventQueue { int count; SndEvent events[96]; };
extern unsigned char DAT_00b50a78;      // sound layer is running
extern SndEventQueue DAT_00b52a98;
extern PacketPlayer *DAT_00b52d9c[];
__forceinline void ReleaseEntry(PacketPlayer *queue, int id)
{
    QueueEntry *entry = &queue->entries[queue->release];
    if (queue->notifyRelease != 0)
    {
        SndEvent *event = &DAT_00b52a98.events[DAT_00b52a98.count];
        event->type = 1;
        event->player = static_cast<short>(id);
        event->value = entry->buffers[0];
        DAT_00b52a98.count++;
    }
    queue->release++;
    if (queue->release >= queue->size)
        queue->release = 0;
}
#pragma code_seg(".text$0086E390")
// Returns how many samples a packet player still holds, or -10 when the sound layer is off.
int __cdecl G44Sum(int player)
{
    if (!DAT_00b50a78)
        return -10;
    return DAT_00b52d9c[player]->pendingSamples + DAT_00b52d9c[player]->queuedSamples;
}
#pragma code_seg(".text$0086E430")
// Returns the channel's next block, or 0 when its queue is empty (-1 for an entry without a buffer).
int FUN_0086e430(int id, int channel, int *length, int *last)
{
    PacketPlayer *queue = DAT_00b52d9c[id];
    if (queue->count[channel] == 0)
    {
        if (channel == queue->releaseChannel && queue->flag == 0 && queue->pos[channel] != queue->release)
            ReleaseEntry(queue, id);
        return 0;
    }
    QueueEntry *entry = &queue->entries[queue->pos[channel]];
    *length = entry->length;
    *last = entry->last;
    if (channel == queue->releaseChannel)
    {
        if (queue->pos[channel] != queue->release)
            ReleaseEntry(queue, id);
        queue->queuedSamples -= entry->length;
        queue->pendingSamples += entry->length;
    }
    queue->pos[channel]++;
    if (queue->pos[channel] >= queue->size)
        queue->pos[channel] = 0;
    queue->count[channel]--;
    if (queue->count[channel] == 0 && channel == queue->releaseChannel)
        queue->flag = 0;
    int buffer = entry->buffers[channel];
    if (buffer == 0)
        buffer = -1;
    return buffer;
}
#pragma code_seg(".text$0086E5D0")
// Takes the amount off the samples a packet player has handed out and queues an event if it wants to be told.
void G127_F_0086E5D0(int playerIndex, int channel, int amount)
{
    PacketPlayer *player = DAT_00b52d9c[playerIndex];
    if (channel == player->releaseChannel) {
        player->pendingSamples -= amount;
        if (player->notifySamples) {
            SndEvent *event = &DAT_00b52a98.events[DAT_00b52a98.count];
            event->type = 0;
            event->player = playerIndex;
            event->value = amount;
            DAT_00b52a98.count++;
        }
    }
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 0086E390, 0086E430, 0086E5D0
