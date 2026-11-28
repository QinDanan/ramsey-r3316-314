#!/usr/bin/env python3
"""
Standalone verifier for Proposition 4 and Table 1:
Classifies all 45 primes p = 1 (mod 6) with p < 500 for the existence of a
symmetric sum-free bipartition C_0 = (+-Delta_1) U (+-Delta_2) in Z_p.
"""
from ortools.sat.python import cp_model

def is_prime(n):
    return n >= 2 and all(n % d != 0 for d in range(2, int(n**0.5) + 1))

def gauss_LM(p):
    for M in range(1, int((4 * p / 27) ** 0.5) + 2):
        rem = 4 * p - 27 * M * M
        if rem > 0:
            L = int(round(rem ** 0.5))
            if L * L == rem:
                L_signed = L if (L % 3 == 1) else -L
                assert L_signed % 3 == 1 and L_signed ** 2 + 27 * M * M == 4 * p
                return L_signed, M
    raise ValueError(f"Failed Gauss representation for p={p}")

def test_prime(p):
    C0 = sorted(set(pow(x, 3, p) for x in range(1, p)))
    C0_set = set(C0)
    L, M = gauss_LM(p)
    c00 = sum(1 for x in C0 if (1 - x) % p in C0_set)
    assert c00 == (p - 8 + L) // 9
    tri0 = len(C0) * c00 // 2

    half = p // 2
    D = [x for x in C0 if x <= half]
    def norm(a):
        a %= p
        return a if a <= half else p - a

    model = cp_model.CpModel()
    y = {d: model.NewBoolVar(f"y_{d}") for d in D}
    model.Add(y[D[0]] == 0)

    seen = set()
    for i, x in enumerate(C0):
        for yv in C0[i:]:  # explicitly includes x == yv
            z = (x + yv) % p
            if z in C0_set:
                T = tuple(sorted({norm(x), norm(yv), norm(z)}))
                if T not in seen:
                    seen.add(T)
                    model.AddBoolOr([y[d] for d in T])
                    model.AddBoolOr([y[d].Not() for d in T])

    solver = cp_model.CpSolver()
    solver.parameters.max_time_in_seconds = 10.0
    solver.parameters.num_search_workers = 2
    st = solver.Solve(model)
    assert st in (cp_model.OPTIMAL, cp_model.FEASIBLE, cp_model.INFEASIBLE)
    sat = st in (cp_model.OPTIMAL, cp_model.FEASIBLE)
    return L, M, c00, tri0, len(D), sat

if __name__ == "__main__":
    primes = [p for p in range(7, 500, 6) if is_prime(p)]
    sat_list = []
    unsat_list = []
    for p in primes:
        L, M, c00, tri0, nd, sat = test_prime(p)
        if sat:
            sat_list.append(p)
        else:
            unsat_list.append(p)
    print(f"Total primes p = 1 (mod 6), p < 500: {len(primes)}")
    print(f"SAT ({len(sat_list)}): {sat_list}")
    print(f"UNSAT ({len(unsat_list)}): {unsat_list}")
    assert len(primes) == 45
    assert sat_list == [7, 13, 19, 37, 61, 67, 73, 79, 97, 139, 157, 193, 199, 241, 277, 313]
    print("PROPOSITION 4 VERIFIED 100%.")
