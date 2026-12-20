// One-point extension test for the argument in notes/residues.md.
#include <algorithm>
#include <bit>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace {
using Mask = unsigned;
using List = std::vector<int>;
constexpr Mask point(int i) { return 1u << (16-i); }
constexpr Mask field = (1u << 17) - 1;

void check(bool b) {
    if (!b) throw std::logic_error("failed consistency check");
}

int sum(Mask s) {
    int t = 0;
    for (int i = 0; i < 17; ++i) if (s & point(i)) t += i;
    return t % 17;
}

struct Row {
    int low, high, free, ones;
    List vars;
};

struct Solver {
    std::vector<Row> rows;
    std::vector<List> incident;
    List values, trail;
    int triples = 0;
    long long visits = 0;

    explicit Solver(int n) : incident(n), values(n, -1) {}

    void add(int low, int high, const List& vars) {
        check(low >= 0 && low <= high);
        for (int i : vars) incident[i].push_back(int(rows.size()));
        rows.push_back({low, high, int(vars.size()), 0, vars});
    }

    bool put(int i, int v) {
        if (values[i] >= 0) return values[i] == v;
        values[i] = v;
        trail.push_back(i);
        for (int j : incident[i]) {
            auto& r = rows[j];
            --r.free;
            r.ones += v;
        }
        for (int j : incident[i]) {
            const auto& r = rows[j];
            if (r.ones > r.high || r.ones + r.free < r.low) return false;
            if (r.free && (r.ones == r.high || r.ones + r.free == r.low)) {
                int bit = (r.ones < r.high);
                for (int k : r.vars) if (values[k] < 0 && !put(k, bit)) return false;
            }
        }
        return true;
    }

    void undo(std::size_t mark) {
        while (trail.size() > mark) {
            int i = trail.back();
            trail.pop_back();
            for (int j : incident[i]) {
                ++rows[j].free;
                rows[j].ones -= values[i];
            }
            values[i] = -1;
        }
    }

    bool complete() const {
        return trail.size() == values.size() &&
            std::all_of(rows.begin(), rows.end(), [](const Row& r) {
                return r.free == 0 && r.low <= r.ones && r.ones <= r.high;
            });
    }

    bool visit() {
        ++visits;
        int choice = -1, best = 100;
        // Triple rows require exactly one. Prefer rows with five
        // original entries, which have no auxiliary variable.
        for (int j = 0; j < triples; ++j) {
            const auto& r = rows[j];
            if (!r.free) continue;
            int score = r.free + (r.vars.size() == 5 ? 0 : 10);
            if (score < best) {
                best = score;
                choice = j;
                if (best == 2) break;
            }
        }
        if (choice < 0) return complete();
        auto mark = trail.size();
        for (int i : rows[choice].vars) if (values[i] < 0) {
            if (put(i, 1) && visit()) return true;
            undo(mark);
        }
        return false;
    }
};

List through(const std::vector<Mask>& sets, Mask t, int offset = 0) {
    List r;
    for (int i = 0; i < int(sets.size()); ++i)
        if ((sets[i] & t) == t) r.push_back(i + offset);
    return r;
}

void test(int omitted, int special, bool control) {
    Mask u = field ^ point(omitted);
    Mask z = point(special);
    std::vector<Mask> sets[6], blocks, leave, optional;
    for (Mask s = u; s; s = (s-1) & u) {
        int k = std::popcount(s);
        if (k <= 5) sets[k].push_back(s);
    }
    for (Mask s : sets[5]) if (sum(s) == 0) blocks.push_back(s);
    auto degree = [&](Mask t) { return int(through(blocks, t).size()); };
    for (Mask q : sets[4]) if (!degree(q)) leave.push_back(q);
    for (Mask t : sets[3]) if (degree(t) > 4) optional.push_back(t);
    check(int(blocks.size()) == 256 + omitted);
    check(int(leave.size()) == 540 - 5*omitted);
    check(int(optional.size()) == 304 - 8*omitted);
    if (omitted) check(degree(z) == 81);

    int n = int(leave.size());
    Solver solver(n + int(optional.size()));
    for (Mask t : sets[3]) {
        List row = through(leave, t);
        List extra = through(optional, t, n);
        row.insert(row.end(), extra.begin(), extra.end());
        solver.add(1, 1, row);
    }
    solver.triples = int(solver.rows.size());
    for (Mask e : sets[2]) {
        int hi = 27 - degree(e);
        int lo = (e & z) ? hi : std::max(5, hi-1);
        solver.add(lo, hi, through(leave, e));
        solver.add(14-2*hi, 14-2*lo, through(optional, e, n));
    }
    for (Mask p : sets[1]) {
        int h = 107 + (p == z) - degree(p);
        solver.add(h, h, through(leave, p));
        solver.add(105-3*h, 105-3*h, through(optional, p, n));
    }

    if (control) {
        // Restore the omitted label with all its zero-sum blocks.
        for (int i = 0; i < n; ++i)
            check(solver.put(i, sum(leave[i] | point(omitted)) == 0));
        check(solver.complete());
        std::cout << "Control passed for omitted label " << omitted << '\n';
        return;
    }
    if (!omitted) {
        Mask q = point(1) | point(2) | point(3) | point(8);
        List hit = through(leave, q);
        check(hit.size() == 1 && solver.put(hit.front(), 1));
    }
    bool possible = solver.visit();
    std::cout << "Omitted " << omitted << ", nodes " << solver.visits
              << ", extension " << (possible ? "found" : "excluded") << '\n';
    check(!possible);
}
} // namespace

int main() {
    test(0, 0, true);
    test(1, 0, true);
    test(0, 0, false);
    test(1, 5, false);
}
