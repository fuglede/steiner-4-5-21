// Cover the cyclic group of order 10 using one side of a balanced partition.
// c++ -std=c++20 -O3 -march=native -fopenmp scripts/cyclic_cover.cpp -o /tmp/check-cyclic
#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <cstdint>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {
using Mask = unsigned;
using List = std::vector<int>;
constexpr Mask bit(int i) { return 1u << i; }
constexpr Mask X = 1023, Y = X << 10, star = bit(20), evenX = 341;
constexpr int columns = 603;
using Used = std::bitset<columns>;
void check(bool b) {
    if (!b) throw std::logic_error("failed consistency check");
}

// On each side the generator adds one modulo ten. More generally, use
// a common multiplier and independent offsets on the two sides.
Mask permute(Mask m, int a, int u, int v) {
    Mask result = m & star;
    for (m &= ~star; m; m &= m-1) {
        int i = std::countr_zero(m);
        result |= bit(i/10*10 + (a*i + (i < 10 ? u : v)) % 10);
    }
    return result;
}
std::set<Mask> orbit(Mask m) {
    std::set<Mask> result;
    for (int i = 0; i < 10; ++i) result.insert(permute(m, 1, i, i));
    return result;
}
struct Row {
    Mask block;
    int length;
    List cols;
    Used used;
    std::array<int, 40> images;
};
std::map<Mask, int> qid, bid;
std::vector<Mask> quads;
std::vector<Row> rows;
Used fixed;
List live;

void generate() {
    for (Mask m = 0; m < bit(21); ++m) {
        if (std::popcount(m) != 4 || qid.contains(m)) continue;
        for (Mask q : orbit(m)) qid[q] = int(quads.size());
        quads.push_back(m);
    }
    check(quads.size() == columns && qid.size() == 5985);
    for (Mask m = 0; m < bit(21); ++m) {
        if (std::popcount(m) != 5 || bid.contains(m)) continue;
        auto members = orbit(m);
        std::set<Mask> faces;
        for (Mask b : members)
            for (Mask t = b; t; t &= t-1) faces.insert(b^(t & -t));
        if (faces.size() != 5*members.size()) continue;
        for (Mask b : members) bid[b] = int(rows.size());
        Row row{m, int(members.size()), {}, {}, {}};
        for (Mask q : faces) row.used.set(qid.at(q));
        for (int j = 0; j < columns; ++j) if (row.used[j]) row.cols.push_back(j);
        rows.push_back(row);
    }
    check(rows.size() == 1959);
    std::set<int> forced{bid.at(evenX)};
    auto pair = [](int i) { return bit(i/5*10+i%5) | bit(i/5*10+i%5+5); };
    for (int i = 0; i < 10; ++i)
        for (int j = 0; j < i; ++j) forced.insert(bid.at(star | pair(i) | pair(j)));
    int count = 0;
    for (int i : forced) {
        check((fixed & rows[i].used).none());
        fixed |= rows[i].used;
        count += rows[i].length;
    }
    check(count == 47 && forced.size() == 10);
    for (int i = 0; i < int(rows.size()); ++i) {
        Row& r = rows[i];
        if (r.length != 10 || (fixed & r.used).any()) continue;
        check(r.cols.size() == 5);
        live.push_back(i);
        int k = 0;
        for (int a : {1, 3, 7, 9}) for (int v = 0; v < 10; ++v)
            r.images[k++] = bid.at(permute(r.block, a, 0, v));
    }
    check(live.size() == 1789);
}

// General exact cover. All columns forbid repetitions, including the
// columns outside 'need'. Used first at the star and again at the end.
struct Cover {
    static constexpr int limit = 640;
    using Options = std::bitset<limit>;
    Options all;
    std::array<Options, columns> choices;
    std::array<List, columns> by;
    std::array<Options, limit> conflict;
    List id, path;

    explicit Cover(const List& candidates) : id(candidates) {
        check(id.size() <= limit);
        for (int i = 0; i < int(id.size()); ++i) {
            all.set(i);
            for (int j : rows[id[i]].cols) {
                choices[j].set(i);
                by[j].push_back(i);
            }
        }
        for (int i = 0; i < int(id.size()); ++i)
            for (int j : rows[id[i]].cols) conflict[i] |= choices[j];
    }
    template<class F>
    void visit(List& need, int n, const Options& active, const F& emit) {
        if (!n) { emit(path, active); return; }
        int j = -1, best = limit+1;
        for (int k = 0; k < n; ++k) {
            int m = int((active & choices[need[k]]).count());
            if (!m) return;
            if (m < best) { j = need[k]; best = m; }
        }
        for (int i : by[j]) if (active[i]) {
            int r = id[i], m = n;
            for (int k = 0; k < m;) {
                if (rows[r].used[need[k]]) std::swap(need[k], need[--m]);
                else ++k;
            }
            path.push_back(r);
            visit(need, m, active & ~conflict[i], emit);
            path.pop_back();
        }
    }
};

struct Seed {
    Mask side;
    int t, h;
    Used used;
};
std::vector<Seed> seeds;
int raw = 0, reps = 0;

void extend_star(List v) {
    ++raw;
    std::sort(v.begin(), v.end());
    List stabilizer;
    for (int k = 0; k < 40; ++k) {
        List w;
        for (int r : v) w.push_back(rows[r].images[k]);
        std::sort(w.begin(), w.end());
        if (w < v) return;
        if (w == v) stabilizer.push_back(k);
    }
    ++reps;
    Used s = fixed;
    int t = 0, u = 0;
    for (int r : v) {
        s |= rows[r].used;
        t += !(rows[r].block & Y);
        u += !(rows[r].block & X);
    }
    check(v.size() == 24 && t == u && t <= 1);
    // If Y has at least two extra internal orbits, X has at most 1-t.
    for (Mask side : {X, Y}) {
        seeds.push_back({side, t, 0, s});
        if (side == X && t == 1) continue;
        for (int r : live) {
            if ((rows[r].block & ~side) || (s & rows[r].used).any()) continue;
            bool keep = true;
            for (int k : stabilizer) if (rows[r].images[k] < r) keep = false;
            if (keep) seeds.push_back({side, t, 1, s | rows[r].used});
        }
    }
}
void make_seeds() {
    List candidates, need;
    for (int i : live) if (rows[i].block & star) candidates.push_back(i);
    for (int j = 0; j < columns; ++j)
        if ((quads[j] & star) && !fixed[j]) need.push_back(j);
    check(candidates.size() == 330 && need.size() == 96);
    Cover c(candidates);
    c.visit(need, int(need.size()), c.all, [](const List& path, const auto&) {
        extend_star(path);
    });
    check(raw == 9150 && reps == 253);
}

struct Counts {
    long long cases = 0, halves = 0, triangles = 0, answers = 0;
    void add(Counts c) {
        cases += c.cases;
        halves += c.halves;
        triangles += c.triangles;
        answers += c.answers;
    }
};

// Select all further orbits with at least three points on 'side'.
// Each primary column has its own numbering of its incident rows.
// Bit 15 means still required, bits 0..14 are the available choices.
// Selecting row i clears all local bits for rows intersecting i,
// and clears bit 15 in all columns covered by i. Thus a covered column
// is exactly zero and an impossible column is exactly 0x8000.
struct Half {
    using Word = std::uint16_t;
    static constexpr int width = 144;
    static constexpr Word pending = 0x8000;
    struct alignas(32) State { Word entry[width]{}; };
    int size;
    State initial;
    std::vector<State> clear;
    int option[width][15]{};
    List id, path, pairs, other;
    Counts counts{1};
    Cover& rest;

    Half(const Seed& seed, List candidates, Cover& finish)
        : id(std::move(candidates)), rest(finish) {
        List need;
        for (int j = 0; j < columns; ++j) if (!seed.used[j]) {
            int k = std::popcount(quads[j] & seed.side);
            if (k >= 3) need.push_back(j);
            else if (k == 2) pairs.push_back(j);
            else other.push_back(j);
        }
        // Try the colour choices first when the number of options ties.
        std::stable_sort(need.begin(), need.end(), [&](int j, int k) {
            return std::popcount(quads[j] & seed.side) > std::popcount(quads[k] & seed.side);
        });
        size = int(need.size());
        check(size > 0 && size <= width);
        clear.resize(id.size()+1);
        for (int j = 0; j < size; ++j) {
            Word mask = pending;
            int k = 0;
            for (int i = 0; i < int(id.size()); ++i) if (rows[id[i]].used[need[j]]) {
                check(k < 15);
                option[j][k] = i;
                mask |= bit(k++);
                clear[i].entry[j] |= pending;
            }
            initial.entry[j] = mask;
            for (int i = 0; i < int(id.size()); ++i)
                for (int a = 0; a < k; ++a)
                    if ((rows[id[i]].used & rows[id[option[j][a]]].used).any())
                        clear[i].entry[j] |= bit(a);
        }
    }

    void finish() {
        ++counts.halves;
        Used used;
        auto active = rest.all;
        for (int r : path) {
            used |= rows[r].used;
            for (int j : rows[r].cols) active &= ~rest.choices[j];
        }
        List need;
        for (int j : pairs) if (!used[j]) need.push_back(j);
        // Only a 2+3 block can cover a remaining pair union.
        rest.visit(need, int(need.size()), active, [&](const List& part, const auto& left) {
            ++counts.triangles;
            Used covered;
            for (int r : part) covered |= rows[r].used;
            List last;
            for (int j : other) if (!covered[j]) last.push_back(j);
            rest.visit(last, int(last.size()), left, [&](const List&, const auto&) {
                ++counts.answers;
            });
        });
    }

    template<int n>
    void visit(const State& prev, int choice) {
        State v;
        Word dead = 65535, unit = 65535;
        const State& remove = clear[choice];
        // The loop is also valid without OpenMP. The two reductions
        // detect empty domains and locate forced choices respectively.
        #pragma omp simd reduction(min:dead,unit)
        for (int j = 0; j < n; ++j) {
            Word x = prev.entry[j] & ~remove.entry[j];
            v.entry[j] = x;
            dead = std::min(dead, Word(x ^ pending));
            Word f = (x & Word(x-1)) == pending ? Word(j) : Word(65535);
            unit = std::min(unit, f);
        }
        if (!dead) return;
        int j = unit;
        if (unit == 65535) {
            int best = 16;
            for (int k = 0; k < size; ++k) if (v.entry[k]) {
                int m = std::popcount(v.entry[k])-1;
                if (m < best) { j = k; best = m; }
                if (best == 2) break;
            }
            if (j == 65535) { finish(); return; }
        }
        for (Mask a = v.entry[j] & (pending-1); a; a &= a-1) {
            int i = option[j][std::countr_zero(a)];
            path.push_back(id[i]);
            visit<n>(v, i);
            path.pop_back();
        }
    }
    Counts run() {
        // The extra, last clear mask is zero at the root.
        if (size <= 128) visit<128>(initial, int(id.size()));
        else visit<width>(initial, int(id.size()));
        return counts;
    }
};

Counts test(const Seed& seed) {
    List first, last;
    for (int i : live) {
        const auto& row = rows[i];
        if ((row.used & seed.used).any()) continue;
        check(!(row.block & star));
        int k = std::popcount(row.block & seed.side);
        if (k == 5) continue;  // all internal choices on this side are fixed
        if (k >= 3) first.push_back(i);
        else last.push_back(i);
    }
    Cover rest(last);
    return Half(seed, first, rest).run();
}

int group(const Seed& s) { return 4*s.t + 2*(s.side == Y) + s.h; }

// Independently solve the first stage of a sample in every category,
// expanding the selected orbits and checking the individual quadruples.
void compare() {
    std::array<List, 8> groups;
    for (int i = 0; i < int(seeds.size()); ++i) groups[group(seeds[i])].push_back(i);
    for (const auto& g : groups) if (!g.empty()) {
        int i = g[g.size()/2];
        auto s = seeds[i];
        List candidates, need;
        for (int j = 0; j < columns; ++j)
            if (!s.used[j] && std::popcount(quads[j] & s.side) >= 3) need.push_back(j);
        for (int r : live) {
            Mask m = rows[r].block;
            if ((rows[r].used & s.used).none() && (m & ~s.side)
                && std::popcount(m & s.side) >= 3) candidates.push_back(r);
        }
        Cover solver(candidates);
        long long count = 0;
        solver.visit(need, int(need.size()), solver.all, [&](const List& path, const auto&) {
            ++count;
            std::set<Mask> actual;
            for (int r : path) for (Mask b : orbit(rows[r].block))
                for (Mask h = b; h; h &= h-1) {
                    Mask q = b^(h & -h);
                    check(!s.used[qid.at(q)] && actual.insert(q).second);
                }
            for (int j : need) for (Mask q : orbit(quads[j])) check(actual.contains(q));
        });
        auto c = test(s);
        std::cout << "seed " << i << " generic " << count << " fast " << c.halves << '\n';
        check(count == c.halves && !c.answers);
    }
}
} // namespace

int main(int argc, char** argv) {
    generate();
    make_seeds();
    int n = int(seeds.size());
    std::cout << raw << " stars, " << reps << " representatives, " << n << " seeds\n";
    if (argc == 2 && std::string(argv[1]) == "--compare") {
        compare();
        return 0;
    }
    int begin = argc > 1 ? std::stoi(argv[1]) : 0;
    int end = argc > 2 ? std::stoi(argv[2]) : n;
    check(0 <= begin && begin <= end && end <= n);
    std::array<Counts, 8> result{};
    int done = 0;
    #pragma omp parallel for schedule(dynamic)
    for (int i = begin; i < end; ++i) {
        auto c = test(seeds[i]);
        #pragma omp critical
        {
            result[group(seeds[i])].add(c);
            if (++done % 100 == 0) std::cerr << done << "/" << end-begin << '\n';
            if (c.answers) std::cerr << "Solution in seed " << i << '\n';
        }
    }
    std::cout << "t side h  cases halves triangles solutions\n";
    Counts sum;
    for (int i = 0; i < 8; ++i) {
        auto c = result[i];
        if (!c.cases) continue;
        sum.add(c);
        std::cout << i/4 << " " << "XY"[i/2%2] << " " << i%2 << "  " << c.cases
                  << " " << c.halves << " " << c.triangles << " " << c.answers << '\n';
    }
    std::cout << "Total " << sum.cases << " " << sum.halves << " " << sum.triangles
              << " " << sum.answers << std::endl;
    check(sum.cases == end-begin && !sum.answers);
}
