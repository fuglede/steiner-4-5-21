// Bound overlap with the 21-point restrictions of the projective S(5,6,24)s.
// c++ -std=c++20 -O3 scripts/delete_two.cpp -o /tmp/check-delete-two
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <iostream>
#include <map>
#include <numeric>
#include <set>
#include <stdexcept>
#include <vector>

namespace {
using Mask = std::uint32_t;
using Weight = std::int64_t;
using Perm = std::array<int, 24>;
using List = std::vector<Mask>;
using Vec = std::vector<Weight>;

void check(bool ok) {
    if (!ok) throw std::logic_error("failed verification");
}

constexpr Mask bit(int i) { return Mask(1) << i; }

List subsets(int n, int k) {
    List a;
    for (Mask b = bit(k) - 1; b < bit(n); ) {
        a.push_back(b);
        Mask c = b & -b, d = b + c;
        b = d | (((d ^ b) >> 2) / c);
    }
    return a;
}

List faces(Mask b) {
    List a;
    for (Mask x = b; x; x &= x - 1) a.push_back(b ^ (x & -x));
    return a;
}

std::array<Perm, 2> generators() {
    Perm t{}, s{};
    for (int i = 0; i < 23; ++i) {
        t[i] = (i + 1) % 23;
        if (i) {
            for (int j = 1; j < 23; ++j)
                if (i * j % 23 == 22) s[i] = j;
            check(s[i] != 0);
        }
    }
    t[23] = s[0] = 23;
    s[23] = 0;
    return {t, s};
}
const auto G = generators();

Mask image(Mask b, const Perm& g) {
    Mask a = 0;
    for (; b; b &= b - 1) a |= bit(g[std::countr_zero(b)]);
    return a;
}

void check_flags() {
    using Flag = std::pair<int, Mask>;
    std::vector<Flag> queue = {{23, bit(21) | bit(22)}};
    std::set<Flag> seen(queue.begin(), queue.end());
    for (size_t i = 0; i < queue.size(); ++i) {
        auto [p, b] = queue[i];
        for (auto& g : G) {
            Flag a = {g[p], image(b, g)};
            if (seen.insert(a).second) queue.push_back(a);
        }
    }
    check(queue.size() == 24 * 253);
}

struct Orbits {
    std::map<Mask, int> id;
    std::vector<List> all;
    explicit Orbits(int k) {
        for (Mask b : subsets(24, k)) {
            if (id.contains(b)) continue;
            int m = int(all.size());
            id[b] = m;
            List a = {b};
            for (size_t i = 0; i < a.size(); ++i) {
                for (auto& g : G) {
                    Mask t = image(a[i], g);
                    if (id.emplace(t, m).second) a.push_back(t);
                }
            }
            all.push_back(a);
        }
    }
};

// Exact cover on the seven orbits of five-sets.
std::vector<List> restrictions() {
    Orbits f(5), h(6);
    check(f.all.size() == 7);
    std::vector<Mask> cover(h.all.size());
    for (size_t i = 0; i < h.all.size(); ++i) {
        std::array<int, 7> count{};
        for (auto s : faces(h.all[i][0])) ++count[f.id.at(s)];
        for (int j = 0; j < 7; ++j) {
            if (!count[j]) continue;
            if (count[j] * h.all[i].size() != f.all[j].size()) {
                cover[i] = 0;
                break;
            }
            cover[i] |= bit(j);
        }
    }
    std::vector<List> result;
    std::vector<int> chosen;
    auto visit = [&](auto& self, Mask todo) -> void {
        if (!todo) {
            List old;
            for (auto i : chosen)
                for (auto b : h.all[i])
                    if ((b >> 21) == 4) old.push_back(b ^ bit(23));
            check(old.size() == 1071);
            result.push_back(old);
            return;
        }
        for (size_t i = 0; i < cover.size(); ++i) {
            Mask c = cover[i];
            if ((c & (todo & -todo)) && !(c & ~todo)) {
                chosen.push_back(int(i));
                self(self, todo ^ c);
                chosen.pop_back();
            }
        }
    };
    visit(visit, 127);
    check(result.size() == 6);
    return result;
}

void certify(const List& old) {
    const List rows = subsets(21, 5);
    std::map<Mask, int> id;
    std::vector<std::vector<int>> cells(rows.size());
    Vec target(rows.size());
    constexpr Weight D = 10000000;
    for (auto b : old) {
        target.at(std::lower_bound(rows.begin(), rows.end(), b) - rows.begin()) = D;
        for (auto q : faces(b)) check(id.emplace(q, int(id.size())).second);
        for (int j = 0; j < 21; ++j)
            if (!(b & bit(j))) check(id.emplace(b | bit(j), int(id.size())).second);
    }
    for (auto q : subsets(21, 4)) id.emplace(q, int(id.size()));
    check(id.size() == 5985 + 16 * old.size());
    Vec u(id.size()), v(id.size()), rhs(id.size()), x(rows.size(), D / 17);
    std::vector<int> six;
    for (auto [a, i] : id) {
        if (std::popcount(a) == 6) six.push_back(i);
        else u[i] = i < int(21 * old.size()) ? D / 5 : -3 * D / 10;
    }
    v = u;
    for (size_t i = 0; i < rows.size(); ++i) {
        Mask b = rows[i];
        for (auto q : faces(b)) cells[i].push_back(id.at(q));
        for (int j = 0; j < 21; ++j)
            if (auto t = id.find(b | bit(j)); t != id.end()) cells[i].push_back(t->second);
    }

    // Generate weights by a fixed number of integer primal-dual updates.
    // The proof only needs the verification below, regardless of convergence.
    constexpr int steps = 2000, tail = 500;
    Vec w(id.size()), delta(id.size());
    for (int r = 0; r < steps; ++r) {
        std::fill(rhs.begin(), rhs.end(), -D);
        for (size_t i = 0; i < rows.size(); ++i) {
            Weight a = target[i];
            for (int j : cells[i]) a -= 2 * u[j] - v[j];
            x[i] = std::max<Weight>(0, x[i] + 73 * a / 1000);
            for (int j : cells[i]) rhs[j] += x[i];
        }
        v = u;
        for (size_t j = 0; j < id.size(); ++j) u[j] += 73 * rhs[j] / 1000;
        for (int j : six) u[j] = std::max<Weight>(0, u[j]);
        if (r >= steps - tail)
            for (size_t j = 0; j < id.size(); ++j) w[j] += u[j];
    }
    // Distribute each positive deficit over the five quadruples.
    for (size_t i = 0; i < rows.size(); ++i) {
        Weight a = tail * target[i];
        for (int j : cells[i]) a -= w[j];
        for (int k = 0; k < 5; ++k) {
            int j = cells[i][k];
            delta[j] = std::max(delta[j], (a + 4) / 5);
        }
    }
    for (size_t j = 0; j < id.size(); ++j) w[j] += delta[j];

    // Verify the certificate directly from masks and set containment.
    const std::set<Mask> packing(old.begin(), old.end());
    constexpr Weight unit = tail * D;
    for (auto [a, j] : id) {
        check(std::popcount(a) == 4 || (std::popcount(a) == 6 && w[j] >= 0));
        check(-100 * unit <= w[j] && w[j] <= 100 * unit);
    }
    check(rows.size() == 20349 && packing.size() == 1071);
    for (Mask b : rows) {
        Weight value = 0;
        for (int i = 0; i < 21; ++i) {
            if (auto t = id.find(b ^ bit(i)); t != id.end()) value += w[t->second];
        }
        check(value >= (packing.contains(b) ? unit : 0));
    }
    Weight total = std::accumulate(w.begin(), w.end(), Weight(0));
    check(total < 757 * unit);
    std::cout << total << " / " << unit << " -> at most " << total / unit << '\n';
}
} // namespace

int main() {
    check_flags();
    for (const auto& old : restrictions()) certify(old);
}
