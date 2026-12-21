// Eliminate the exceptional ten-orbit case in notes/translations.md.
#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <unordered_map>
#include <vector>

namespace {
void check(bool b) {
    if (!b) throw std::logic_error("failed consistency check");
}

using Mask = unsigned;
using Pattern = std::uint64_t;
using Id = std::uint16_t;
using Signature = std::array<Id,16>;
constexpr int n = 105;
using Bits = std::bitset<n>;

Mask shift(Mask b, int t) {
    Mask r = 0;
    for (; b; b &= b-1) r |= 1u << (std::countr_zero(b) ^ t);
    return r;
}

// The extra blocks through 0 and a, encoded in local coordinates.
// swap[k] is the pattern at the other end of the edge, i.e. after +a.
struct Edge {
    std::vector<int> vars;
    std::unordered_map<Pattern,Id> index;
    std::vector<Pattern> patterns;
    std::vector<Id> swap;

    Id intern(Pattern p) {
        auto [it, fresh] = index.try_emplace(p, Id(patterns.size()));
        if (fresh) {
            patterns.push_back(p);
            check(patterns.size() < 65536);
        }
        return it->second;
    }

    Id project(const Bits& x) {
        Pattern p = 0;
        for (int i = 0; i < int(vars.size()); ++i)
            p |= Pattern(x[vars[i]]) << i;
        return intern(p);
    }

    void finish(int a, const std::vector<Mask>& blocks) {
        std::vector<int> perm;
        for (int i : vars) {
            Mask b = shift(blocks[i], a);
            auto it = std::find_if(vars.begin(), vars.end(),
                                   [&](int j) { return blocks[j] == b; });
            check(it != vars.end());
            perm.push_back(int(it-vars.begin()));
        }
        // Include images even when the image does not occur in a star.
        for (std::size_t k = 0; k < patterns.size(); ++k) {
            Pattern q = 0;
            for (Pattern p = patterns[k]; p; p &= p-1)
                q |= Pattern(1) << perm[std::countr_zero(p)];
            swap.push_back(intern(q));
        }
        for (std::size_t k = 0; k < swap.size(); ++k)
            check(swap[swap[k]] == k);
    }
};
Edge edge[16];
std::vector<Signature> stars;

struct Row {
    Bits vars;
    int lower, upper;
};

struct Enumerate {
    std::vector<Mask> blocks;
    std::vector<Row> rows;
    Bits conflict[n];
    int tally[2]{};

    Enumerate() {
        constexpr Mask special[] = {
            0x0358, 0x0562, 0x0634, 0x112c, 0x1246,
            0x281a, 0x5092, 0x5c08, 0x848a, 0xb410
        };
        std::vector<int> degree(65536);
        for (Mask b : special) for (int t = 0; t < 16; ++t) {
            Mask m = shift(b,t);
            for (Mask q = m; q; q = (q-1)&m) {
                ++degree[q];
                if (std::popcount(q) == 4) check(degree[q] == 1);
            }
        }
        check(degree[1] == 50);
        for (Mask b = 1; b < 65536; b += 2) if (std::popcount(b) == 5) {
            bool ok = true;
            for (Mask s = b; s; s &= s-1)
                if (degree[b ^ (s & -s)]) ok = false;
            if (ok) blocks.push_back(b);
        }
        check(blocks.size() == n);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j)
                conflict[i][j] = std::popcount(blocks[i] & blocks[j]) >= 4;
            for (int a = 1; a < 16; ++a)
                if (blocks[i] >> a & 1) edge[a].vars.push_back(i);
        }
        for (int a = 1; a < 16; ++a) check(edge[a].vars.size() <= 38);

        for (Mask q = 3; q < 65536; q += 2) {
            int k = std::popcount(q);
            if (k > 3) continue;
            Row r;
            r.lower = (k == 2 ? 20 : 4) - degree[q];
            r.upper = r.lower + 2;
            for (int i = 0; i < n; ++i) r.vars[i] = (blocks[i] & q) == q;
            if (r.lower > 0 || r.upper < int(r.vars.count())) rows.push_back(r);
        }
    }

    void visit(Bits chosen, Bits free) {
        int count = int(chosen.count());
        int branch = -1;
        while (true) {
            if (count > 31 || count + int(free.count()) < 30) return;
            Bits take, drop;
            branch = -1;
            int best = 0;
            for (int j = 0; j < int(rows.size()); ++j) {
                const auto& r = rows[j];
                int used = int((r.vars & chosen).count());
                if (used > r.upper) return;
                if (used == r.upper) drop |= r.vars & free;
                int need = r.lower - used;
                if (need <= 0) continue;
                int left = int((r.vars & free).count());
                if (left < need) return;
                if (left == need) take |= r.vars & free;
                int score = 1000*need/left;
                if (score > best) best = score, branch = j;
            }
            if (take.none() && drop.none()) break;
            free &= ~drop;
            for (int i = 0; i < n; ++i) if (take[i]) {
                if (!free[i]) return;
                chosen.set(i);
                free &= ~conflict[i];
                ++count;
            }
        }
        if (count == 31 || free.none()) {
            if (count >= 30 && branch < 0) {
                Signature s{};
                for (int a = 1; a < 16; ++a) s[a] = edge[a].project(chosen);
                stars.push_back(s);
                ++tally[count-30];
            }
            return;
        }
        Bits candidates = branch < 0 ? free : free & rows[branch].vars;
        int best = -1, v = -1;
        for (int i = 0; i < n; ++i) if (candidates[i]) {
            int score = int((conflict[i] & free).count());
            if (score > best) best = score, v = i;
        }
        check(v >= 0);
        visit(Bits(chosen).set(v), free & ~conflict[v]);
        visit(chosen, free.reset(v));
    }

    void run() {
        stars.reserve(2400000);
        visit({}, Bits().set());
        std::cout << "Stars with 30 and 31 additions: " << tally[0] << " "
                  << tally[1] << '\n';
        check(tally[0] == 1768866 && tally[1] == 558265);
        for (int a = 1; a < 16; ++a) edge[a].finish(a, blocks);
    }
};

// For every displacement a, there must be a possible star at a
// whose projection onto the pair {0,a} is the required one.
void pair_test() {
    for (;;) {
        std::vector<char> has[16];
        for (int a = 1; a < 16; ++a) {
            has[a].resize(edge[a].swap.size());
            for (const auto& s : stars) has[a][edge[a].swap[s[a]]] = 1;
        }
        auto end = std::remove_if(stars.begin(), stars.end(), [&](const Signature& s) {
            for (int a = 1; a < 16; ++a) if (!has[a][s[a]]) return true;
            return false;
        });
        if (end == stars.end()) return;
        stars.erase(end, stars.end());
        std::cout << "Pair test: " << stars.size() << '\n';
    }
}

// Bit matrix of possible demands on a third star. A row is the
// projection supplied by 0, a column the projection supplied by c.
struct Table {
    int width;
    std::vector<Pattern> words;
    void init(int a, int b) {
        width = (int(edge[b].swap.size())+63)/64;
        words.assign(edge[a].swap.size()*width, 0);
        for (const auto& s : stars) {
            int i = edge[a].swap[s[a]], j = edge[b].swap[s[b]];
            words[i*width + j/64] |= Pattern(1) << (j%64);
        }
    }
    bool has(int i, int j) const {
        return words[i*width + j/64] >> (j%64) & 1;
    }
};

void triangle_test(int c) {
    Table table[16];
    std::vector<int> order;
    for (int a = 1; a < 16; ++a) if (a != c) {
        table[a].init(a, a^c);
        order.push_back(a);
    }
    // Test the largest tables first. This order affects runtime only.
    auto area = [&](int a) { return edge[a].swap.size()*edge[a^c].swap.size(); };
    std::sort(order.begin(), order.end(), [&](int a, int b) { return area(a) > area(b); });

    std::vector<std::vector<int>> by_id(edge[c].swap.size());
    for (int i = 0; i < int(stars.size()); ++i) by_id[stars[i][c]].push_back(i);
    std::vector<char> keep(stars.size());
    for (int i = 0; i < int(stars.size()); ++i) if (!keep[i]) {
        const auto& s = stars[i];
        for (int j : by_id[edge[c].swap[s[c]]]) {
            const auto& t = stars[j];
            bool ok = true;
            for (int a : order)
                if (!table[a].has(s[a], t[a^c])) { ok = false; break; }
            // Translation by c interchanges the endpoints.
            if (ok) { keep[i] = keep[j] = 1; break; }
        }
    }
    int out = 0;
    for (int i = 0; i < int(stars.size()); ++i) if (keep[i]) stars[out++] = stars[i];
    stars.resize(out);
    std::cout << "Triangle test with " << c << ": " << out << '\n';
}
} // namespace

int main() {
    Enumerate{}.run();
    pair_test();
    check(stars.size() == 1679784);
    for (int c : {1,3,4,10,12,1,3}) triangle_test(c);
    check(stars.empty());
}
