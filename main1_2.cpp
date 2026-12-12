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
int main() {
    userinput::build();
    inject("level.adofai", "level_output_1_2.adofai", actions, decorations);
}