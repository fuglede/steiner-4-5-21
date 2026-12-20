// Verify the two involution obstructions in notes/residues.md.
// The labels 1..16 are nonzero residues, 17..21 are the five other points.
#include <algorithm>
#include <bit>
#include <iostream>
#include <map>
#include <stdexcept>
#include <vector>

namespace {
using Mask = unsigned;
using List = std::vector<int>;
constexpr Mask point(int x) { return 1u << (21-x); }
constexpr Mask special = 31;
constexpr Mask opposite = point(1) | point(16);
void check(bool b) {
    if (!b) throw std::logic_error("failed consistency check");
}

struct Cover {
    std::vector<List> options, items;
    List weight, count, used, banned, order, forced;
    int branches = 0;

    int new_item() {
        options.emplace_back();
        return int(options.size()) - 1;
    }

    void new_option(List a) {
        std::sort(a.begin(), a.end());
        a.erase(std::unique(a.begin(), a.end()), a.end());
        for (int i : a) options[i].push_back(int(items.size()));
        items.push_back(a);
    }

    // Only the first ban on an option changes its availability.
    bool take(int r) {
        bool ok = true;
        for (int i : items[r]) used[i] = 1;
        for (int i : items[r]) for (int s : options[i]) {
            if (banned[s]++) continue;
            for (int j : items[s]) {
                --count[j];
                if (used[j]) continue;
                if (count[j] == 1) forced.push_back(j);
                if (count[j] == 0) {
                    ok = false;
                    weight[j] += 3;
                    for (int a : items[s]) ++weight[a];
                }
            }
        }
        return ok;
    }

    void release(int r) {
        for (int i : items[r]) for (int s : options[i])
            if (--banned[s] == 0) for (int j : items[s]) ++count[j];
        for (int i : items[r]) used[i] = 0;
    }

    bool visit() {
        int i = -1;
        // The stack is a hint. Every branch still tries all options
        // for its chosen uncovered item.
        for (auto k = forced.rbegin(); k != forced.rend(); ++k)
            if (!used[*k]) { i = *k; break; }
        if (i < 0) {
            // Favour constraints with few options and a history of conflicts.
            long long best = -1;
            for (int j : order) if (!used[j]) {
                int k = count[j];
                if (!k) return false;
                long long score = (weight[j]+8)*1000LL/(k*k);
                if (score > best) { best = score; i = j; }
            }
            if (i < 0) return true;
            ++branches;
        }
        auto mark = forced.size();
        for (int r : options[i]) if (!banned[r]) {
            if (take(r) && visit()) return true;
            release(r);
            forced.resize(mark);
        }
        return false;
    }

    bool solve() {
        banned.resize(items.size());
        used.resize(options.size());
        weight.resize(options.size(), 1);
        // Tie breaking affects speed only. Defer three-option items.
        for (int pass = 0; pass <= 1; ++pass)
            for (int i = int(options.size())-1; i >= 0; --i)
                if ((options[i].size() == 3) == pass) order.push_back(i);
        for (int i = 0; i < int(options.size()); ++i) {
            count.push_back(int(options[i].size()));
            if (!count[i]) return false;
            if (count[i] == 1) forced.push_back(i);
        }
        return visit();
    }
};

void test(int fixed) {
    auto image = [fixed](Mask s) {
        Mask y = 0;
        for (int x = 1; x <= 21; ++x) if (s & point(x)) {
            int z = x < 17 ? 17-x : x;
            if (x >= 17+fixed) z = 17 + fixed + ((x-17-fixed) ^ 1);
            y |= point(z);
        }
        return y;
    };
    auto rep = [&](Mask s) { return std::max(s, image(s)); };
    // Incidences in the 256 prescribed blocks on the residues.
    std::map<Mask, int> d;
    for (Mask b = 0; b < (1u << 21); b += 32) if (std::popcount(b) == 5) {
        int sum = 0;
        for (int x = 1; x <= 16; ++x) if (b & point(x)) sum += x;
        if (sum % 17 == 0)
            for (Mask t = b; t; t = (t-1) & b) ++d[t];
    }
    Cover cover;
    std::map<Mask, int> item;
    // Uncovered quadruples, followed by extra constraints on pairs
    // and triples that need exactly one mixed block of a given type.
    for (int k : {4, 2, 3}) {
        for (Mask t = (1u << 21)-1; t; --t) {
            if (std::popcount(t) != k || t != rep(t)) continue;
            if (k == 4 && ((t & special) == t || d[t])) continue;
            if (k != 4 && ((t & special) || d[t] != (k == 2 ? 21 : 5))) continue;
            item[t] = cover.new_item();
        }
    }
    for (Mask b = (1u << 21)-1; b; --b) {
        if (std::popcount(b) != 5 || b != rep(b)) continue;
        Mask t = b & ~special;
        int k = std::popcount(t);
        if (k < 2 || k > 4) continue;
        if (k == 2 && d[t] == 22) continue;
        if (k == 3 && d[t] == 4) continue;
        if (k == 4 && d[t]) continue;
        if (std::popcount(b & image(b)) == 4) continue;
        // Relabel the three fixed points so that the two transpositions
        // {1,16}, {20,21} have completion 17.
        Mask four = opposite | point(20) | point(21);
        if (fixed == 3 && (b & four) == four && !(b & point(17))) continue;
        // The remaining independent swaps let us fix the mixed block on
        // {1,2,16} to use the pair {18,20}.
        if (fixed == 3 && t == (opposite | point(2)) &&
            b != (t | point(18) | point(20))) continue;
        List a;
        for (Mask w = b; w; w &= w-1) a.push_back(item.at(rep(b ^ (w & -w))));
        if (k < 4 && item.contains(rep(t))) a.push_back(item.at(rep(t)));
        cover.new_option(a);
    }
    bool found = cover.solve();
    std::cout << fixed << " fixed, " << item.size() << " items, "
              << cover.items.size() << " options, " << cover.branches
              << " branch points, cover " << (found ? "found" : "impossible") << '\n';
    check(!found);
}
} // namespace

int main() {
    test(1);
    test(3);
}
