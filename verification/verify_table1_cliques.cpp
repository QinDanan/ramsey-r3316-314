#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <functional>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>
using namespace std;

// Exact Tomita MCQ maximum-clique verifier for all 19 clique numbers in Table 1
// of "A New Lower Bound R(3,3,16) >= 314 via Cubic Cyclotomy".
struct Bit320 {
    uint64_t w[5];
    Bit320() { memset(w, 0, sizeof(w)); }
    inline void set(int i) { w[i >> 6] |= (1ULL << (i & 63)); }
    inline bool test(int i) const { return (w[i >> 6] >> (i & 63)) & 1ULL; }
    inline bool intersects(const Bit320 &o) const {
        for (int i = 0; i < 5; i++) {
            if (w[i] & o.w[i]) return true;
        }
        return false;
    }
    inline int popcount() const {
        int s = 0;
        for (int i = 0; i < 5; i++) s += __builtin_popcountll(w[i]);
        return s;
    }
};

int exact_omega_noncubic(int p) {
    vector<int> is_cube(p, 0);
    for (int x = 1; x < p; x++) is_cube[(1LL * x * x * x) % p] = 1;
    vector<int> N0;
    for (int v = 1; v < p; v++) {
        if (!is_cube[v]) N0.push_back(v);
    }
    int m = (int)N0.size();
    vector<Bit320> adj(m);
    for (int i = 0; i < m; i++) {
        for (int j = i + 1; j < m; j++) {
            if (!is_cube[N0[j] - N0[i]]) {
                adj[i].set(j);
                adj[j].set(i);
            }
        }
    }
    vector<int> P(m);
    iota(P.begin(), P.end(), 0);
    sort(P.begin(), P.end(), [&](int a, int b) {
        return adj[a].popcount() > adj[b].popcount();
    });
    int best = 1;
    function<void(int, const vector<int>&)> mcq = [&](int sz, const vector<int> &Pv) {
        if (Pv.empty()) {
            if (sz > best) best = sz;
            return;
        }
        vector<int> U, C;
        int mc = 0;
        vector<Bit320> cb;
        vector<vector<int>> cv;
        for (int v : Pv) {
            int c = 0;
            while (c < mc && cb[c].intersects(adj[v])) c++;
            if (c == mc) {
                mc++;
                cb.push_back(Bit320());
                cv.push_back({});
            }
            cb[c].set(v);
            cv[c].push_back(v);
        }
        for (int c = 0; c < mc; c++) {
            for (int v : cv[c]) {
                U.push_back(v);
                C.push_back(c + 1);
            }
        }
        for (int i = (int)U.size() - 1; i >= 0; i--) {
            if (sz + C[i] <= best) return;
            int v = U[i];
            vector<int> Pn;
            for (int j = 0; j < i; j++) {
                if (adj[v].test(U[j])) Pn.push_back(U[j]);
            }
            mcq(sz + 1, Pn);
        }
    };
    mcq(1, P);
    return best;
}

int main() {
    const vector<pair<int, int>> table1 = {
        {151, 11}, {157, 11}, {163, 10}, {181, 11}, {193, 13},
        {199, 13}, {211, 11}, {229, 11}, {241, 14}, {271, 14},
        {277, 15}, {283, 13}, {313, 15}, {331, 14}, {337, 14},
        {367, 15}, {373, 14}, {379, 17}, {433, 15}
    };
    cout << "=== TABLE 1 EXACT CLIQUE NUMBER AUDIT (19 PRIMES) ===" << endl;
    for (const auto &entry : table1) {
        int p = entry.first;
        int expected = entry.second;
        int got = exact_omega_noncubic(p);
        assert(got == expected);
        cout << "p = " << p << " : omega(C_1 U C_2) = " << got << " (OK)" << endl;
    }
    cout << "ALL 19 TABLE 1 CLIQUE NUMBERS VERIFIED 100%." << endl;
    return 0;
}
