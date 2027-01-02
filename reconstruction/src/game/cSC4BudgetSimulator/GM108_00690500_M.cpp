struct G108N_00690500 { G108N_00690500 *next; char unknown_0x04[0x2c]; long long amt; };
struct G108C_00690500 {
    char unknown_0x00[0x780];
    G108N_00690500 *head;
    long long GetTotalMonthlyBondPayments();
};
#pragma code_seg(".text$00690500")
long long G108C_00690500::GetTotalMonthlyBondPayments()
{
    long long t = 0;
    G108N_00690500 *h = head;
    for (G108N_00690500 *n = h->next; n != h; n = n->next) t += n->amt;
    return t;
}
#pragma code_seg()
