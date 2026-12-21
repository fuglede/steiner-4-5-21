// Complete translation orbits on 16 points. See notes/translations.md.
#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace {
void check(bool b) {
    if (!b) throw std::logic_error("failed consistency check");
}

using Mask = unsigned;
constexpr int ordinary = 168, total = 273;
constexpr int small = 1 + 16 + 120 + 560, rows = small + 1820;
using Set = std::bitset<total>;
using Word = std::array<int, 16>;
using Column = std::array<std::uint16_t, 31>;
using Perm = std::array<int, ordinary>;
using List = std::vector<int>;

int rank_of[1 << 16], size_of[rows];
Mask code[total];
Column column[total][16];
Set compatible[ordinary];   // Includes partial orbits available after a full one.
Perm send_to_first[ordinary], stabilizer[120];
int key[ordinary][ordinary];
List best[ordinary][ordinary];

Mask move_set(Mask m, const Word& g) {
    Mask r = 0;
    for (; m; m &= m-1) r |= 1u << g[std::countr_zero(m)];
    return r;
}

void setup() {
    int pos = 0;
    for (int k = 0; k <= 4; ++k)
        for (Mask m = 0; m < 65536; ++m) if (std::popcount(m) == k) {
            rank_of[m] = pos;
            size_of[pos++] = k;
        }
    check(pos == rows && size_of[small] == 4);

    // Every orbit has a unique representative with XOR zero.
    int n = 0;
    for (Mask m = 0; m < 65536; ++m) if (std::popcount(m) == 5) {
        int x = 0;
        for (Mask s = m; s; s &= s-1) x ^= std::countr_zero(s);
        if (!x) code[n++] = m;
    }
    check(n == total);
    std::stable_partition(code, code+total, [](Mask m) { return !(m & 1); });
    std::bitset<rows> used[total];
    for (int i = 0; i < total; ++i) {
        check((i >= ordinary) == bool(code[i] & 1));
        for (int t = 0; t < 16; ++t) {
            Word g;
            for (int x = 0; x < 16; ++x) g[x] = x ^ t;
            Mask b = move_set(code[i], g);
            auto& col = column[i][t];
            int k = 0;
            for (Mask s = b; s; s = (s-1)&b) col[k++] = rank_of[b ^ s];
            check(k == 31);
            std::sort(col.begin(), col.end());
            for (int j : col) if (j >= small) used[i].set(j);
        }
        check(used[i].count() == (i < ordinary ? 80 : 68));
    }
    for (int i = 0; i < ordinary; ++i)
        for (int j = 0; j < total; ++j)
            compatible[i][j] = (used[i] & used[j]).none();

    // A circuit gives the labels of all 15 nonzero vectors as its
    // five elements and their ten pairwise sums.
    auto points = [](Mask m) {
        List v;
        for (; m; m &= m-1) v.push_back(std::countr_zero(m));
        return v;
    };
    auto make_map = [](const List& a, const List& b, Perm& perm) {
        Word g{};
        for (int j = 0; j < 5; ++j) {
            g[a[j]] = b[j];
            for (int k = 0; k < j; ++k) g[a[j]^a[k]] = b[j]^b[k];
        }
        for (int u = 0; u < 16; ++u) for (int v = 0; v < 16; ++v)
            check(g[u^v] == (g[u]^g[v]));
        for (int i = 0; i < ordinary; ++i) {
            auto m = move_set(code[i], g);
            perm[i] = int(std::find(code, code+ordinary, m) - code);
            check(perm[i] < ordinary);
        }
    };
    List a = points(code[0]), b = a;
    for (int i = 0; i < ordinary; ++i)
        make_map(points(code[i]), a, send_to_first[i]);
    int r = 0;
    do make_map(a, b, stabilizer[r++]);
    while (std::next_permutation(b.begin(), b.end()));
    check(r == 120);

    for (int i = 0; i < ordinary; ++i) for (int j = 0; j < ordinary; ++j) {
        int& z = key[i][j];
        z = ordinary * ordinary;
        for (int k = 0; k < 120; ++k) {
            int u = stabilizer[k][i], v = stabilizer[k][j];
            int y = ordinary*std::min(u,v) + std::max(u,v);
            if (y < z) {
                best[i][j].clear();
                z = y;
            }
            if (y == z) best[i][j].push_back(k);
        }
    }
}

// Return zero if some image is earlier. Otherwise return the order
// of the setwise stabilizer (only used for sizes at least three).
int canonical(const Word& p, int h) {
    if (h == 2) {
        for (const auto& g : stabilizer) if (g[p[1]] < p[1]) return 0;
        return 1;
    }
    if (h < 2) return 1;
    int target = ordinary*p[1] + p[2], st = 0;
    for (int a = 0; a < h; ++a) {
        Word t;
        for (int i = 0; i < h; ++i) t[i] = send_to_first[p[a]][p[i]];
        for (int b = 0; b < h; ++b) if (b != a)
            for (int c = 0; c < b; ++c) if (c != a) {
                int x = t[b], y = t[c];
                if (key[x][y] < target) return 0;
                if (key[x][y] > target) continue;
                for (int k : best[x][y]) {
                    Word s;
                    int l = 3;
                    for (int i = 0; i < h; ++i)
                        if (i != a && i != b && i != c)
                            s[l++] = stabilizer[k][t[i]];
                    for (int i = 4; i < h; ++i)
                        for (int j = i; j > 3 && s[j] < s[j-1]; --j)
                            std::swap(s[j], s[j-1]);
                    int j = 3;
                    while (j < h && s[j] == p[j]) ++j;
                    if (j == h) ++st;
                    else if (s[j] < p[j]) return 0;
                }
            }
    }
    check(st && 20160 % st == 0);
    return st;
}

struct Case {
    Word chosen;
    Set available;
};

struct Generate {
    std::vector<Case> cases;
    long long labelled = 0;
    Word p{};
    int target;

    void grow(int h, Set available) {
        if (target > 12) {
            int left = target-h;
            for (int i = p[h-1]+1; i < ordinary; ++i) if (available[i]) --left;
            if (left > 0) return;
        }
        int st = canonical(p, h);
        if (!st) return;
        if (h == target) {
            cases.push_back({p, available});
            labelled += 20160 / st;
            return;
        }
        for (int i = p[h-1]+1; i < ordinary; ++i) if (available[i]) {
            p[h] = i;
            grow(h+1, available & compatible[i]);
        }
    }

    explicit Generate(int h) : target(h) {
        grow(1, compatible[0]);
        std::cout << h << " orbits, " << cases.size()
                  << " classes, " << labelled << " labelled\n";
    }
};

constexpr int low[] = {256, 80, 20, 4, 0}, high[] = {257, 81, 22, 6, 1};

// room[b] counts how many more b's the row tolerates. The minimum
// number of additional ones is room[1] minus the original slack.
struct Row {
    int room[2], slack;
    List vars;
};

struct Solver {
    std::array<Row,rows> tab;
    std::vector<const Column*> vars;
    List value, trail;
    long long visits = 0;

    bool put(int i, int bit) {
        if (value[i] >= 0) return value[i] == bit;
        value[i] = bit;
        trail.push_back(i);
        const auto& col = *vars[i];
        bool ok = true;
        for (int j : col) if (--tab[j].room[bit] < 0) ok = false;
        if (!ok) return false;
        for (int j : col) if (!tab[j].room[bit])
            for (int k : tab[j].vars)
                if (value[k] < 0 && !put(k, 1-bit)) return false;
        return true;
    }

    void undo(std::size_t mark) {
        while (trail.size() > mark) {
            int i = trail.back();
            trail.pop_back();
            for (int j : *vars[i]) ++tab[j].room[value[i]];
            value[i] = -1;
        }
    }

    bool visit() {
        ++visits;
        int choice = -1, best = 0, den = 1;
        for (int j = 0; j < small; ++j) {
            const auto& r = tab[j];
            int need = r.room[1] - r.slack;
            if (need <= 0) continue;
            if (choice < 0 || r.room[0]*den < best*need) {
                choice = j;
                best = r.room[0];
                den = need;
            }
        }
        // Every remaining bit can be zero.
        if (choice < 0) return true;
        for (int i : tab[choice].vars) if (value[i] < 0) {
            auto mark = trail.size();
            if (put(i, 1) && visit()) return true;
            undo(mark);
            return put(i, 0) && visit();
        }
        return false;
    }

    bool test(const Case& c, int h, bool control = false) {
        visits = 0;
        vars.clear();
        trail.clear();
        for (int j = 0; j < rows; ++j) {
            auto& r = tab[j];
            int k = size_of[j];
            r.vars.clear();
            r.slack = high[k]-low[k];
            r.room[1] = high[k];
        }
        for (int a = 0; a < h; ++a)
            for (const auto& col : column[c.chosen[a]])
                for (int j : col) --tab[j].room[1];
        for (int a = 0; a < total; ++a) if (c.available[a]) {
            for (const auto& col : column[a]) {
                for (int j : col) tab[j].vars.push_back(int(vars.size()));
                vars.push_back(&col);
            }
        }
        value.assign(vars.size(), -1);
        for (auto& r : tab) {
            r.room[0] = int(r.vars.size()) + r.slack - r.room[1];
            if (r.room[0] < 0 || r.room[1] < 0) return false;
        }
        for (const auto& r : tab)
            for (int b = 0; b < 2; ++b) if (!r.room[b])
                for (int i : r.vars) if (value[i] < 0 && !put(i, 1-b))
                    return false;
        if (control) {
            // On the nonzero residues 1,...,16 modulo 17, the
            // zero-sum five-sets meet exactly these degree bounds.
            check(h == 0 && vars.size() == 4368);
            int ones = 0;
            for (int i = 0; i < int(vars.size()); ++i) {
                int sum = 0;
                for (int j : *vars[i]) if (size_of[j] == 1) sum += j;
                int b = (sum % 17 == 0);
                if (!put(i, b)) return false;
                ones += b;
            }
            check(ones == 256);
        }
        return visit();
    }
};
// The single case deferred to translation_stars.cpp.
bool exceptional(const Case& c) {
    constexpr Mask special[] = {
        0x0358, 0x0562, 0x0634, 0x112c, 0x1246,
        0x281a, 0x5092, 0x5c08, 0x848a, 0xb410
    };
    for (int i = 0; i < 10; ++i)
        if (code[c.chosen[i]] != special[i]) return false;
    return true;
}

void no_eleventh(const Case& c) {
    check(c.available.count() == 21);
    Set tail;
    tail.set();
    for (int i = 1; i < 10; ++i) tail &= compatible[c.chosen[i]];
    int choices = 0;
    for (int i = 0; i < ordinary; ++i) if (c.available[i]) {
        ++choices;
        // Replace the first chosen orbit by the proposed eleventh.
        // The size of the available set is invariant under GL(4,2).
        check((tail & compatible[i]).count() < 21);
    }
    check(choices == 11);
}
} // namespace

int main() {
    setup();
    Case all{};
    all.available.set();
    check(Solver{}.test(all, 0, true));
    std::cout << "Zero-sum control passed\n";
    Generate large(15);
    check(large.cases.size() == 16 && large.labelled == 266112);
    for (const auto& c : large.cases) check(c.available.none());

    Generate gen(10);
    check(gen.cases.size() == 720945 && gen.labelled == 14523738768LL);
    int skipped = 0, possible = 0;
    long long visits = 0, largest = 0;
#ifdef _OPENMP
#pragma omp parallel
#endif
    {
        Solver solver;
#ifdef _OPENMP
#pragma omp for schedule(dynamic, 32) reduction(+:visits,possible,skipped) reduction(max:largest)
#endif
        for (int i = 0; i < int(gen.cases.size()); ++i) {
            const auto& c = gen.cases[i];
            if (exceptional(c)) {
                ++skipped;
                no_eleventh(c);
                continue;
            }
            if (solver.test(c, 10)) ++possible;
            visits += solver.visits;
            largest = std::max(largest, solver.visits);
        }
    }
    std::cout << "Excepted " << skipped << ", feasible among the rest " << possible
              << ", nodes " << visits << ", largest tree " << largest << '\n';
    check(skipped == 1 && possible == 0);
}
