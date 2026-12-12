function fn(_l, _r, _c, _k, _e) {
    let l = BigInt(_l),
        r = BigInt(_r),
        c = BigInt(_c),
        k = BigInt(_k),
        e = BigInt(_e);
    let sum = c;
    for (let i = 0n; i < 32n; i++)
        for (let j = 0n; i + j < 32n; j++)
            if (i + j >= l && i + j < r) {
                sum += 1n << (i + j - l);
            }
    let carry = sum >> (r - l);
    // console.log("carry", carry);

    if (k === 1n) {
        let extra = sum + 1n;
        return {
            input: { l, r, c, k, e },
            sum,
            carry,
            info: `${extra}`,
            cost: extra,
        };
    }

    let Q = (r - l - e) / (k - 1n),
        R = (r - l - e) % (k - 1n);
    let extra = (sum >> (r - l - e)) + 1n;

    let info = `${Q} * ${k - 1n - R} + ${Q + 1n} * ${R} + ${extra}`;
    // console.log(info);

    let cost = extra + (1n << Q) * (k - 1n - R) + (1n << (Q + 1n)) * R;
    // console.log("cost", cost);
    return {
        input: { l, r, c, k, e },
        sum,
        carry,
        info,
        cost,
    };
}

// let mincost = null,
//     mininfos = [];
// for (let i = 0; i < 32; i++)
//     for (let ei = 0; ei < 4 && ei < i; ei++)
//         for (let j = i; j < 32; j++)
//             for (let ej = 0; ej < 4 && ej < j - i; ej++)
//                 for (let k = j; k < 32; k++)
//                     for (let ek = 0; ek < 4 && ek < k - j; ek++) {
//                         let g1 = fn(0, i, 0, 5, ei);
//                         let g2 = fn(i, j, g1.carry, 4, ej);
//                         let g3 = fn(j, k, g2.carry, 3, ek);
//                         let g4 = fn(k, 32, g3.carry, 2, 0);
//                         let cost = g1.cost + g2.cost + g3.cost + g4.cost;
//                         if (mincost === null || cost < mincost) {
//                             mincost = cost;
//                             mininfos = [{ g1, g2, g3, g4, cost }];
//                         } else if (cost === mincost) mininfos.push({ g1, g2, g3, g4, cost });
//                     }
// console.dir(mininfos, { depth: null });

let mincost = null,
    mininfos = [];
for (let i = 0; i < 32; i++)
    for (let ei = 0; ei < 20 && ei < i; ei++)
        for (let j = i; j < 32; j++)
            for (let ej = 0; ej < 20 && ej < j - i; ej++) {
                let g1 = fn(0, i, 0, 5, ei);
                let g2 = fn(i, j, g1.carry, 4, ej);
                let g3 = fn(j, 32, g2.carry, 3, 0);
                let cost = g1.cost + g2.cost + g3.cost;
                if (mincost === null || cost < mincost) {
                    mincost = cost;
                    mininfos = [{ g1, g2, g3, cost }];
                } else if (cost === mincost) mininfos.push({ g1, g2, g3, cost });
            }
console.dir(mininfos, { depth: null });
