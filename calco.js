function fnbin2dec(_l, _r, _c, _e, _ind) {
    let l = BigInt(_l),
        r = BigInt(_r),
        c = BigInt(_c),
        e = BigInt(_e);
    let sum = c;
    let ind = _ind.map((i) => i.map(BigInt));
    for (let i of ind) {
        let arr = [0n];
        for (let j of i) arr = arr.map((x) => [x, x + (1n << j)]).flat();
        arr = arr.map((x) => (x / 10n ** l) % 10n ** (r - l));
        sum += arr.reduce((x, y) => (x < y ? y : x));
    }
    let carry = sum / 10n ** (r - l);
    if (carry === 0n) {
        let info = `${r - l} * 10`;
        let cost = (r - l) * 10n;
        let delay = r - l;
        return {
            input: { l, r, c, e },
            sum,
            carry,
            info,
            cost,
            delay,
        };
    }
    let extra = sum / 10n ** (r - l - e) + 1n;
    let info = `${r - l - e} * 10 + ${extra}`;
    let cost = (r - l - e) * 10n + extra;
    let delay = r - l + 1n;
    return {
        input: { l, r, c, e },
        sum,
        carry,
        info,
        cost,
        delay,
    };
}

function max(...args) {
    let x = null;
    for (let i of args) if (x === null || i > x) x = i;
    return x;
}

let minv = null,
    mininfos = [];
function getind(k) {
    let a = [];
    for (let i = 0; i < 32; i += k) {
        let b = [];
        for (let j = i; j < i + k && j < 32; j++) b.push(j);
        a.push(b);
    }
    return a;
}
let ind = getind(1);
console.log(ind);

for (let i = 1; i < 10; i++)
    for (let ei of [0, 1])
        for (let j = i + 1; j < 10; j++)
            for (let ej of [0, 1]) {
                let g1 = fnbin2dec(0, i, 0, ei, ind);
                let g2 = fnbin2dec(i, j, g1.carry, ej, ind);
                let g3 = fnbin2dec(j, 10, g2.carry, 0, ind);
                let cost = g1.cost + g2.cost + g3.cost;
                cost += BigInt(ind.map((i) => 2 ** i.length).reduce((x, y) => x + y));
                let delay = max(g1.delay, g2.delay + 1n, g3.delay + 2n);
                let val = cost * delay ** 1n;
                let info = {
                    g1,
                    g2,
                    g3,
                    cost,
                    delay,
                    val,
                };
                if (minv === null || val < minv) {
                    minv = val;
                    mininfos = [info];
                } else if (minv === val) mininfos.push(info);
            }

console.dir(mininfos, { depth: null });
