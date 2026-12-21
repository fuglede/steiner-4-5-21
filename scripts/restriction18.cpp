// Regular order-16 actions after three deletions. See notes/restriction18.md.
// Emit orbit representatives for an independent reconstruction in Python.
#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;
using Perm = array<int, 16>;
using Bits = uint64_t;
using List = vector<int>;

// The low two bits label J, the high two label the quotient G/J.
int encode(int a, int b) {
    return ((a & 1) << 2) | ((b & 1) << 3) | ((a & 2) >> 1) | (b & 2);
}
int first(int t) { return ((t >> 2) & 1) + 2*(t & 1); }
int second(int t) { return (t >> 3) + (t & 2); }

int image(int b, const Perm &p) {
    int y = 0;
    for (; b; b &= b-1) y |= 1 << p[countr_zero(unsigned(b))];
    return y;
}

template<class F> void subsets(int b, int k, F visit) {
    for (int u = b; u; u = (u-1)&b)
        if (popcount(unsigned(u)) == k) visit(u);
}

constexpr int pairs_n = 9, triples_n = 35, quads_n = 122;
constexpr int rows = pairs_n + triples_n;
using Degrees = array<int, rows>;

struct Part {
    bitset<quads_n> covered;
    Degrees count{};  // multiplicities in representatives, before orbit scaling
    Part operator+(const Part &v) const {
        Part w;
        w.covered = covered | v.covered;
        for (int i = 0; i < rows; ++i) w.count[i] = count[i]+v.count[i];
        return w;
    }
};

struct Search {
    int twist;
    array<Perm,16> group{};
    vector<Perm> aut;
    array<int,65536> id{};
    array<List,6> reps;
    vector<Part> parts;
    List fives, type311, type221[4], type2111[3];
    int dir[9]{};         // quotient difference of a pair
    List triple[3][4];    // triples with a double, by its J difference and quotient gap
    array<int,16> chosen{};
    int split = 0;
    int need[4]{};
    long long starts = 0, bases = 0, outputs = 0;

    // Data for the last two stages.
    vector<array<int,2>> systems;
    array<Degrees,quads_n> contributions{};
    array<Bits,rows> touch{}, multiple{};
    array<int,2> r{};
    List quads;

    void make_group() {
        for (int i = 0; i < 16; ++i)
            for (int j = 0; j < 16; ++j) {
                int sign = (twist && second(i)%2) ? -1 : 1;
                group[i][j] = encode(first(i)+sign*first(j)+4, second(i)+second(j));
            }
        for (int x = 0; x < 16; ++x) for (int y = 0; y < 16; ++y) {
            Perm f{};
            for (int v = 0; v < 16; ++v) {
                for (int i = 0; i < first(v); ++i) f[v] = group[f[v]][x];
                for (int i = 0; i < second(v); ++i) f[v] = group[f[v]][y];
            }
            Perm sorted = f;
            sort(sorted.begin(), sorted.end());
            bool ok = sorted == group[0];
            for (int i = 0; ok && i < 16; ++i) for (int j = 0; j < 16; ++j)
                if (f[group[i][j]] != group[f[i]][f[j]]) ok = false;
            if (ok) aut.push_back(f);
        }
        assert(aut.size() == (twist ? 32 : 96));
    }

    void make_orbits() {
        id.fill(-1);
        for (int b = 1; b < 65536; ++b) {
            int k = popcount(unsigned(b));
            if (k < 2 || k > 5 || id[b] != -1) continue;
            for (const auto &p : group) id[image(b,p)] = int(reps[k].size());
            reps[k].push_back(b);
        }
        assert(reps[2].size()==9 && reps[3].size()==35 && reps[4].size()==122);
        for (int i = 0; i < 9; ++i) {
            int e = reps[2][i];
            int a = countr_zero(unsigned(e)), b = bit_width(unsigned(e))-1;
            dir[i] = (a^b)>>2;
            assert((i<3) == (dir[i]==0));
        }
        for (int t = 0; t < 35; ++t) {
            int v = reps[3][t], gap = (countr_zero(unsigned(v))^(bit_width(unsigned(v))-1))>>2;
            if (gap) subsets(v, 2, [&](int e){
                if (id[e]<3) triple[id[e]][gap].push_back(9+t);
            });
        }
        for (auto &row : triple) for (int d = 1; d <= 3; ++d) assert(row[d].size()==2);

        for (int b : reps[5]) {
            Part w;
            subsets(b, 4, [&](int q){ w.covered.set(id[q]); });
            if (w.covered.count()!=5) continue;
            // Each quadruple must also have trivial stabilizer.
            bool ok = true;
            subsets(b, 4, [&](int q){
                for (int i = 1; i < 16; ++i) if (image(q,group[i])==q) ok = false;
            });
            if (!ok) continue;
            subsets(b, 2, [&](int e){ ++w.count[id[e]]; });
            subsets(b, 3, [&](int t){ ++w.count[9+id[t]]; });
            parts.push_back(w);
            int i = int(parts.size())-1;
            fives.push_back(b);
            int edges = w.count[0]+w.count[1]+w.count[2];
            if (edges==3) type311.push_back(i);
            else if (edges==2) {
                int d = 0;
                for (int j = 0; j < 4; ++j)
                    if (popcount(unsigned(b >> (4*j))&15u)==2) d ^= j;
                type221[d].push_back(i);
            } else {
                assert(edges==1);
                int j = int(find(w.count.begin(), w.count.begin()+3, 1)-w.count.begin());
                type2111[j].push_back(i);
            }
        }
        assert(parts.size()==216 && type311.size()==48);
    }

    // Work with actual degrees through a fixed representative at the Q stage.
    void prepare_extensions() {
        for (int a : reps[3]) for (int b : reps[3]) if (a<b) {
            bitset<9> e;
            for (int t : {a,b}) subsets(t, 2, [&](int v){ e.set(id[v]); });
            if (e.count()==6 && (e.to_ulong()&7)==0) systems.push_back({a,b});
        }
        assert(systems.size()==16);
        for (int i = 0; i < quads_n; ++i) {
            List orbit;
            for (const auto &p : group) {
                int q = image(reps[4][i],p);
                if (find(orbit.begin(),orbit.end(),q)!=orbit.end()) continue;
                orbit.push_back(q);
                for (int k : {2,3}) subsets(q,k,[&](int v){
                    if (v==reps[k][id[v]]) ++contributions[i][(k==2 ? 0 : 9)+id[v]];
                });
            }
            for (int x : contributions[i]) assert(x<=2);
        }
    }

    void choose_quads(Bits avail, Bits taken, Degrees lo, Degrees hi) {
        for (int h = 0; h < rows; ++h) {
            if (hi[h]<0) return;
            if (!hi[h]) avail &= ~touch[h];
            if (hi[h]==1) avail &= ~multiple[h];
        }
        int best = 1000;
        Bits pivot = 0;
        for (int h = 0; h < rows; ++h) if (lo[h]>0) {
            Bits a = avail&touch[h], b = avail&multiple[h];
            int slack = popcount(a)+popcount(b)-lo[h];
            if (slack<0) return;
            if (slack<best) {
                best = slack;
                Bits z = b ? b : a;
                pivot = z & -z;
            }
        }
        if (!pivot) {
            // Pair degrees are exact. No further quadruple can be added.
            ++outputs;
            cout << twist;
            for (int i : chosen) cout << ' ' << fives[i];
            cout << ' ' << r[0] << ' ' << r[1];
            for (; taken; taken &= taken-1)
                cout << ' ' << reps[4][quads[countr_zero(taken)]];
            cout << '\n';
            return;
        }
        choose_quads(avail^pivot,taken,lo,hi);
        const auto &v = contributions[quads[countr_zero(pivot)]];
        for (int h = 0; h < rows; ++h) lo[h] -= v[h], hi[h] -= v[h];
        choose_quads(avail^pivot,taken|pivot,lo,hi);
    }

    void extend(const Part &s) {
        ++bases;
        quads.clear();
        touch.fill(0);
        multiple.fill(0);
        for (int i = 0; i < quads_n; ++i) if (!s.covered[i]) {
            Bits b = Bits(1)<<quads.size();
            quads.push_back(i);
            for (int h = 0; h < rows; ++h) {
                if (contributions[i][h]) touch[h] |= b;
                if (contributions[i][h]==2) multiple[h] |= b;
            }
        }
        assert(quads.size()==42);
        for (int m = 0; m < 3; ++m) {
            Degrees lo{}, hi{};
            for (int h = 0; h < 9; ++h)
                lo[h] = hi[h] = 33-(h==m)-(h>=3)-(h<3 ? 2 : 1)*s.count[h];
            for (int h = 9; h < rows; ++h) {
                lo[h] = 6-s.count[h];
                hi[h] = min(2,lo[h]+1);
                subsets(reps[3][h-9],2,[&](int v){ if (id[v]==m) hi[h] = lo[h]; });
            }
            for (auto u : systems) {
                r = u;
                Degrees a = lo, b = hi;
                for (int t : r) --a[9+id[t]], b[9+id[t]]=0;
                choose_quads((Bits(1)<<quads.size())-1,0,a,b);
            }
        }
    }

    // Choose 2111 orbits separately for each direction in J. An orbit
    // of one direction never covers a triple doubled in another direction.
    void complete(int h, int n, int start, const Part &s) {
        if (h==3) {
            assert(n==16);
            for (int i = 3; i < 9; ++i)
                if (s.count[i] > 22 || s.count[i] < (dir[i]==split ? 20 : 22)) return;
            for (int t = 9; t < rows; ++t)
                if (s.count[t]<4 || s.count[t]>6) return;
            extend(s);
            return;
        }
        if (s.count[h]>10) return;
        if (s.count[h]==10) {
            for (int d = 1; d <= 3; ++d) for (int t : triple[h][d])
                if (s.count[t]<4 || s.count[t]>6) return;
            complete(h+1,n,0,s);
            return;
        }
        for (int k = start; k < int(type2111[h].size()); ++k) {
            int i = type2111[h][k];
            if ((parts[i].covered&s.covered).any()) continue;
            chosen[n] = i;
            complete(h,n+1,k+1,s+parts[i]);
        }
    }

    void doubles(int d, int n, int start, const Part &s) {
        while (d<=3 && need[d]==0) ++d, start=0;
        if (d==4) {
            assert(n==10);
            for (int i = 0; i < 3; ++i) for (int a = 1; a <= 3; ++a) {
                int z = 10-s.count[i];
                for (int t : triple[i][a]) z += s.count[t];
                if (z<8 || (a==split && z!=8)) return;
            }
            complete(0,n,0,s);
            return;
        }
        --need[d];
        for (int k = start; k < int(type221[d].size()); ++k) {
            int i = type221[d][k];
            if ((parts[i].covered&s.covered).any()) continue;
            chosen[n] = i;
            doubles(d,n+1,k+1,s+parts[i]);
        }
        ++need[d];
    }

    void triples(int n, int start, const Part &s) {
        if (n<4) {
            for (int k = start; k < int(type311.size()); ++k) {
                int i = type311[k];
                if ((parts[i].covered&s.covered).any()) continue;
                chosen[n] = i;
                triples(n+1,k+1,s+parts[i]);
            }
            return;
        }
        array<int,5> key{};
        for (int i = 0; i < 4; ++i) key[i+1] = fives[chosen[i]];
        for (split = 1; split <= 3; ++split) {
            key[0] = split;
            bool least = true;
            for (const Perm &p : aut) {
                array<int,5> a{};
                a[0] = p[4*split]>>2;
                for (int j = 1; j <= 4; ++j) a[j] = reps[5][id[image(key[j],p)]];
                sort(a.begin()+1,a.end());
                if (a<key) { least=false; break; }
            }
            if (!least) continue;
            ++starts;
            for (int i = 1; i <= 3; ++i) need[i] = i!=split;
            for (int j = 1; j <= 4; ++j) {
                int gap = 0;
                for (int a = 0; a < 4; ++a)
                    if (popcount(unsigned(key[j]>>(4*a))&15u)==1) gap ^= a;
                ++need[gap];
            }
            doubles(1,4,0,s);
        }
    }

    void run(int kind) {
        twist=kind;
        make_group();
        make_orbits();
        prepare_extensions();
        triples(0,0,Part{});
        cerr << "Twist " << twist << ": " << starts << " starts, " << bases
             << " bases, " << outputs << " combined quadruple families.\n";
    }
};

int main() {
    for (int twist : {0,1}) {
        Search s;
        s.run(twist);
    }
}
