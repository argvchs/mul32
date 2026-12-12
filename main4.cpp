#include "api.h"
#include "lib/attributes.h"
#include "lib/file.h"
#include <cstdint>
#include <string>
#include <string_view>
using str = std::string;
using sv = std::string_view;
using u32 = std::uint32_t;
namespace interaction {
const int W = 10, N = 2, L = N * (W + 1) - 1;
const int X = 0, Y = 1;
const int HX = -3, HY = 1;
const int DX = 0, DY = 5;
const int NX = 0, NY = 4;
const int N2X = 0, N2Y = 3;
const float LATENCY = 100;
const str RD = alloc();
str output[W];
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
            .depth = -10,
            .masking_type = masking_type::visible_inside_mask,
        });
    }

    addany({
        .decoration_image = "1.png",
        .position_x = NX + float(L - 1) / 2,
        .position_y = NY,
        .scale_x = L * 150,
        .masking_type = masking_type::mask,
        .use_masking_depth = true,
        .masking_front_depth = -10,
        .masking_back_depth = -10,
    });

    for (int i = 0; i < W; i++) {
        output[i] = alloc();
        addany({
            .decoration_image = "numbers.png",
            .tag = output[i],
            .position_x = float(N2X + W - 1 - i),
            .position_y = N2Y - 4.5,
            .depth = -20,
            .masking_type = masking_type::visible_inside_mask,
        });
    }
    addany({
        .decoration_image = "1.png",
        .position_x = N2X + float(W - 1) / 2,
        .position_y = N2Y,
        .scale_x = W * 150,
        .masking_type = masking_type::mask,
        .use_masking_depth = true,
        .masking_front_depth = -20,
        .masking_back_depth = -20,
    });
}
} // namespace interaction
namespace calculation {
const int CX = 0, CY = 16;
const int W10 = interaction::W, W2 = 32;
const int RX = 0, RY = 17;
const int PX = 0, PY = 28;
const int OX = 0, OY = -3;
const int O1X = 0, O1Y = -4;
const int O2X = 0, O2Y = -5;
const int PMX = 0, PMY = -9;
const int OMX = 0, OMY = -12;
const int OM1X = 0, OM1Y = -13;
const int MMX = PX + 15, MMY = PY;
const int QX = MMX + 16, QY = MMY;
const str RD = interaction::RD;

constexpr int pw10[]{1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000};
void build() {
    str pc = alloc(), cs = alloc();
    str e0 = alloc(), e1 = alloc(), e2 = alloc(), e3 = alloc(), e4 = alloc();
    addcolored(pc, CX, CY, "0000ffff");
    adde(cs, CX, CY, pc, e0);
    movx(pc, 1, e0);
    adde(cs, CX + 1, CY, pc, e1);
    movrx(pc, 1, e1);
    adde(cs, CX + 2, CY, pc, e2);
    movrx(pc, 1, e2);
    adde(cs, CX + 3, CY, pc, e3);
    movrx(pc, 1, e3);
    adde(cs, CX + 4, CY, pc, e4);
    movrx(pc, 1, e4);

    str p0 = alloc(), p1 = alloc(), p2 = alloc(), p3 = alloc();
    str rd = alloc();
    for (int i = W10 - 1; i >= 0; i--) {
        for (int j = 0; j < 10; j++) {
            str e = alloc();
            adde(rd, RX + i, RY + j, RD, e);
            u32 v = (u32)pw10[W10 - 1 - i] * j;
            int v0 = v & ((1 << 14) - 1);
            int v1 = v >> 14 & ((1 << 10) - 1);
            int v2 = v >> 24 & ((1 << 5) - 1);
            int v3 = v >> 29;
            movry(p0, v0, e);
            movry(p1, v1, e);
            movry(p2, v2, e);
            movry(p3, v3, e);
        }
    }
    mov(rd, interaction::DX - RX, interaction::DY - RY, e0);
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

    str e5 = alloc(), e6 = alloc(), e7 = alloc(), e8 = alloc(), e9 = alloc();
    str e10 = alloc(), e11 = alloc(), e12 = alloc();
    adde(cs, CX + 5, CY, pc, e5);
    movrx(pc, 1, e5);
    adde(cs, CX + 6, CY, pc, e6);
    movrx(pc, 1, e6);
    adde(cs, CX + 7, CY, pc, e7);
    movrx(pc, 1, e7);
    adde(cs, CX + 8, CY, pc, e8);
    movrx(pc, 1, e8);
    adde(cs, CX + 9, CY, pc, e9);
    movrx(pc, 1, e9);
    adde(cs, CX + 10, CY, pc, e10);
    movrx(pc, 1, e10);
    adde(cs, CX + 11, CY, pc, e11);
    movrx(pc, 1, e11);
    adde(cs, CX + 12, CY, pc, e12);
    movrx(pc, 1, e12);

    str pms = alloc(), pm1[W2], pm2[W2];
    for (int i = 0; i < W2; i++) pm1[i] = alloc(), pm2[i] = alloc();
    str pmb = alloc();
    addb(pmb, PMX, PMY + 2, W2 * (W2 + 1) / 2, 1);

    str mm0 = alloc();
    str mm1 = alloc();
    str mm2 = alloc();

    for (int i = 0, k = 0; i < W2; i++)
        for (int j = 0; i + j < W2; j++, k++) {
            str e = alloc();
            adde(combine(pms, pm1[i], pm2[j]), PMX + k, PMY, pmb, e);
            if (i + j < 12) movry(mm0, 1 << (i + j), e);
            else if (i + j < 24) movry(mm1, 1 << (i + j - 12), e);
            else movry(mm2, 1 << (i + j - 24), e);
        }

    str o1s = alloc();
    for (int i = 0; i < W2; i++) {
        str e = alloc();
        adde(o1s, O1X + i, O1Y, o[i], e);
        movry(pm1[i], 1, e);
    }
    str o2s = alloc();
    for (int i = 0; i < W2; i++) {
        str e = alloc();
        adde(o2s, O2X + i, O2Y, o[i], e);
        movry(pm2[i], 1, e);
    }

    mov(rd, interaction::DX + W10 + 1 - RX, interaction::DY - RY, e4);
    mov(rd, 0, 0, e5);
    movrx(p0, 1, e5);

    mov(o1s, OX - O1X, OY - O1Y + 1, e5);
    mov(o1s, 0, 0, e6);
    mov(o2s, OX - O2X, OY - O2Y + 1, e9);
    mov(o2s, 0, 0, e10);

    movy(pms, 0, e11);

    add(mm0, MMX, MMY);
    add(mm1, MMX + 6, MMY);
    add(mm2, MMX + 11, MMY);

    movrx(mm0, 1, e11);

    str e13 = alloc(), e14 = alloc(), e15 = alloc(), e16 = alloc(), e17 = alloc();
    adde(cs, CX + 13, CY, pc, e13);
    movrx(pc, 1, e13);
    adde(cs, CX + 14, CY, pc, e14);
    movrx(pc, 1, e14);
    adde(cs, CX + 15, CY, pc, e15);
    movrx(pc, 1, e15);
    adde(cs, CX + 16, CY, pc, e16);
    movrx(pc, 1, e16);
    adde(cs, CX + 17, CY, pc, e17);
    movx(pc, 0, e17);

    str om[W2];
    for (int i = 0; i < W2; i++) add(om[i] = alloc(), OMX + i, OMY);

    for (int i = 0; i < 12; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, MMX + 1, MMY + (i << 12), 1, 1 << 12, mm0, e);
        movr(mm1, 1, i, e);
        movr(mm0, 1, -(i << 12), e);
    }
    for (int i = 0; i < 8; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, MMX + 2, MMY + (i << 9), 1, 1 << 9, mm0, e);
        movr(mm0, 1, -(i << 9), e);
        for (int j = 0; j < 3; j++) movy(om[j + 9], i >> j & 1, e);
    }
    for (int i = 0; i < 8; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, MMX + 3, MMY + (i << 6), 1, 1 << 6, mm0, e);
        movr(mm0, 1, -(i << 6), e);
        for (int j = 0; j < 3; j++) movy(om[j + 6], i >> j & 1, e);
    }
    for (int i = 0; i < 8; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, MMX + 4, MMY + (i << 3), 1, 1 << 3, mm0, e);
        movr(mm0, 1, -(i << 3), e);
        for (int j = 0; j < 3; j++) movy(om[j + 3], i >> j & 1, e);
    }
    for (int i = 0; i < 8; i++) {
        str a = alloc();
        str e = alloc();
        adde(a, MMX + 5, MMY + i, mm0, e);
        movr(mm0, -5, -i, e);
        for (int j = 0; j < 3; j++) movy(om[j], i >> j & 1, e);
    }

    for (int i = 0; i < 24; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, MMX + 7, MMY + (i << 12), 1, 1 << 12, mm1, e);
        movr(mm2, 1, i, e);
        movr(mm1, 1, -(i << 12), e);
    }
    for (int i = 0; i < 16; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, MMX + 8, MMY + (i << 8), 1, 1 << 8, mm1, e);
        movr(mm1, 1, -(i << 8), e);
        for (int j = 0; j < 4; j++) movy(om[j + 12 + 8], i >> j & 1, e);
    }
    for (int i = 0; i < 16; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, MMX + 9, MMY + (i << 4), 1, 1 << 4, mm1, e);
        movr(mm1, 1, -(i << 4), e);
        for (int j = 0; j < 4; j++) movy(om[j + 12 + 4], i >> j & 1, e);
    }
    for (int i = 0; i < 16; i++) {
        str a = alloc();
        str e = alloc();
        adde(a, MMX + 10, MMY + i, mm1, e);
        movr(mm1, -4, -i, e);
        for (int j = 0; j < 4; j++) movy(om[j + 12], i >> j & 1, e);
    }

    for (int i = 0; i < 32; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, MMX + 12, MMY + (i << 8), 1, 1 << 8, mm2, e);
        movr(mm2, 1, -(i << 8), e);
    }
    for (int i = 0; i < 16; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, MMX + 13, MMY + (i << 4), 1, 1 << 4, mm2, e);
        movr(mm2, 1, -(i << 4), e);
        for (int j = 0; j < 4; j++) movy(om[j + 24 + 4], i >> j & 1, e);
    }
    for (int i = 0; i < 16; i++) {
        str a = alloc();
        str e = alloc();
        adde(a, MMX + 14, MMY + i, mm2, e);
        movr(mm2, -3, -i, e);
        for (int j = 0; j < 4; j++) movy(om[j + 24], i >> j & 1, e);
    }

    str q0 = alloc(), q1 = alloc(), q2 = alloc();

    str om1s = alloc();
    for (int i = 0; i < W2; i++) {
        str e = alloc();
        adde(om1s, OM1X + i, OM1Y, om[i], e);
        u32 v = 1u << i;
        int v0 = v % pw10[4];
        int v1 = v / pw10[4] % pw10[3];
        int v2 = v / pw10[7];
        movry(q0, v0, e);
        movry(q1, v1, e);
        movry(q2, v2, e);
    }

    mov(om1s, OMX - OM1X, OMY - OM1Y + 1, e16);
    mov(om1s, 0, 0, e17);

    add(q0, QX, QY);
    add(q1, QX + 6, QY);
    add(q2, QX + 11, QY);

    movrx(q0, 1, e17);

    using interaction::output;

    for (int i = 0; i < 11; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, QX + 1, QY + i * pw10[4], 1, pw10[4], q0, e);
        movr(q1, 1, i, e);
        movr(q0, 1, -i * pw10[4], e);
    }
    for (int i = 0; i < 10; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, QX + 2, QY + i * pw10[3], 1, pw10[3], q0, e);
        movr(q0, 1, -i * pw10[3], e);
        movy(output[3], i, e);
    }
    for (int i = 0; i < 10; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, QX + 3, QY + i * pw10[2], 1, pw10[2], q0, e);
        movr(q0, 1, -i * pw10[2], e);
        movy(output[2], i, e);
    }
    for (int i = 0; i < 10; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, QX + 4, QY + i * pw10[1], 1, pw10[1], q0, e);
        movr(q0, 1, -i * pw10[1], e);
        movy(output[1], i, e);
    }
    for (int i = 0; i < 10; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, QX + 5, QY + i * pw10[0], 1, pw10[0], q0, e);
        movr(q0, -5, -i * pw10[0], e);
        movy(output[0], i, e);
    }

    for (int i = 0; i < 7; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, QX + 7, QY + i * pw10[3], 1, pw10[3], q1, e);
        movr(q2, 1, i, e);
        movr(q1, 1, -i * pw10[3], e);
    }
    for (int i = 0; i < 10; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, QX + 8, QY + i * pw10[2], 1, pw10[2], q1, e);
        movr(q1, 1, -i * pw10[2], e);
        movy(output[6], i, e);
    }
    for (int i = 0; i < 10; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, QX + 9, QY + i * pw10[1], 1, pw10[1], q1, e);
        movr(q1, 1, -i * pw10[1], e);
        movy(output[5], i, e);
    }
    for (int i = 0; i < 10; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, QX + 10, QY + i * pw10[0], 1, pw10[0], q1, e);
        movr(q1, -4, -i * pw10[0], e);
        movy(output[4], i, e);
    }

    for (int i = 0; i < 5; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, QX + 12, QY + i * pw10[2], 1, pw10[2], q2, e);
        movr(q2, 1, -i * pw10[2], e);
        movy(output[9], i, e);
    }
    for (int i = 0; i < 10; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, QX + 13, QY + i * pw10[1], 1, pw10[1], q2, e);
        movr(q2, 1, -i * pw10[1], e);
        movy(output[8], i, e);
    }
    for (int i = 0; i < 10; i++) {
        str a = alloc();
        str e = alloc();
        addeb(a, QX + 14, QY + i * pw10[0], 1, pw10[0], q2, e);
        movr(q2, -3, -i * pw10[0], e);
        movy(output[7], i, e);
    }
}
} // namespace calculation
int main() {
    interaction::build();
    calculation::build();
    inject("level.adofai", "level_output_4.adofai", actions, decorations);
}