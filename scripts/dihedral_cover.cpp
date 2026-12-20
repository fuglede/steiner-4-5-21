// Verify the obstruction for the dihedral group of order 10 in notes/dihedral.md.
// c++ -std=c++20 -O3 -march=native scripts/dihedral_cover.cpp -o /tmp/check-dihedral
#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
using Mask = unsigned;
using List = std::vector<int>;
constexpr Mask bit(int i) { return 1u << i; }
constexpr Mask A = 31, B = 31 << 5, Y = 1023 << 10, star = bit(20);
constexpr int columns = 630;
using Used = std::bitset<columns>;

void check(bool ok) {
    if (!ok) throw std::logic_error("failed consistency check");
}

// The group elements use the same point labels as scripts/dihedral.py.
// If relabel is true, use instead one of the ten permutations of Y
// obtained by exchanging C and D and shifting their indices oppositely.
Mask action(Mask x, int r, int s, bool relabel = false) {
    Mask y = x & star;
    for (x &= ~star; x; x &= x-1) {
        int i = std::countr_zero(x), j = i/5, k = i%5;
        if (!relabel) {
            k = (r + (s ? 5-k : k)) % 5;
            if (s && j >= 2) j = 5-j;
        } else if (j >= 2) {
            if (s) j = 5-j;
            k = (k + (j == 2 ? r : 5-r)) % 5;
        }
        y |= bit(5*j+k);
    }
    return y;
}

std::set<Mask> orbit(Mask x) {
    std::set<Mask> result;
    for (int r = 0; r < 5; ++r)
        for (int s = 0; s < 2; ++s) result.insert(action(x, r, s));
    return result;
}

struct Row {
    Mask block;
    List items;
    Used mask;
    std::array<int, 10> images;
};

std::vector<Row> rows;
std::vector<Mask> quads;
std::map<Mask, int> bindex, qindex;

void generate() {
    for (Mask m = 0; m < bit(21); ++m) {
        if (std::popcount(m) != 4 || qindex.contains(m)) continue;
        for (Mask t : orbit(m)) qindex[t] = int(quads.size());
        quads.push_back(m);
    }
    check(quads.size() == columns && qindex.size() == 5985);
    for (Mask m = 0; m < bit(21); ++m) {
        if (std::popcount(m) != 5 || bindex.contains(m)) continue;
        auto members = orbit(m);
        std::set<Mask> faces;
        for (Mask b : members)
            for (Mask u = b; u; u &= u-1) faces.insert(b^(u & -u));
        if (faces.size() != 5*members.size()) continue;
        for (Mask b : members) bindex[b] = int(rows.size());
        Row row{m, {}, {}, {}};
        for (Mask t : faces) row.mask.set(qindex.at(t));
        for (int i = 0; i < columns; ++i) if (row.mask[i]) row.items.push_back(i);
        rows.push_back(row);
    }
    check(rows.size() == 1652);
    for (auto& row : rows)
        for (int i = 0; i < 10; ++i)
            row.images[i] = bindex.at(action(row.block, i%5, i/5, true));
}

Used internal(const std::string& w) {
    std::set<int> selected{bindex.at(A), bindex.at(B)};
    auto pair = [](int i, int j) { return bit(i+j) | bit(i+5-j); };
    for (int base : {0, 5}) for (int d : {1, 2})
        selected.insert(bindex.at(bit(0) | bit(5) | star | pair(base, d)));
    for (int i : {1, 2}) for (int j : {1, 2}) {
        char c = w[2*(i-1)+j-1];
        Mask m = pair(0, i) | pair(5, j) | (c == 'A' ? bit(0) : c == 'B' ? bit(5) : star);
        selected.insert(bindex.at(m));
    }
    Used u;
    int count = 0;
    for (int id : selected) {
        check((u & rows[id].mask).none());
        u |= rows[id].mask;
        count += int(orbit(rows[id].block).size());
    }
    check(count == 42);
    return u;
}

// At a given stage we must cover each primary item exactly once.
// Intersections on ANY item forbid choosing two rows together.
struct Cover {
    static constexpr int limit = 384;
    using Options = std::bitset<limit>;
    Options start;
    std::array<Options, columns> options;
    std::array<Options, limit> conflicts;
    std::array<List, columns> choices;
    List ids, pending, path;

    Cover(Mask stage, const Used& fixed) {
        auto primary = [stage](Mask x) {
            return std::popcount(x & stage) >= (stage == star ? 1 : 2);
        };
        for (int j = 0; j < columns; ++j)
            if (!fixed[j] && primary(quads[j])) pending.push_back(j);
        for (int r = 0; r < int(rows.size()); ++r) {
            auto& row = rows[r];
            if (!(row.block & Y) || !primary(row.block) || (row.mask & fixed).any())
                continue;
            int i = int(ids.size());
            check(i < limit);
            ids.push_back(r);
            start.set(i);
            for (int j : row.items) {
                options[j].set(i);
                choices[j].push_back(i);
            }
        }
        for (int i = 0; i < int(ids.size()); ++i)
            for (int j : rows[ids[i]].items) conflicts[i] |= options[j];
    }

    template<class F>
    void visit(int n, const Options& active, const F& emit) {
        if (!n) { emit(path); return; }
        int j = -1, best = limit+1;
        for (int z = 0; z < n; ++z) {
            int k = pending[z], count = int((active & options[k]).count());
            if (count < best) { j = k; best = count; }
            if (count <= 1) break;
        }
        for (int i : choices[j]) if (active[i]) {
            int r = ids[i], m = n;
            // Partition the first n items in place. The recursive call can
            // permute the first m, leaving the set of the first n unchanged.
            for (int z = 0; z < m;) {
                if (rows[r].mask[pending[z]]) std::swap(pending[z], pending[--m]);
                else ++z;
            }
            path.push_back(r);
            visit(m, active & ~conflicts[i], emit);
            path.pop_back();
        }
    }

    template<class F>
    void run(const F& emit) { visit(int(pending.size()), start, emit); }
};

bool canonical(List v) {
    std::sort(v.begin(), v.end());
    for (int d = 1; d < 10; ++d) {
        List t;
        for (int i : v) t.push_back(rows[i].images[d]);
        std::sort(t.begin(), t.end());
        if (t < v) return false;
    }
    return true;
}

struct Counts {
    long long total = 0, representatives = 0, left = 0, right = 0, agree = 0, survive = 0;

    void join(const Used& fixed) {
        std::map<List, std::vector<Used>> table;
        for (Mask side : {A, B}) {
            Cover c(side, fixed);
            c.run([&](const List& path) {
                List key;
                Used other;
                for (int r : path) {
                    Mask b = rows[r].block;
                    if (std::popcount(b & A) >= 2 && std::popcount(b & B) >= 2)
                        key.push_back(r);
                    else other |= rows[r].mask;
                }
                std::sort(key.begin(), key.end());
                if (side == A) {
                    ++left;
                    table[key].push_back(other);
                } else {
                    ++right;
                    auto it = table.find(key);
                    if (it == table.end()) return;
                    for (auto& u : it->second) {
                        ++agree;
                        if ((other & u).none()) ++survive;
                    }
                }
            });
        }
    }

    void test(const std::string& w) {
        Used x = internal(w);
        Cover c(star, x);
        c.run([&](const List& path) {
            ++total;
            if (!canonical(path)) return;
            ++representatives;
            Used fixed = x;
            for (int r : path) fixed |= rows[r].mask;
            join(fixed);
        });
        std::cout << w << " " << total << " " << representatives << " " << left
                  << " " << right << " " << agree << " " << survive << std::endl;
        check(representatives > 0 && 10*representatives == total && survive == 0);
    }
};
} // namespace

int main() {
    generate();
    std::cout << "word total representatives A B agree survive\n";
    for (auto w : {"A**A", "A**B", "A*AA", "A*AB", "A*BA", "AA*B", "AAAA", "AAAB", "ABBA"})
        Counts{}.test(w);
}
