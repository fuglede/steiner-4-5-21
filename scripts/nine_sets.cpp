// Integer certificates for the seven-set bounds in notes/nine-sets.md.
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <unordered_map>
#include <vector>

namespace {
using Mask = unsigned;
using Key = std::uint64_t;
using List = std::vector<Mask>;
using Stats = std::array<std::int64_t,10>;

void check(bool ok) {
    if (!ok) throw std::logic_error("failed certificate check");
}

struct Type {
    List triples;
    std::vector<int> values;  // eligible four-set orbits, least mask first
};

constexpr Stats simple = {560,-316,72,156,88,4,-57,-80,-19,19};
constexpr Stats weights = {42131, 11569, -90923, 22308, 89807, 151970, 174611, -440806, -124117, -144759};
const Type types[] = {
    {{},
     {-20287}},
    {{224},
     {10106, -5347, -9569}},
    {{224, 28},
     {3390, -13091, -11584, -6862}},
    {{224, 152},
     {-6813, -4309, -18045, -7564, -8189, 51754, 2689, 8532}},
    {{224, 152, 7},
     {11075, -755, 891, 16040, -1121, 8033}},
    {{224, 152, 70},
     {-15847, -8368, -3452, -21243, -8536, -4766, 36722, -9380, -1520,
      -7305, -5891, -2673, 6659, 4405}},
    {{224, 152, 134},
     {-12080, -1659, -15523, -13155, -15194, 21408}},
    {{224, 152, 84},
     {-34323, 7401, 12465, -19379, 34332, -422, -1465, 4801, 12528,
      32577, 12033}},
    {{224, 152, 84, 35},
     {-25841, -18270, -12944, -9427, -8416, 72635, 13141, 13881, -19425,
      -23310, 8949, 19200, -7144, -497, 44170, 30143, -32646, 10628,
      29932, -78}},
    {{224, 152, 70, 21},
     {-7932, -2497, -10211, -4848, 13276, -969, 51561, 1810, 20556,
      35146}},
    {{224, 152, 131, 84},
     {-24761, 4649, 6894, -17853, 2551, -32291, 33623, -7505, -4753,
      -11500, -12390, -3134, -7013, -23196, -22297, -6282, -19589, 2498,
      -19266, -3177}},
    {{224, 152, 84, 42},
     {-10427, 8777, 4877, 2031, 30958, -822, 17482, 24420, 46032,
      -5737, -2484, -6914, -17079, 49199, 50417, 14891, 7761}},
    {{224, 152, 84, 50},
     {-39587, 34682, 47958, -23130, -282, -19500, -5433, 23085, 681,
      29635, -25251, -16186, 22587, 9031}},
    {{224, 152, 84, 44},
     {-28705, 32852, 35455, -41088, 68054}},
    {{224, 152, 84, 42, 7},
     {-13466, -1180, 18681, 7034, 28085, -38315, -11142, 15128, -19307,
      -16812, 19, -28414, 20652, -33903, 681}},
    {{224, 152, 84, 50, 13},
     {57210, 62624, -24413, -23590, -20673, 53991, -62618, -8798, -16961,
      -17013, -52304, -3781, -11603, -19470, 2842, -47459, 6609, -24178,
      -27327, -23601, -89977, -35340, -24495, -10343, -43086, 7188}},
    {{224, 152, 131, 84, 44},
     {8616, -26351, 397, -44840, 20061, -12286, -31653, 94632, -45454,
      28818, -12378, -41831}},
    {{224, 152, 84, 42, 37},
     {23107, 4571, 4648, 11036, -1043, 10248, 5844, 14943, 3424,
      -8556, 48778, 9393, 22253, -18410, 54723, 1010, 23195, 6788,
      -19883, -737, -5977, -3548, -6563, -14045, 6309}},
    {{224, 152, 84, 73, 50},
     {-22610, 12410, 20572, 9369, -9851, 19924, 11511, -22093, -2364,
      -22707, 30981, 29053, 61838, -25450, -3724, -28915, -28729, -8020,
      -1971, -11273, 18651, -17364, 26938, -34700, 13722}},
    {{224, 152, 84, 50, 14},
     {38087, -15179, -66618, -32806, 12224, 62284, -32200}},
    {{224, 152, 84, 50, 44},
     {-46044, 20586, 65625, 65221, 27211, 2242, 15065, -46432, 230,
      46013, 99876, 55133}},
    {{224, 152, 84, 73, 50, 7},
     {-7433, 20766, -27456, -47139, -60170, -49977, -41768, 37323, 58348,
      -33192, 7702, -24893, -54791, -92685, -2687, -4806, -58744, -50835,
      -26238, -29756, -40851, 25046}},
    {{224, 152, 131, 84, 50, 44},
     {-41704, 27715, -19, 94345, 7490, -19008, 41046, 29087, -67207,
      -8193, -54272, -28855, 11215, 14331, 17960, -67348, 39544, 44195,
      56477, 97964, 64147, 79439, -79870, -99959, -21991}},
    {{224, 152, 84, 42, 37, 19},
     {-18570, 56364, -65223, 3288, 1676, 4403, -9260}},
    {{224, 152, 84, 73, 50, 14},
     {28857, 20405, 26618, 18929, 60388, 29285, -1789, 3526, 71202,
      28569, -18182, 50211, 39524, 28888, 59246, 31846, -16246, -38279,
      93879, 43348, 46041, 20354}},
    {{224, 152, 84, 73, 50, 44},
     {22498, 87462, 74042, 25231, 24490, -9660, -15749, -56372, -42243,
      -101487}},
    {{224, 152, 84, 74, 50, 44},
     {-4869, -20270, 93305, -31828, 349257, 40969, 64717}},
    {{224, 152, 131, 84, 73, 50, 44},
     {25285, 65980, 71642, 20891, 21552, -82775, -105620, 44866, -25241,
      -12082, -65833, 55020}},
    {{224, 152, 133, 84, 74, 50, 44},
     {83893, 57165, -26796, 8368, -61107, -15944, 223302, -29819, -31048}},
    {{224, 152, 84, 73, 50, 37, 14},
     {9424, 87854, 20118, -43176, -32921, -38185, 97035, 47145, 188803}},
    {{224, 152, 134, 84, 74, 50, 44},
     {-155568, -28797}},
    {{224, 152, 131, 84, 73, 50, 37, 14},
     {-40324, 195150}},
};

constexpr int count = std::size(types);
constexpr Stats constants = {203490,670320,191520,670320,47880,287280,191520,0,0,0};
constexpr Stats slopes = {0,0,0,0,-3,-6,0,14,12,8};

std::int64_t dot(const Stats &x, const Stats &y) {
    return std::inner_product(x.begin(),x.end(),y.begin(),std::int64_t(0));
}

Stats stats(const List &h) {
    Stats s{};
    s[0]=1;
    s[1]=h.size();
    for (Mask a:h) for (Mask b:h) if (a<b) {
        ++s[(a&b) ? 3 : 2];
        for (Mask c:h) if (b<c) {
            int k=bool(a&b)+bool(a&c)+bool(b&c);
            check(k>=1);
            if (!(a&b&c)) ++s[k+3];
            else {
                ++s[7];
                for (Mask d:h) if (d!=a && d!=b && d!=c) {
                    int r=bool(a&d)+bool(b&d)+bool(c&d);
                    check(!(a&b&c&d) && r>=2);
                    ++s[6+r];
                }
            }
        }
    }
    return s;
}

struct Label {
    int type, perm;
};
using Perm = std::array<Mask,256>;
std::vector<Perm> perms;
std::unordered_map<Key,Label> lookup;
Key one[256];                 // one bit per triple
std::int64_t base[count];     // score before the incident four-sets
int value[count][256];

bool eligible(const List &h, Mask q) {
    for (Mask t:h) if ((t&q)==t) return false;
    return true;
}

void setup() {
    int k=0;
    for (Mask t=0; t<256; ++t) if (std::popcount(t)==3) one[t]=Key(1)<<k++;
    check(k==56);
    std::array<int,8> p={0,1,2,3,4,5,6,7};
    do {
        Perm a{};
        for (Mask t=1; t<256; ++t)
            a[t]=a[t&(t-1)]|(1u<<p[std::countr_zero(t)]);
        perms.push_back(a);
    } while (std::next_permutation(p.begin(),p.end()));

    int num=0;
    for (int i=0; i<count; ++i) {
        const auto &h=types[i].triples;
        Key id=0;
        for (Mask t:h) {
            check(t<256 && one[t] && !(id&one[t]));
            for (Mask u:h) if (t!=u) check(std::popcount(t&u)<=1);
            id|=one[t];
        }
        check(i==0 ? h.empty() : types[i-1].triples.size()<=h.size());
        std::vector<int> group;
        for (int j=0; j<int(perms.size()); ++j) {
            Key w=0;
            for (Mask t:h) w|=one[perms[j][t]];
            if (w==id) group.push_back(j);
            check(lookup.emplace(w,Label{i,j}).first->second.type==i);
        }
        auto s=stats(h);
        check(dot(s,simple)>=0);
        base[i]=dot(s,weights);
        bool assigned[256]={};
        int j=0;
        for (Mask q=0; q<256; ++q) if (std::popcount(q)==4 && eligible(h,q)) {
            if (!assigned[q]) {
                int w=types[i].values.at(j++);
                for (int g:group) {
                    Mask r=perms[g][q];
                    assigned[r]=true;
                    value[i][r]=w;
                }
            }
            base[i]-=value[i][q];
        }
        check(j==int(types[i].values.size()));
        num+=j;
    }
    // Prove exhaustiveness by closure under adjoining a triple.
    for (auto &row:types) {
        Key id=0;
        for (Mask t:row.triples) id|=one[t];
        for (Mask t=0; t<256; ++t) if (one[t]) {
            bool ok=true;
            for (Mask u:row.triples) if (std::popcount(t&u)>1) ok=false;
            if (ok) check(lookup.contains(id|one[t]));
        }
    }
    // Convert maps from a representative into maps to a representative.
    for (auto &a:perms) {
        Perm inv;
        for (Mask t=0; t<256; ++t) inv[a[t]]=t;
        a=inv;
    }
    std::cout << count << " types, " << lookup.size() << " labelled systems, "
              << num << " weights\n";
}

// Deleting bit z and shifting higher bits down gives labels 0 through 7.
Mask omit(Mask x, int z) {
    return (x&((1u<<z)-1)) | ((x>>(z+1))<<z);
}

// Enumerate partial quadruple systems on 9 points with a maximum
// degree vertex at 8. Its link is one of the checked triple systems.
struct Verify {
    int max_degree,degree[9]={};
    Key link[9]={};
    List chosen,options;
    long long tested=0;
    std::int64_t least=INT64_MAX;

    void change(Mask q, int sign) {
        for (Mask f=q; f; f&=f-1) {
            int z=std::countr_zero(f);
            degree[z]+=sign;
            link[z]^=one[omit(q,z)];
        }
    }
    void visit(int start) {
        std::int64_t total=0;
        for (int z=0; z<9; ++z) {
            auto [i,j]=lookup.at(link[z]);
            total+=base[i];
            for (Mask q:chosen) if (!(q>>z&1)) {
                Mask t=perms[j][omit(q,z)];
                total+=13LL*value[i][t];
            }
        }
        check(total>=0);
        least=std::min(total,least);
        ++tested;
        if (4*(chosen.size()+1)>9u*max_degree) return;
        for (int i=start; i<int(options.size()); ++i) {
            Mask q=options[i];
            bool ok=true;
            for (Mask f=q; f; f&=f-1)
                if (degree[std::countr_zero(f)]>=max_degree) ok=false;
            for (Mask r:chosen) if (std::popcount(q&r)>=3) { ok=false; break; }
            if (!ok) continue;
            chosen.push_back(q);
            change(q,1);
            visit(i+1);
            change(q,-1);
            chosen.pop_back();
        }
    }
    void run(const List &h) {
        max_degree=int(h.size());
        options.clear();
        for (Mask q=0; q<256; ++q)
            if (std::popcount(q)==4 && eligible(h,q)) options.push_back(q);
        for (Mask t:h) {
            chosen.push_back(t|256);
            change(t|256,1);
        }
        visit(0);
        for (Mask t:h) change(t|256,-1);
        chosen.clear();
    }
};

void bound(const Stats &w, int answer) {
    auto a=dot(w,constants), b=-dot(w,slopes);
    check(a>0 && b>0 && a/b==answer);
    std::cout << a << " / " << b << " -> " << a/b << '\n';
}
} // namespace

int main() {
    setup();
    bound(simple,10066);
    Verify v;
    for (auto &row:types) v.run(row.triples);
    std::cout << v.tested << " visits, minimum score " << v.least << '\n';
    check(v.tested==939168 && v.least==3);
    bound(weights,9526);
}
