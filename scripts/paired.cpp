// Check the paired construction obstruction in notes/paired.md.
// Build from the repository root with
// c++ -std=c++20 -O3 scripts/paired.cpp -o /tmp/check-paired
#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <set>
#include <stdexcept>
#include <vector>

namespace {
using Mask = unsigned;
using Family = std::vector<Mask>;
using Perm = std::array<int, 10>;
constexpr Mask all = 1023;
constexpr Mask bit(int i) { return 1u << i; }

void check(bool ok) {
    if (!ok) throw std::logic_error("failed consistency check");
}

Family subsets(Mask s, int k) {
    Family a;
    for (Mask t = 0; t <= s; ++t)
        if ((s & t) == t && std::popcount(t) == k) a.push_back(t);
    return a;
}

// Enumerate sets of (k+1)-subsets of V covering each k-subset once,
// with the k-subsets in "taken" already covered by prescribed blocks.
std::vector<Family> complete(Mask V, int k, const Family& taken) {
    const auto items = subsets(V, k);
    std::bitset<1024> used;
    for (Mask t : taken) used.set(t);
    std::vector<Family> answers;
    Family chosen;
    auto visit = [&](auto& self, size_t i) -> void {
        while (i < items.size() && used[items[i]]) ++i;
        if (i == items.size()) {
            answers.push_back(chosen);
            std::sort(answers.back().begin(), answers.back().end());
            return;
        }
        for (int j = 0; j < 10; ++j) {
            if (!(V & bit(j)) || (items[i] & bit(j))) continue;
            const Mask b = items[i] | bit(j);
            const auto faces = subsets(b, k);
            if (std::any_of(faces.begin(), faces.end(), [&](Mask q) { return used[q]; }))
                continue;
            chosen.push_back(b);
            for (Mask q : faces) used.set(q);
            self(self, i + 1);
            for (Mask q : faces) used.reset(q);
            chosen.pop_back();
        }
    };
    visit(visit, 0);
    return answers;
}

Family image(const Family& system, const Perm& p) {
    Family out;
    for (Mask q : system) {
        Mask y = 0;
        for (int i = 0; i < 10; ++i)
            if (q & bit(i)) y |= bit(p[i]);
        out.push_back(y);
    }
    std::sort(out.begin(), out.end());
    return out;
}

using Word = std::uint64_t;
struct Domain {
    std::array<Word, 3> words{};
    void add(int j) { words[j/64] |= Word(1) << (j%64); }
    bool intersect(const Domain& a, const Domain& b) {
        Word any = 0;
        for (int t = 0; t < 3; ++t) any |= words[t] = a.words[t] & b.words[t];
        return any != 0;
    }
};
using Counts = std::array<unsigned char, 126>;
struct Option {
    Family supports;
    Counts extra{};
    std::array<Domain, 10> compatible{};
};

Family A;
std::array<std::vector<Option>, 10> options;
std::array<Domain, 10> start;
std::array<int, 10> choice;
Counts initial{};
Family halves;
int complete_tuples = 0, survivors = 0;

void generate() {
    // All STS(9) on labels 1..9, then all extensions through label 0.
    const auto triples = complete(all ^ 1, 2, {});
    check(triples.size() == 840);
    const auto ext = complete(all ^ 1, 3, triples.front());
    check(ext.size() == 3);
    Perm p;
    std::iota(p.begin(), p.end(), 0);
    std::set<Family> triple_orbit, extension_orbit;
    std::vector<Perm> stabilizer;
    do {
        auto t = image(triples.front(), p);
        triple_orbit.insert(t);
        if (t != triples.front()) continue;
        auto e = image(ext.front(), p);
        extension_orbit.insert(e);
        if (e == ext.front()) stabilizer.push_back(p);
    } while (std::next_permutation(p.begin()+1, p.end()));
    check(triple_orbit == std::set<Family>(triples.begin(), triples.end()));
    check(extension_orbit == std::set<Family>(ext.begin(), ext.end()));
    check(stabilizer.size() == 144);
    A = ext.front();
    for (Mask t : triples.front()) A.push_back(t | 1);
    check(A.size() == 30);

    std::set<Family> represented;
    for (int i = 0; i < 10; ++i) {
        std::iota(p.begin(), p.end(), 0);
        std::swap(p[0], p[i]);
        for (const auto& t : triples) {
            Family b = image(t, p);
            for (Mask& q : b) q |= bit(i);
            if (std::any_of(b.begin(), b.end(), [](Mask q) {
                return std::find(A.begin(), A.end(), q) != A.end();
            })) continue;
            int id = int(options[i].size());
            check(id < 192);
            options[i].push_back({b});
            if (i == 0) {
                if (represented.contains(b)) continue;
                for (const auto& g : stabilizer) represented.insert(image(b, g));
            }
            start[i].add(id);
        }
        check(options[i].size() == 192);
    }
    check(represented.size() == 192);
    int reps = 0;
    for (Word w : start[0].words) reps += std::popcount(w);
    check(reps == 2);
    std::cout << triples.size() << " triple systems, " << ext.size()
              << " extensions of the first, " << reps << " initial choices\n";
}

void prepare() {
    // One representative of each complementary pair of five-sets.
    halves = subsets(all ^ bit(9), 5);
    check(halves.size() == 126);
    auto count = [](const Family& blocks, Counts& out) {
        for (unsigned j = 0; j < halves.size(); ++j)
            for (Mask q : blocks)
                if ((q & halves[j]) == 0 || (q & halves[j]) == q) ++out[j];
    };
    count(A, initial);
    for (auto v : initial) check(v == 0 || v == 2);
    for (int i = 0; i < 10; ++i) {
        for (auto& o : options[i]) {
            count(o.supports, o.extra);
            for (auto v : o.extra) check(v <= 1);
            std::bitset<1024> used;
            for (Mask q : o.supports) used.set(q);
            for (int j = i+1; j < 10; ++j) {
                for (int k = 0; k < 192; ++k) {
                    const auto& b = options[j][k].supports;
                    if (std::none_of(b.begin(), b.end(), [&](Mask q) { return used[q]; }))
                        o.compatible[j].add(k);
                }
            }
        }
    }
}

void check_tuple(const Counts& load) {
    ++complete_tuples;
    // A nonzero row is the set of bits tested by the face's parity.
    std::array<Mask, 1024> row{};
    for (Mask q : A) row[q] = q;
    for (int i = 0; i < 10; ++i) {
        for (Mask q : options[i][choice[i]].supports) {
            check(row[q] == 0);
            row[q] = q ^ bit(i);
        }
    }
    std::array<int, 1024> lower{};
    for (unsigned j = 0; j < halves.size(); ++j) {
        const int required = 32 - 4*load[j];
        for (Mask s : {halves[j], all ^ halves[j]}) {
            const auto faces = subsets(s, 4);
            // Count solutions of the homogeneous parity equations.
            int cap = 0;
            for (Mask w = s;; w = (w-1) & s) {
                if (std::all_of(faces.begin(), faces.end(), [&](Mask q) {
                    return std::popcount(w & row[q]) % 2 == 0;
                })) ++cap;
                if (w == 0) break;
            }
            lower[all ^ s] = std::max(0, required - cap);
        }
    }
    for (Mask q : subsets(all, 4)) {
        int need = 0;
        for (int i = 0; i < 10; ++i)
            if (!(q & bit(i))) need += lower[q | bit(i)];
        if (need > (row[q] ? 8 : 16)) return;
    }
    ++survivors;
}

void visit(int i, const std::array<Domain, 10>& dom, const Counts& load) {
    if (i == 10) {
        check_tuple(load);
        return;
    }
    for (int b = 0; b < 3; ++b) {
        for (Word w = dom[i].words[b]; w; w &= w-1) {
            int k = 64*b + std::countr_zero(w);
            const Option& o = options[i][k];
            std::array<Domain, 10> next;
            bool ok = true;
            for (int j = i+1; j < 10 && ok; ++j)
                ok = next[j].intersect(dom[j], o.compatible[j]);
            if (!ok) continue;
            Counts updated;
            unsigned char peak = 0;
            for (unsigned j = 0; j < load.size(); ++j) {
                updated[j] = load[j] + o.extra[j];
                peak = std::max(peak, updated[j]);
            }
            if (peak > 8) continue;
            choice[i] = k;
            visit(i+1, next, updated);
        }
    }
}
} // namespace

int main() {
    generate();
    prepare();
    visit(0, start, initial);
    std::cout << complete_tuples << " tuples after split bounds, "
              << survivors << " after parity bounds\n";
    check(complete_tuples == 18 && survivors == 0);
}
