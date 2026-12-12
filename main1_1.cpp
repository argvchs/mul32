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
const int CHX = -3, CHY = 2;
const int CVX = -3, CVY = 4;
const int NX = 0, NY = 4;
const float LATENCY = 100;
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
    adde(hl, HX, HY, hm, el);
    addcolored(hm, HX + 1, HY, "00ff00ff");
    adde(hr, HX + 2, HY, hm, er);
    movx(hm, 1, rd);
    movx(hm, 0, ru);

    str hl2 = alloc(), hr2 = alloc();
    str el2 = alloc(), er2 = alloc();
    adde(hl2, HX, HY, hm, el2);
    adde(hr2, HX + 2, HY, hm, er2);
    movx(combine(hl, hr, hl2, hr2), 1, ld);
    movx(combine(hl, hr, hl2, hr2), 0, lu);

    str ch0 = alloc(), ch1 = alloc(), ch2 = alloc();
    str che0 = alloc(), che1 = alloc();
    add(ch0, CHX, CHY + 1);
    addc(ch1, CHX, CHY, ch0, che0, LATENCY);
    addeb(ch2, CHX, CHY, 1, 2, ch0, che1);
    movy(ch1, 1, ld);
    movy(ch1, 0, lu);
    movy(ch0, -1, rd);
    movy(ch0, 0, ru);
    movx(ch2, 0, che0);
    movx(ch2, 1, che1);

    str vm = alloc();

    str h0 = alloc(), h1nm1 = alloc(), hn = alloc();
    str he0 = alloc(), he1nm1 = alloc(), hen = alloc();
    addeb(h0, X, Y, 1, 2, vm, he0);
    addeb(h1nm1, X + 1, Y, L - 2, 2, vm, he1nm1);
    addeb(hn, X + L - 1, Y, 1, 2, vm, hen);

    scalh1(combine(hl2, hr), he0);
    scalh0(combine(hl, hr2), he0);
    scalh1(combine(hl, hr), he1nm1);
    scalh0(combine(hl2, hr2), he1nm1);
    scalh1(combine(hl, hr2), hen);
    scalh0(combine(hl2, hr), hen);

    scalw1(combine(hl, hr, hl2, hr2), che0);
    scalw0(combine(hl, hr, hl2, hr2), che1);

    addcolored(vm, X, Y, "ff0000ff");
    movrx(vm, -1, el);
    movrx(vm, 1, er);
    movx(vm, L - 1, el2);
    movx(vm, 0, er2);

    str vus = alloc(), vds = alloc();
    movy(vm, 1, ud);
    movy(vm, 0, uu);
    movy(combine(vus, vds), 1, dd);
    movy(combine(vus, vds), 0, du);

    str cv0 = alloc(), cv1 = alloc(), cv2 = alloc();
    str cve0 = alloc(), cve1 = alloc();
    add(cv0, CVX, CVY + 1);
    addc(cv1, CVX, CVY, cv0, cve0, LATENCY);
    addeb(cv2, CVX, CVY, 1, 2, cv0, cve1);
    movy(cv1, 1, ud);
    movy(cv1, 0, uu);
    movy(cv0, -1, dd);
    movy(cv0, 0, du);
    movx(cv2, 0, cve0);
    movx(cv2, 1, cve1);

    for (int i = 0; i < L; i++) {
        if (!((i + 1) % (W + 1))) continue;

        str vui = alloc(), vdi = alloc();
        str eui = alloc(), edi = alloc();
        adde(combine(vus, vui), X + i, Y + 1, vm, eui);
        adde(combine(vds, vdi), X + i, Y - 1, vm, edi);

        str di = alloc();
        add(di, DX + i, DY);
        movry(di, 1, eui);
        movry(di, -1, edi);

        str d0 = alloc(), d18 = alloc(), d9 = alloc();
        str e0 = alloc(), e18 = alloc(), e9 = alloc();
        adde(d0, DX + i, DY, di, e0);
        addeb(d18, DX + i, DY + 1, 1, 8, di, e18);
        adde(d9, DX + i, DY + 9, di, e9);

        str vui2 = alloc(), vdi2 = alloc();
        str eui2 = alloc(), edi2 = alloc();
        adde(combine(vus, vui2), X + i, Y + 1, vm, eui2);
        adde(combine(vds, vdi2), X + i, Y - 1, vm, edi2);

        movy(di, 0, eui2);
        movy(di, 9, edi2);

        scalh1(combine(vui, vdi2), e0);
        scalh0(combine(vui2, vdi), e0);
        scalh1(combine(vui, vdi), e18);
        scalh0(combine(vui2, vdi2), e18);
        scalh1(combine(vui2, vdi), e9);
        scalh0(combine(vui, vdi2), e9);

        addany({
            .decoration_image = "numbers.png",
            .tag = di,
            .position_x = float(DX + i),
            .position_y = NY - 4.5,
            .masking_type = masking_type::visible_inside_mask,
        });
    }

    scalw1(combine(vus, vds), cve0);
    scalw0(combine(vus, vds), cve1);

    addany({
        .decoration_image = "1.png",
        .position_x = NX + float(L - 1) / 2,
        .position_y = NY,
        .scale_x = L * 150 - 50,
        .masking_type = masking_type::mask,
    });
}
} // namespace userinput
int main() {
    userinput::build();
    inject("level.adofai", "level_output_1_1.adofai", actions, decorations);
}