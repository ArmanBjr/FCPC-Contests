// G - Wiring the Lab
//
// Idea
//   * A wire from (0,h) to (x,y) has length x + |h-y| whichever L shape it uses,
//     so we only need to minimise sum |h_i - y_p(i)|. Without the drawing rules
//     the minimum is the "sorted matching" value; we show it is always reachable.
//   * Use only horizontal-first wires. Process devices in increasing x. If the
//     current device is joined to a remaining supply h with no other remaining
//     supply in [min(h,y), max(h,y)], every later wire (its row is a remaining
//     supply height and runs past this column) misses this wire. So joining to
//     the nearest remaining supply below or above y is always drawable, and a
//     valid matching always exists (the answer is never -1).
//   * Which neighbour keeps the total optimal? Let f(t) = #supplies <= t minus
//     #devices with y <= t, over the remaining items; the optimal cost is the
//     integral of |f|. Joining to the supply below costs nothing extra iff
//     f >= 1 on [h, y), i.e. a = P(<y) - D(<y) >= 1. Otherwise (a <= 0) the
//     supply above satisfies f <= -1 on [y, h'), which is the matching condition.
//   * a is read from prefix sums over all 2n items sorted by height
//     (+1 for a supply, -1 for a device), kept as bytes plus block sums. The nearest remaining supply below /
//     above comes from two "next alive" DSU arrays over the sorted supplies.
//     Sorting is LSD radix sort. Total O(n log n) with small constants.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;

static char ibuf[1 << 25];
static int ilen = 0, ipos = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) return -1; }
    return ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c < '0' || c > '9') c = gc();
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    return v;
}

// Sort keys (value << 20 | index) by value; value < 2^28. Two 14-bit passes.
static void radixByValue(vector<u64>& a) {
    vector<u64> tmp(a.size());
    for (int shift = 20; shift < 48; shift += 14) {
        static unsigned cnt[1 << 14];
        memset(cnt, 0, sizeof(cnt));
        for (u64 k : a) ++cnt[(k >> shift) & 16383];
        unsigned s = 0;
        for (int i = 0; i < (1 << 14); ++i) { unsigned c = cnt[i]; cnt[i] = s; s += c; }
        for (u64 k : a) tmp[cnt[(k >> shift) & 16383]++] = k;
        a.swap(tmp);
    }
}

int main() {
    readInt(); readInt();  // W, H
    int n = readInt();
    vector<int> h(n), x(n), y(n);
    for (int i = 0; i < n; ++i) h[i] = readInt();
    for (int i = 0; i < n; ++i) { x[i] = readInt(); y[i] = readInt(); }
    const u64 M = (1u << 20) - 1;

    // supplies sorted by height
    vector<u64> ks(n);
    for (int i = 0; i < n; ++i) ks[i] = ((u64)h[i] << 20) | (u64)i;
    radixByValue(ks);
    vector<int> sh(n), sid(n);               // sorted heights and supply ids
    for (int i = 0; i < n; ++i) { sh[i] = int(ks[i] >> 20); sid[i] = int(ks[i] & M); }

    // devices sorted by y; merge with supplies to get positions
    vector<u64> kd(n);
    for (int i = 0; i < n; ++i) kd[i] = ((u64)y[i] << 20) | (u64)i;
    radixByValue(kd);
    // Fenwick positions: all 2n items sorted by height (ties: any order is fine,
    // because queries only ask for items strictly below a height).
    // q[d]   = number of supplies with height < y_d
    // fpos[d]= Fenwick slot of device d; blk[d] = number of items with height < y_d
    vector<int> q(n), fpos(n), blk(n);
    vector<int> sslot(n);                     // Fenwick slot of sorted supply i
    {
        int i = 0, j = 0, slot = 0;
        while (i < n || j < n) {
            if (j == n || (i < n && (u64)sh[i] < (kd[j] >> 20))) { sslot[i] = slot++; ++i; }
            else {
                int d = int(kd[j] & M);
                q[d] = i; blk[d] = slot; fpos[d] = slot++; ++j;
            }
        }
        // blk for devices with equal y must be the start of the equal block:
        // supplies with height == y come after the devices (ties go to devices),
        // and earlier devices with the same y precede it, so fix by scanning.
        for (int j2 = 1; j2 < n; ++j2) {
            int d = int(kd[j2] & M), pd = int(kd[j2 - 1] & M);
            if (y[d] == y[pd]) blk[d] = blk[pd];
        }
    }
    // Prefix sums of the +1/-1 values with a two-level structure that stays in
    // cache: one signed byte per slot, plus a Fenwick tree over blocks of 256 slots.
    const int N = 2 * n, B = 256, NB = N / B + 1;
    vector<signed char> val(N, 0);
    vector<int> bf(NB + 1, 0);
    for (int i = 0; i < n; ++i) val[sslot[i]] = 1;
    for (int d = 0; d < n; ++d) val[fpos[d]] = -1;
    for (int i = 0; i < N; ++i) bf[i / B + 1] += val[i];
    for (int i = 1; i <= NB; ++i) { int p = i + (i & -i); if (p <= NB) bf[p] += bf[i]; }
    auto fadd = [&](int i, int v) {
        val[i] = (signed char)(val[i] + v);
        for (int b = i / B + 1; b <= NB; b += b & -b) bf[b] += v;
    };
    auto fpre = [&](int i) {  // sum of slots [0, i)
        int bl = i / B, s = 0;
        for (int b = bl; b > 0; b -= b & -b) s += bf[b];
        const signed char* p = val.data() + (size_t)bl * B;
        for (int k = 0, e = i - bl * B; k < e; ++k) s += p[k];
        return s;
    };

    // "next alive" DSU over sorted supplies: up[i] = first alive index >= i (n = none),
    // dn[i+1] = 1 + last alive index <= i (0 = none).
    vector<int> up(n + 1), dn(n + 1);
    iota(up.begin(), up.end(), 0); iota(dn.begin(), dn.end(), 0);
    auto findUp = [&](int v) { while (up[v] != v) { up[v] = up[up[v]]; v = up[v]; } return v; };
    auto findDn = [&](int v) { while (dn[v] != v) { dn[v] = dn[dn[v]]; v = dn[v]; } return v; };

    // devices in increasing x
    vector<u64> kx(n);
    for (int i = 0; i < n; ++i) kx[i] = ((u64)x[i] << 20) | (u64)i;
    radixByValue(kx);

    struct Dev { int d, y, q, blk, fpos; };
    vector<Dev> dv(n);
    for (int t = 0; t < n; ++t) { int d = int(kx[t] & M); dv[t] = {d, y[d], q[d], blk[d], fpos[d]}; }
    vector<int> ans(n);
    for (int t = 0; t < n; ++t) {
        if (t + 16 < n) {                       // prefetch what iteration t+16 will touch
            const Dev& P = dv[t + 16];
            __builtin_prefetch(&up[P.q]); __builtin_prefetch(&dn[P.q]);
            __builtin_prefetch(&sh[P.q]); __builtin_prefetch(&val[P.blk & ~(B - 1)]);
            __builtin_prefetch(&val[P.fpos]);
        }
        const Dev& D = dv[t];
        int d = D.d, yy = D.y;
        int succ = findUp(D.q);              // first alive supply with height >= y
        int pick;
        if (succ < n && sh[succ] == yy) pick = succ;                 // straight wire
        else if (fpre(D.blk) >= 1) pick = findDn(D.q) - 1;           // nearest below
        else pick = succ;                                              // nearest above
        ans[sid[pick]] = d;
        up[pick] = pick + 1; dn[pick + 1] = pick;                      // remove supply
        fadd(sslot[pick], -1); fadd(D.fpos, +1);                      // remove both items
    }

    string out; out.resize((size_t)n * 8 + 16);
    size_t o = 0; char tmp[12];
    for (int i = 0; i < n; ++i) {
        int v = ans[i] + 1, l = 0;
        while (v) { tmp[l++] = char('0' + v % 10); v /= 10; }
        while (l) out[o++] = tmp[--l];
        out[o++] = (i + 1 < n ? ' ' : '\n');
    }
    fwrite(out.data(), 1, o, stdout);
}
