// Verify bounds on the number of blocks with prescribed sums modulo 21.
// The proof uses only integer inequalities. Floating point suggests weights.
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace {
using Mask = std::uint32_t;
using Count = std::int64_t;
constexpr int points = 21, design = 1197, quads = 5985;
constexpr Mask limit = 1u << points;
using Faces = std::array<int, 5>;
struct Block {
    Mask mask, sum_bit;
    Faces faces;
};
struct Extra { Mask mask; int value; };
#include "data/sum_weights.inc"

void check(bool b) {
    if (!b) throw std::logic_error("failed a certificate check");
}

std::vector<Mask> Q;
std::vector<Block> blocks;
std::vector<int> units;
std::vector<int> index_of(limit, -1);

void initialize() {
    for (int a = 1; a < points; ++a)
        if (std::gcd(a, points) == 1) units.push_back(a);
    for (Mask m = 0; m < limit; ++m) {
        if (std::popcount(m) == 4) {
            index_of[m] = int(Q.size());
            Q.push_back(m);
        }
        if (std::popcount(m) != 5) continue;
        Faces faces;
        int sum = 0, i = 0;
        for (Mask p = m; p; p &= p-1) {
            sum += std::countr_zero(p);
            int q = index_of[m ^ (p & -p)];
            check(q >= 0);
            faces[i++] = q;
        }
        blocks.push_back({m, 1u << (sum % points), faces});
    }
    check(Q.size() == quads && blocks.size() == 20349 && units.size() == 12);
}

Mask image(Mask m, int a, int b) {
    Mask z = 0;
    for (; m; m &= m-1)
        z |= 1u << ((a*std::countr_zero(m) + b) % points);
    return z;
}

template<class T>
T value(const Faces& f, const std::array<T, quads>& y) {
    return y[f[0]] + y[f[1]] + y[f[2]] + y[f[3]] + y[f[4]];
}

void single_sum() {
    // One weight per multiplicative orbit, in least-mask order.
    std::array<Count, quads> y{};
    std::array<bool, quads> filled{};
    int i = 0;
    for (int j = 0; j < quads; ++j) {
        if (filled[j]) continue;
        check(i < int(std::size(weights)));
        for (int a : units) {
            int k = index_of[image(Q[j], a, 0)];
            check(k >= j);
            y[k] = weights[i];
            filled[k] = true;
        }
        ++i;
    }
    check(i == int(std::size(weights)));
    Count bound = std::accumulate(y.begin(), y.end(), Count(0));
    std::vector<Count> bonus(blocks.size());
    for (auto [m, w] : extras) {
        int n = std::popcount(m);
        check(m < limit && w > 0 && (n == 6 || n == 7));
        for (int a : units) {
            auto h = image(m, a, 0);
            bound += (n == 6 ? 1 : 3)*w;
            for (std::size_t j = 0; j < blocks.size(); ++j)
                if (!(blocks[j].mask & ~h)) bonus[j] += w;
        }
    }
    for (std::size_t j = 0; j < blocks.size(); ++j) {
        auto& b = blocks[j];
        check(value(b.faces, y) + bonus[j] >= (b.sum_bit == 1 ? scale : 0));
    }
    check(bound == 59787789 && bound / scale == 597);
    std::cout << "1 residue: weight bound " << bound << "/" << scale
              << ", at most " << bound / scale << " blocks\n";
}

// An exact lower bound on the number of sums outside H. The comparison
// works for arbitrary weights of magnitude at most 10^12.
bool certify(Mask H, const std::array<Count, quads>& w, int target) {
    for (Count a : w) check(-1000000000000LL <= a && a <= 1000000000000LL);
    Count total = std::accumulate(w.begin(), w.end(), Count(0));
    Count in = std::numeric_limits<Count>::lowest(), out = in;
    for (auto& b : blocks) {
        auto& best = (H & b.sum_bit) ? in : out;
        best = std::max(best, value(b.faces, w));
    }
    return out > in && total > design*in + (target-1)*(out-in);
}

// Primal-dual iteration to find a certificate. No convergence or
// numerical accuracy assumption enters certify().
bool find_weights(Mask H, int target) {
    std::vector<double> x(blocks.size(), 1./17), cost;
    for (auto& b : blocks) cost.push_back((H & b.sum_bit) ? 0. : 1.);
    std::array<double, quads> y{}, avg{}, residual;
    std::array<Count, quads> w;
    for (int t = 1; t <= 9000; ++t) {
        residual.fill(1);
        for (std::size_t j = 0; j < blocks.size(); ++j) {
            auto& f = blocks[j].faces;
            double z = std::max(x[j] + .32*(value(f, y)-cost[j]), 0.);
            for (int q : f) residual[q] -= 2*z-x[j];
            x[j] = z;
        }
        for (int q = 0; q < quads; ++q) {
            y[q] += .039*residual[q];
            avg[q] += .03*(y[q]-avg[q]);
        }
        if (t % 50) continue;
        for (int q = 0; q < quads; ++q) {
            if (!(std::abs(avg[q]) < 100.)) return false;
            w[q] = std::llround(avg[q]*1.e10);
        }
        if (certify(H, w, target)) return true;
    }
    return false;
}

void several_sums(int k, int classes, int target) {
    std::vector<bool> seen(limit);
    std::vector<Mask> reps;
    for (Mask m = 0; m < limit; ++m) {
        if (std::popcount(m) != k || seen[m]) continue;
        reps.push_back(m);
        for (int a : units)
            for (int b = 0; b < points; ++b) seen[image(m, a, b)] = true;
    }
    check(int(reps.size()) == classes);
    int ok = 0;
#ifdef _OPENMP
#pragma omp parallel for schedule(dynamic) reduction(+:ok)
#endif
    for (int i = 0; i < classes; ++i)
        if (find_weights(reps[i], target)) ++ok;
    check(ok == classes);
    std::cout << k << " residues: " << ok << " classes, at most "
              << design-target << " blocks\n";
}
} // namespace

int main() {
    initialize();
    single_sum();
    several_sums(2, 3, 471);
    several_sums(3, 10, 349);
    several_sums(4, 33, 236);
    several_sums(5, 94, 136);
    several_sums(6, 245, 58);
    several_sums(7, 497, 17);
}
