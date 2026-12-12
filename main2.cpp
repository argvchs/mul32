#include "api.h"
#include "lib/attributes.h"
#include "lib/file.h"
#include <cstdint>
#include <string>
#include <string_view>
using str = std::string;
using sv = std::string_view;
using u32 = std::uint32_t;
namespace userinput {
const int W = 10, N = 2, L = N * (W + 1) - 1;
const int X = 0, Y = 1;
const int HX = -3, HY = 1;
const int DX = 0, DY = 5;
const int NX = 0, NY = 4;
const float LATENCY = 100;
const str RD = alloc();
void build() {
    str ld = alloc(), lu = alloc();
    str rd = alloc(), ru = alloc();
    str ud = alloc(), uu = alloc();
    str dd = alloc(), du = alloc();
    bind2(target::left, ld, lu);
    bind2(target::right, rd, ru);
    bind2(target::up, ud, uu);
    bind2(target::down, dd, du);

    str hl = alloc(), hm = alloc(), hr = alloc();
    str el = alloc(), er = alloc();
    addc(hl, HX, HY, hm, el, LATENCY);
    addcolored(hm, HX + 1, HY, "00ff00ff");
    addc(hr, HX + 2, HY, hm, er, LATENCY);
    movx(hm, 1, rd);
    movx(hm, 0, ru);

    movx(combine(hl, hr), 1, ld);
    movx(combine(hl, hr), 0, lu);

    str vm = alloc();

    str h0 = alloc(), h1nm1 = alloc(), hn = alloc();
    str he0 = alloc(), he1nm1 = alloc(), hen = alloc();
    addeb(h0, X, Y, 1, 2, vm, he0);
    addeb(h1nm1, X + 1, Y, L - 2, 2, vm, he1nm1);
    addeb(hn, X + L - 1, Y, 1, 2, vm, hen);

    scalh1(hr, he0);
    scalh0(hl, he0);
    scalh1(combine(hl, hr), he1nm1);
    scalh1(hl, hen);
    scalh0(hr, hen);

    addcolored(vm, X, Y, "ff0000ff");
    movrx(vm, -1, el);
    movrx(vm, 1, er);

    str vus = alloc(), vds = alloc();
    movy(vm, 1, ud);
    movy(vm, 0, uu);
    movy(combine(vus, vds), 1, dd);
    movy(combine(vus, vds), 0, du);

    for (int i = 0; i < L; i++) {
        if (!((i + 1) % (W + 1))) continue;

        str vui = alloc(), vdi = alloc();
        str eui = alloc(), edi = alloc();
        addc(combine(vus, vui), X + i, Y + 1, vm, eui, LATENCY);
        addc(combine(vds, vdi), X + i, Y - 1, vm, edi, LATENCY);

        str di = alloc();
        add(combine(di, RD), DX + i, DY);
        movry(di, 1, eui);
        movry(di, -1, edi);

        str d0 = alloc(), d18 = alloc(), d9 = alloc();
        str e0 = alloc(), e18 = alloc(), e9 = alloc();
        adde(d0, DX + i, DY, di, e0);
        addeb(d18, DX + i, DY + 1, 1, 8, di, e18);
        adde(d9, DX + i, DY + 9, di, e9);

        scalh1(vui, e0);
        scalh0(vdi, e0);
        scalh1(combine(vui, vdi), e18);
        scalh1(vdi, e9);
        scalh0(vui, e9);

        addany({
            .decoration_image = "numbers.png",
            .tag = di,
            .position_x = float(DX + i),
            .position_y = NY - 4.5,
            .masking_type = masking_type::visible_inside_mask,
        });
    }

    addany({
        .decoration_image = "1.png",
        .position_x = NX + float(L - 1) / 2,
        .position_y = NY,
        .scale_x = L * 150 - 50,
        .masking_type = masking_type::mask,
    });
}
} // namespace userinput
namespace dec2bin {
const int CX = 0, CY = 16;
const int W10 = userinput::W, W2 = 32;
const int RX = 0, RY = 17;
const int PX = 0, PY = 28;
const int OX = 0, OY = -5;
const int O2X = 0, O2Y = -3;
const str RD = userinput::RD;
void build() {
    str pc = alloc();
    str c0 = alloc(), c1 = alloc(), c2 = alloc(), c3 = alloc(), c4 = alloc();
    str e0 = alloc(), e1 = alloc(), e2 = alloc(), e3 = alloc(), e4 = alloc();
    addcolored(pc, CX, CY, "0000ffff");
    adde(c0, CX, CY, pc, e0);
    movx(pc, 1, e0);
    adde(c1, CX + 1, CY, pc, e1);
    movrx(pc, 1, e1);
    adde(c2, CX + 2, CY, pc, e2);
    movrx(pc, 1, e2);
    adde(c3, CX + 3, CY, pc, e3);
    movrx(pc, 1, e3);
    adde(c4, CX + 4, CY, pc, e4);
    movrx(pc, 1, e4);

    str p0 = alloc(), p1 = alloc(), p2 = alloc(), p3 = alloc();
    str rd = alloc();
    for (int i = W10 - 1, v = 1; i >= 0; i--, v *= 10) {
        for (int j = 0; j < 10; j++) {
            str e = alloc();
            adde(rd, RX + i, RY + j, RD, e);
            u32 vj = (u32)v * j;
            int v0 = vj & ((1 << 14) - 1);
            int v1 = vj >> 14 & ((1 << 10) - 1);
            int v2 = vj >> 24 & ((1 << 5) - 1);
            int v3 = vj >> 29;
            movry(p0, v0, e);
            movry(p1, v1, e);
            movry(p2, v2, e);
            movry(p3, v3, e);
        }
    }
    mov(rd, userinput::DX - RX, userinput::DY - RY, e0);
    mov(rd, 0, 0, e1);

    add(p0, PX, PY);
    add(p1, PX + 5, PY);
    add(p2, PX + 9, PY);
    add(p3, PX + 12, PY);

    movrx(p0, 1, e1);

    str o[W2];
    for (int i = 0; i < W2; i++) add(o[i] = alloc(), OX + i, OY);

    for (int i = 0; i < 21; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, PX + 1, PY + (i << 12), 1, 1 << 12, p0, e);
        movr(p1, 1, i >> 2, e);
        movr(p0, 1, -(i << 12), e);
        for (int j = 0; j < 2; j++) movy(o[j + 12], i >> j & 1, e);
    }
    for (int i = 0; i < 16; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, PX + 2, PY + (i << 8), 1, 1 << 8, p0, e);
        movr(p0, 1, -(i << 8), e);
        for (int j = 0; j < 4; j++) movy(o[j + 8], i >> j & 1, e);
    }
    for (int i = 0; i < 16; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, PX + 3, PY + (i << 4), 1, 1 << 4, p0, e);
        movr(p0, 1, -(i << 4), e);
        for (int j = 0; j < 4; j++) movy(o[j + 4], i >> j & 1, e);
    }
    for (int i = 0; i < 16; i++) {
        str a = alloc();
        str e = alloc();
        adde(a, PX + 4, PY + i, p0, e);
        movr(p0, -4, -i, e);
        for (int j = 0; j < 4; j++) movy(o[j], i >> j & 1, e);
    }

    for (int i = 0; i < 14; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, PX + 6, PY + (i << 8), 1, 1 << 8, p1, e);
        movr(p2, 1, i >> 2, e);
        movr(p1, 1, -(i << 8), e);
        for (int j = 0; j < 2; j++) movy(o[j + 14 + 8], i >> j & 1, e);
    }
    for (int i = 0; i < 16; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, PX + 7, PY + (i << 4), 1, 1 << 4, p1, e);
        movr(p1, 1, -(i << 4), e);
        for (int j = 0; j < 4; j++) movy(o[j + 14 + 4], i >> j & 1, e);
    }
    for (int i = 0; i < 16; i++) {
        str a = alloc();
        str e = alloc();
        adde(a, PX + 8, PY + i, p1, e);
        movr(p1, -3, -i, e);
        for (int j = 0; j < 4; j++) movy(o[j + 14], i >> j & 1, e);
    }

    for (int i = 0; i < 9; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, PX + 10, PY + (i << 3), 1, 1 << 3, p2, e);
        movr(p3, 1, i >> 2, e);
        movr(p2, 1, -(i << 3), e);
        for (int j = 0; j < 2; j++) movy(o[j + 24 + 3], i >> j & 1, e);
    }
    for (int i = 0; i < 8; i++) {
        str a = alloc();
        str e = alloc();
        adde(a, PX + 11, PY + i, p2, e);
        movr(p2, -2, -i, e);
        for (int j = 0; j < 3; j++) movy(o[j + 24], i >> j & 1, e);
    }

    for (int i = 0; i < 11; i++) {
        str a = alloc();
        str e = alloc();
        adde(a, PX + 13, PY + i, p3, e);
        movr(p3, -1, -i, e);
        for (int j = 0; j < 3; j++) movy(o[j + 29], i >> j & 1, e);
    }

    str c5 = alloc(), c6 = alloc(), c7 = alloc();
    str e5 = alloc(), e6 = alloc(), e7 = alloc();
    adde(c5, CX + 5, CY, pc, e5);
    movrx(pc, 1, e5);
    adde(c6, CX + 6, CY, pc, e6);
    movrx(pc, 1, e6);
    adde(c6, CX + 7, CY, pc, e7);
    movrx(pc, 1, e7);
    movx(pc, 0, e7);

    str o2s = alloc();
    for (int i = 0; i < W2; i++) {
        str e = alloc(), o2i = alloc();
        adde(combine(o2s, o2i), O2X + i, O2Y, o[i], e);
        movry(o2i, 1, e);
    }

    mov(o2s, OX - O2X, OY - O2Y + 1, e5);
    movr(o2s, O2X - OX, O2Y - OY - 1, e6);
    mov(rd, userinput::DX + W10 + 1 - RX, userinput::DY - RY, e4);
    mov(rd, 0, 0, e5);
    movrx(p0, 1, e5);
}
} // namespace dec2bin
int main() {
    userinput::build();
    dec2bin::build();
    inject("level.adofai", "level_output_2.adofai", actions, decorations);
}