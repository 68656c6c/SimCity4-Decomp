// flags: vc6pp
struct H_66F0_008666F0 { int pad[3]; int len; };
struct S_66F0_008666F0 { H_66F0_008666F0 *h; int p4, p8; int *in; int out; short *buf; short *wp; short *rp; };
extern int g_b5089c_008666F0;
#pragma code_seg(".text$008666F0")
void FUN_008666f0_008666F0(S_66F0_008666F0 *s)
{
    H_66F0_008666F0 *h = s->h;
    s->wp++;
    if (s->wp >= s->buf + h->len / g_b5089c_008666F0) s->wp = s->buf;
    *s->wp = (short)s->in[0];
    int n = h->len / g_b5089c_008666F0;
    int d = s->in[1] / g_b5089c_008666F0;
    if (d > n - 1) s->rp = s->wp - (n - 1);
    else s->rp = s->wp - d;
    if (s->rp < s->buf) s->rp += h->len / g_b5089c_008666F0;
    s->out = *s->rp;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
