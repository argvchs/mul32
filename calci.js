// let l = 0n,
//     r = 13n,
//     c = 0n,
//     k = 4n,
//     e = 1n;
// let sum = c;
// for (let i = 0n; i < 10n; i++) {
//     let mx = 0n;
//     for (let j = 0n; j < 10n; j++) {
//         let v = (10n ** i * j) & ((1n << 32n) - 1n) & ((1n << r) - (1n << l));
//         if (v > mx) mx = v;
//     }
//     sum += mx;
// }
// let carry = sum >> r;
// console.log("carry", carry);

// let Q = (r - l - e) / (k - 1n),
//     R = (r - l - e) % (k - 1n);
// let extra = (sum >> (r - e)) + 1n;

// console.log(Q, "*", k - 1n - R, "+", Q + 1n, "*", R, "+", extra);

// let cost = extra + (1n << Q) * (k - 1n - R) + (1n << (Q + 1n)) * R;
// console.log("cost", cost);

function fn(_l, _r, _c, _k, _e) {
    let l = BigInt(_l),
        r = BigInt(_r),
        c = BigInt(_c),
        k = BigInt(_k),
        e = BigInt(_e);
    let sum = c;
    for (let i = 0n; i < 10n; i++) {
        let mx = 0n;
        for (let j = 0n; j < 10n; j++) {
            let v = ((10n ** i * j) & ((1n << 32n) - 1n) & ((1n << r) - (1n << l))) >> l;
            if (v > mx) mx = v;
        }
        sum += mx;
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
// let g1 = fn(0, 13, 0, 4, 1);
// let g2 = fn(13, 23, g1.carry, 3, 2);
// let g3 = fn(23, 29, g2.carry, 2, 2);
// let g4 = fn(29, 32, g3.carry, 1, 0);
// console.log({ g1, g2, g3, g4 });
// console.log("cost", g1.cost + g2.cost + g3.cost + g4.cost); // 144n

// let mincost = null,
//     mininfos = [];
// for (let i = 0; i < 32; i++)
//     for (let ei = 0; ei < 4 && ei < i; ei++)
//         for (let j = i; j < 32; j++)
//             for (let ej = 0; ej < 4 && ej < j - i; ej++)
//                 for (let k = j; k < 32; k++)
//                     for (let ek = 0; ek < 4 && ek < k - j; ek++) {
//                         let g1 = fn(0, i, 0, 4, ei);
//                         let g2 = fn(i, j, g1.carry, 3, ej);
//                         let g3 = fn(j, k, g2.carry, 2, ek);
//                         let g4 = fn(k, 32, g3.carry, 1, 0);
//                         let cost = g1.cost + g2.cost + g3.cost + g4.cost;
//                         if (mincost === null || cost < mincost) {
//                             mincost = cost;
//                             mininfos = [{ g1, g2, g3, g4, cost }];
//                         } else if (cost === mincost) mininfos.push({ g1, g2, g3, g4, cost });
//                     }
// console.dir(mininfos, { depth: null });

// let mincost = null,
//     mininfos = [];
// for (let i = 0; i < 32; i++)
//     for (let ei = 0; ei < 20 && ei < i; ei++)
//         for (let j = i; j < 32; j++)
//             for (let ej = 0; ej < 20 && ej < j - i; ej++) {
//                 let g1 = fn(0, i, 0, 4, ei);
//                 let g2 = fn(i, j, g1.carry, 3, ej);
//                 let g3 = fn(j, 32, g2.carry, 2, 0);
//                 let cost = g1.cost + g2.cost + g3.cost;
//                 if (mincost === null || cost < mincost) {
//                     mincost = cost;
//                     mininfos = [{ g1, g2, g3, cost }];
//                 } else if (cost === mincost) mininfos.push({ g1, g2, g3, cost });
//             }
// console.dir(mininfos, { depth: null });

let mininfo = {
    g1: {
        input: { l: 0n, r: 14n, c: 0n, k: 4n, e: 2n },
        sum: 84079n,
        carry: 5n,
        info: "4 * 3 + 5 * 0 + 21",
        cost: 69n,
    },
    g2: {
        input: { l: 14n, r: 24n, c: 5n, k: 3n, e: 2n },
        sum: 3456n,
        carry: 3n,
        info: "4 * 2 + 5 * 0 + 14",
        cost: 46n,
    },
    g3: {
        input: { l: 24n, r: 29n, c: 3n, k: 2n, e: 2n },
        sum: 65n,
        carry: 2n,
        info: "3 * 1 + 4 * 0 + 9",
        cost: 17n,
    },
    g4: {
        input: { l: 29n, r: 32n, c: 2n, k: 1n, e: 0n },
        sum: 10n,
        carry: 1n,
        info: "11",
        cost: 11n,
    },
    cost: 143n,
};
console.dir(mininfo, { depth: null });

/*
----------1111
01234567890123
|    |   |  |
.EXXX.EXX.EX.E

*/
