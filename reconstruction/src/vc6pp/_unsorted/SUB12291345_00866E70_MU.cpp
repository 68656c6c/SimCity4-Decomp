// flags: vc6pp
struct Conn_00866E70 { unsigned short node; unsigned short port; };
struct Port { Conn_00866E70 *conns; short count; };
struct NodeDesc_00866E70 { int pad_0x00; unsigned char type; unsigned char nInputs; unsigned char nPorts; char pad_0x07; Port *ports; };
struct Link_00866E70 { int value; int *target; };
struct Node_00866E70 {
    NodeDesc_00866E70 *desc;
    signed char inputs_seen;
    unsigned char ready;
    unsigned short nLinks;
    Link_00866E70 *links;
    int *inputs;
};
struct OffsetTable_00866E70 { int pad_0x00[2]; int *offsets; };
struct Graph_00866E70 { int pad_0x00; short count; short pad_0x06; int pad_0x08[2]; OffsetTable_00866E70 *table; };
struct GraphInst_00866E70 { int pad_0x00[2]; char *base; int nRoots; Node_00866E70 **roots; Link_00866E70 *links; Node_00866E70 *output; };
struct NodeType_00866E70 { char pad_0x00[5]; unsigned char size; short kind; };
extern "C" {
extern NodeType_00866E70 DAT_00b106d0_00866E70[];
void *__cdecl FUN_00868a60_00866E70(int size);
int __cdecl FUN_00865d60_00866E70(Node_00866E70 *node, int port);
int __cdecl FUN_00866e20_00866E70(Node_00866E70 *node, int port);
}
#define NEXT_NODE_00866E70(n, d) ((Node_00866E70 *)((char *)(n) + DAT_00b106d0_00866E70[(d)->type].size))
#pragma code_seg(".text$00866E70")
extern "C" void __cdecl FUN_00866e70_00866E70(Graph_00866E70 *g, GraphInst_00866E70 *inst)
{
    Node_00866E70 *node;
    NodeDesc_00866E70 *d;
    int total;
    int nLinks;
    int i, p, c;
    int done;

    node = (Node_00866E70 *)inst->base;
    inst->nRoots = 0;
    total = 0;
    for (i = 0; i < g->count; i++)
    {
        d = node->desc;
        node->nLinks = 0;
        if (d->type == 0x16)
            node->inputs_seen = 1;
        else
            node->inputs_seen = 0;
        if (d->type == 0x1c)
            inst->output = node;
        if (d->type != 0x14)
        {
            for (p = 0; p < d->nPorts; p++)
                total += d->ports[p].count;
        }
        node->ready = 0;
        node = NEXT_NODE_00866E70(node, d);
    }
    inst->roots = (Node_00866E70 **)FUN_00868a60_00866E70((g->count + total * 2) * 4);
    if (total != 0)
        inst->links = (Link_00866E70 *)(inst->roots + g->count);
    else
        inst->links = 0;

    nLinks = 0;
    node = (Node_00866E70 *)inst->base;
    for (i = 0; i < g->count; i++)
    {
        d = node->desc;
        if (!d->nInputs)
        {
            if (d->type != 0x14)
                inst->roots[inst->nRoots++] = node;
            node->links = inst->links + nLinks;
            for (p = 0; p < d->nPorts; p++)
            {
                for (c = 0; c < d->ports[p].count; c++)
                {
                    Node_00866E70 *dst = (Node_00866E70 *)(inst->base + g->table->offsets[d->ports[p].conns[c].node]);
                    dst->inputs_seen++;
                    if (d->type == 0x14)
                    {
                        dst->inputs[d->ports[p].conns[c].port] = FUN_00865d60_00866E70(node, p);
                    }
                    else
                    {
                        nLinks++;
                        node->links[node->nLinks].target = &dst->inputs[d->ports[p].conns[c].port];
                        node->links[node->nLinks].value = FUN_00866e20_00866E70(node, p);
                        node->nLinks++;
                    }
                }
            }
            node->ready = 1;
        }
        node = NEXT_NODE_00866E70(node, d);
    }

    do
    {
        done = 1;
        node = (Node_00866E70 *)inst->base;
        for (i = 0; i < g->count; i++)
        {
            d = node->desc;
            if (d->nInputs > 0 && node->inputs_seen >= d->nInputs && !node->ready && d->type != 0x1c)
            {
                done = 0;
                inst->roots[inst->nRoots++] = node;
                node->links = inst->links + nLinks;
                for (p = 0; p < d->nPorts; p++)
                {
                    for (c = 0; c < d->ports[p].count; c++)
                    {
                        Conn_00866E70 *cn = &d->ports[p].conns[c];
                        Node_00866E70 *dst = (Node_00866E70 *)(inst->base + g->table->offsets[cn->node]);
                        nLinks++;
                        node->links[node->nLinks].target = &dst->inputs[cn->port];
                        node->links[node->nLinks].value = FUN_00866e20_00866E70(node, p);
                        node->nLinks++;
                        dst->inputs_seen++;
                        node->ready = 1;
                    }
                }
                node->ready = 1;
            }
            node = NEXT_NODE_00866E70(node, d);
        }
    } while (!done);
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
