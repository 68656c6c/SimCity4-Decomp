// flags: vc6pp
struct Conn_00867200 { unsigned short node; unsigned short port; };
struct Port { Conn_00867200 *conns; short count; };
struct NodeDesc_00867200 { int pad_0x00; unsigned char type; unsigned char external; unsigned char nPorts; char pad_0x07; Port *ports; };
struct Link_00867200 { int value; int *target; };
struct Node_00867200 {
    NodeDesc_00867200 *desc;
    unsigned char external;
    unsigned char ready;
    unsigned short nLinks;
    Link_00867200 *links;
    int *inputs;
};
struct OffsetTable_00867200 { int pad_0x00[2]; int *offsets; };
struct Graph { int pad_0x00; short count; short pad_0x06; int pad_0x08[2]; OffsetTable_00867200 *table; int nLinks; int nRoots; };
struct GraphInst { int pad_0x00[2]; char *base; int nRoots; Node_00867200 **roots; Link_00867200 *links; char *end; };
struct NodeType_00867200 { char pad_0x00[5]; unsigned char size; short kind; };
extern "C" {
extern NodeType_00867200 DAT_00b106d0_00867200[];
void *__cdecl FUN_00868a60_00867200(int size);
int __cdecl FUN_00865d60_00867200(Node_00867200 *node, int port);
int __cdecl FUN_00866e20_00867200(Node_00867200 *node, int port);
}
#pragma code_seg(".text$00867200")
extern "C" void __cdecl FUN_00867200(Graph *g, GraphInst *inst)
{
    int p, c;
    Node_00867200 **roots;
    int nLinks;
    Node_00867200 *node;
    int i;
    inst->nRoots = g->nRoots;
    inst->roots = (Node_00867200 **)FUN_00868a60_00867200((g->nRoots + g->nLinks * 2) * 4);
    roots = inst->roots;
    if (g->nLinks != 0)
        inst->links = (Link_00867200 *)(inst->roots + g->nRoots);
    else
        inst->links = 0;
    node = (Node_00867200 *)inst->base;
    nLinks = 0;
    inst->end = (char *)node + g->table->offsets[g->count - 1];
    for (i = 0; i < g->count; i++)
    {
        NodeDesc_00867200 *d = node->desc;
        node->nLinks = 0;
        if (!d->external)
        {
            if (d->type != 0x14)
                *roots++ = node;
            node->links = inst->links + nLinks;
            for (p = 0; p < d->nPorts; p++)
            {
                Port *port = &d->ports[p];
                for (c = 0; c < port->count; c++)
                {
                    Conn_00867200 *cn = &port->conns[c];
                    Node_00867200 *dst = (Node_00867200 *)(inst->base + g->table->offsets[cn->node]);
                    if (d->type == 0x14)
                    {
                        dst->inputs[cn->port] = FUN_00865d60_00867200(node, p);
                    }
                    else
                    {
                        nLinks++;
                        node->links[node->nLinks].target = &dst->inputs[cn->port];
                        node->links[node->nLinks].value = FUN_00866e20_00867200(node, p);
                        node->nLinks++;
                    }
                }
            }
        }
        else
        {
            *roots++ = node;
            node->links = inst->links + nLinks;
            for (p = 0; p < d->nPorts; p++)
            {
                Port *port = &d->ports[p];
                for (c = 0; c < port->count; c++)
                {
                    nLinks++;
                    node->links[node->nLinks].target =
                        &((Node_00867200 *)(inst->base + g->table->offsets[port->conns[c].node]))->inputs[port->conns[c].port];
                    node->links[node->nLinks].value = FUN_00866e20_00867200(node, p);
                    node->nLinks++;
                }
            }
        }
        node->ready = 1;
        node->external = d->external;
        node = (Node_00867200 *)((char *)node + DAT_00b106d0_00867200[d->type].size);
    }
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
