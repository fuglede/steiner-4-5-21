// Verify the positive integer counts in notes/five-blocks.md.
// c++ -std=c++20 -O3 scripts/five_blocks.cpp -o /tmp/check-five
#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace {
using Count = std::int64_t;
using Cells = std::array<unsigned char, 32>;
using Level = std::map<Cells, Count>;

// Counts for the profiles without a private point, in order of increasing
// number of blocks and then in lexicographic order of canonical cell sizes.
constexpr Count prescribed[] = {
    // 3 blocks, 1 entries
    3564,
    // 4 blocks, 13 entries
    15051, 59286, 67729, 100643, 152389, 114480, 14310, 120932, 57158,
    35225, 17612, 35225, 2935,
    // 5 blocks, 467 entries
    502985, 747032, 175574, 1096765, 757405, 871874, 263657, 687022, 882435,
    1602954, 751971, 1310756, 558554, 505290, 2006385, 1472329, 2501914, 1918517,
    3532624, 2450836, 63325, 1432351, 1128068, 709818, 324736, 90776, 422205,
    134106, 1117063, 206686, 259907, 982542, 446047, 937019, 404224, 1009409,
    279912, 427592, 138917, 41849, 944612, 206933, 764568, 441173, 58621,
    38417, 625010, 807587, 677825, 2345697, 1117063, 762658, 393335, 890284,
    290729, 1254678, 2072579, 1034308, 1934353, 1142253, 1408309, 2114737, 725801,
    1084513, 303118, 728303, 926479, 387096, 591382, 2151630, 3755642, 1942378,
    1318714, 3360860, 1829879, 2302374, 1061221, 680211, 2215496, 1023303, 3931726,
    1784880, 893929, 2591236, 2410959, 985617, 189805, 944182, 452709, 904643,
    548469, 958797, 2807616, 777125, 316339, 4797244, 1857411, 1088694, 2721436,
    489731, 1424933, 2044116, 4621161, 1957239, 671443, 3243415, 5200281, 5200281,
    6527157, 2721436, 969569, 1052499, 2432574, 2677416, 2908375, 2648813, 2763595,
    1109912, 706640, 463612, 206239, 425804, 645676, 1900501, 2540228, 936961,
    1770301, 1041494, 974879, 2454048, 17864, 201129, 358244, 1849352, 1612803,
    1720223, 5457605, 2722614, 1913916, 438633, 47768, 162872, 315860, 153647,
    121566, 78385, 30700, 150377, 153561, 13349, 19563, 51738, 5309,
    21387, 583197, 297769, 318740, 269330, 554203, 297785, 32752, 65718,
    288352, 316030, 311000, 96057, 568961, 152935, 283867, 274218, 285183,
    566112, 307782, 155272, 607486, 103895, 21069, 303475, 63573, 114413,
    316793, 525467, 273837, 531288, 145370, 150853, 279214, 264454, 26095,
    34221, 98055, 248221, 114383, 114383, 305376, 15218, 28791, 54273,
    294410, 146559, 150698, 155538, 566103, 293496, 1096701, 525991, 525991,
    513149, 651237, 637914, 1060458, 542684, 120769, 550351, 517965, 386910,
    516060, 67972, 158350, 312324, 306831, 303137, 297290, 511756, 271702,
    276004, 152327, 267067, 273506, 279642, 534661, 277436, 268143, 318218,
    98661, 576834, 512144, 578812, 563510, 1083249, 533144, 462582, 286332,
    494548, 520302, 520333, 272415, 146592, 265137, 40507, 555978, 290698,
    560282, 277753, 118434, 302766, 656935, 160008, 294441, 303849, 321549,
    30487, 626395, 576834, 203036, 292986, 56181, 93906, 298835, 287754,
    149538, 148648, 77656, 77714, 57550, 52946, 10798, 44534, 154470,
    311336, 1062552, 300631, 496065, 529934, 524668, 99841, 322501, 624623,
    276956, 309576, 153587, 297785, 557812, 970931, 1083249, 1060458, 551745,
    637914, 571699, 1073947, 280621, 278720, 480313, 504612, 503218, 277753,
    584572, 305343, 291952, 1011185, 1114201, 530366, 524668, 549249, 51803,
    605569, 104552, 531821, 287424, 151616, 278398, 567426, 919565, 916058,
    930961, 1033977, 481707, 507461, 535632, 310132, 1039797, 575029, 586036,
    506067, 482657, 936782, 146588, 150498, 147721, 596029, 158145, 966665,
    505640, 526380, 292502, 284964, 115417, 280262, 123994, 384721, 105385,
    102267, 283818, 271202, 153567, 55591, 18165, 27612, 6754, 27022,
    27062, 55075, 53367, 27197, 27612, 55511, 115409, 27842, 115884,
    112706, 117359, 116994, 116842, 55272, 26942, 115247, 57891, 27673,
    27582, 116674, 56066, 56057, 13811, 6807, 58021, 27969, 27257,
    13628, 27415, 13490, 55352, 13437, 54637, 27543, 55748, 55669,
    55690, 6772, 1689, 27879, 13805, 27560, 56663, 27611, 56147,
    55571, 117913, 117754, 117475, 117427, 13686, 58079, 57559, 9071,
    4641, 55592, 56028, 4517, 118112, 28100, 56821, 118830, 27366,
    56028, 27498, 117792, 56305, 119378, 118551, 119219, 56781, 125684,
    13754, 3396, 58448, 28464, 13576, 27455, 56385, 27525, 13626,
    56644, 56931, 119900, 119621, 119700, 56696, 58006, 28058, 27753,
    119621, 126583, 56762, 124001, 4519, 3383, 56574, 28058, 56829,
    58105, 1062, 1578, 405, 139, 1580, 1568, 402,
};

void check(bool b) {
    if (!b) throw std::logic_error("failed certificate check");
}

Count times(Count a, Count b) {
    check(a >= 0 && b >= 0 && (!b || a <= std::numeric_limits<Count>::max()/b));
    return a*b;
}

std::vector<Cells> permutations(int r) {
    std::vector<Cells> result;
    std::vector<int> p(r);
    std::iota(p.begin(), p.end(), 0);
    do {
        Cells index{};
        for (int k = 0; k < (1<<r); ++k)
            for (int i = 0; i < r; ++i)
                if (k & (1<<i)) index[k] |= 1<<p[i];
        result.push_back(index);
    } while (std::next_permutation(p.begin(), p.end()));
    return result;
}

struct Profiles {
    int r, size;
    std::vector<Cells> group;
    explicit Profiles(int r) : r(r), size(1<<r), group(permutations(r)) {}

    Cells canonical(const Cells& v) const {
        Cells best = v;
        for (const auto& p : group) {
            for (int i = 1; i < size; ++i) {
                if (v[p[i]] == best[i]) continue;
                if (v[p[i]] < best[i])
                    for (int j = i; j < size; ++j) best[j] = v[p[j]];
                break;
            }
        }
        return best;
    }

    Count multiplicity(const Cells& v) const {
        Count m = 0;
        for (const auto& p : group) {
            int k = 0;
            while (k < size && v[k] == v[p[k]]) ++k;
            if (k == size) ++m;
        }
        for (int k = 1; k < size; ++k)
            for (int j = 2; j <= v[k]; ++j) m = times(m, j);
        return m;
    }

    bool no_private_point(const Cells& v) const {
        for (int i = 1; i < size; i *= 2) if (v[i]) return false;
        return true;
    }

    // Cell counts of all h-sets meeting every listed block in at most 3.
    template<class F>
    void subsets(const Cells& v, int h, F accept) const {
        Cells t{};
        auto visit = [&](auto& self, int k, int remaining) -> void {
            if (k == size) {
                if (remaining) return;
                for (int bit = 1; bit < size; bit *= 2) {
                    int n = 0;
                    for (int j = 0; j < size; ++j) if (bit & j) n += t[j];
                    if (n > 3) return;
                }
                accept(t);
                return;
            }
            for (int x = 0; x <= v[k] && x <= remaining; ++x) {
                t[k] = x;
                self(self, k+1, remaining-x);
            }
        };
        visit(visit, 0, h);
    }
};

// One equation for each parent profile and admissible occupancy of four points.
// The sole term that could introduce a new point is put on the left.
struct Equation {
    Count total;
    Count* fresh = nullptr;
    std::vector<std::pair<Count*, int>> rest;
    void verify(int r, int u) const {
        Count value = total;
        for (auto [x, c] : rest) {
            check(*x > 0);
            // A particular new block can have at most 1/(6-r)
            // of the parent probability.
            check(times(*x, 6-r) <= total);
            Count term = times(*x, c);
            check(value >= term);
            value -= term;
        }
        if (fresh) {
            if (!*fresh) *fresh = value;
            check(*fresh == value && value > 0);
            check(u > 0 && times(value, 6-r) <= times(total, u));
        } else check(value == 0);
    }
};

int certificates = 0, equations = 0;

Level extend(int r, const Level& parent) {
    Profiles old(r-1), next(r);
    Level children;
    std::array<std::vector<Equation>, 22> by_unused;
    for (const auto& [v, count] : parent) {
        // Store pointers to the normalized counts of the possible extensions.
        // Inserting into a std::map does not invalidate these pointers.
        std::map<Cells, Count*> options;
        old.subsets(v, 5, [&](const Cells& b) {
            Cells w{};
            for (int i = 0; i < old.size; ++i) {
                w[i] = v[i]-b[i];
                w[i+old.size] = b[i];
            }
            options[b] = &children[next.canonical(w)];
        });
        old.subsets(v, 4, [&](Cells t) {
            int u = v[0]-t[0];
            Equation e;
            e.total = count;
            for (int j = u+1; j <= v[0]; ++j) e.total = times(e.total, j);
            for (int k = 0; k < old.size; ++k) if (t[k] < v[k]) {
                ++t[k];
                auto it = options.find(t);
                --t[k];
                if (it == options.end()) continue;
                if (k == 0) e.fresh = it->second;
                else e.rest.emplace_back(it->second, v[k]-t[k]);
            }
            by_unused[u].push_back(std::move(e));
        });
    }
    for (auto& [w, count] : children) if (next.no_private_point(w)) {
        check(certificates < int(std::size(prescribed)));
        count = times(next.multiplicity(w), prescribed[certificates++]);
    }
    for (int u = 21; u >= 0; --u)
        for (const auto& e : by_unused[u]) { e.verify(r, u); ++equations; }

    Count sum = 0;
    for (const auto& [w, value] : children) {
        Count m = next.multiplicity(w);
        check(value > 0 && value % m == 0);
        check(value/m <= std::numeric_limits<Count>::max() - sum);
        sum += value/m;
    }
    Count expected = 1;
    for (int i = 1; i <= r; ++i) expected = times(expected, 1198-i)/i;
    check(sum == expected);
    std::cout << r << " blocks: " << children.size() << " profiles, sum " << sum << '\n';
    return children;
}
} // namespace

int main() {
    Level a = {{Cells{21}, 1}};
    for (int r = 1; r <= 5; ++r) a = extend(r, a);
    check(certificates == int(std::size(prescribed)) && equations == 142379);
    std::cout << certificates << " prescribed counts, " << equations
              << " equations verified\n";
}
