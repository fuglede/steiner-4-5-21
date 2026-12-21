// Order seven, a point orbit receiving no tags. See notes/order-seven.md.
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {
using U = unsigned;
using K = std::uint64_t;
using Vec = std::array<int,3>;
using Five = std::array<int,5>;
using Degrees = std::array<signed char,49>;
using std::vector;
using std::popcount;
using std::countr_zero;
constexpr K all_cells = (K(1)<<63)-1;
constexpr K all_fans = (K(1)<<35)-1;

void check(bool b) {
    if (!b) throw std::logic_error("failed consistency check");
}
U roll(U a, int t) { return ((a<<t)|(a>>(7-t))) & 127; }
K bit(int i) { return K(1)<<i; }
int diff(int a, int b) { return (a+7-b)%7; }
int code(Vec v) { return v[0]*100+v[1]*10+v[2]; }
int field(K f, int i) { return (f>>(7*i))&127; }

// One shape per orbit of triples, respectively quadruples, in a cycle.
constexpr U tri[] = {7, 11, 19, 35, 21};
constexpr U quad[] = {15, 23, 39, 27, 43};
struct Label { int index, shift; };
Label triple[128], four[128], pair_lab[128];
U edge[21];
vector<U> subpairs[128];

void prepare() {
    for (int i=0; i<5; ++i) for (int t=0; t<7; ++t) {
        triple[roll(tri[i],t)] = {i,t};
        four[roll(quad[i],t)] = {i,t};
    }
    for (int d=0; d<3; ++d) for (int t=0; t<7; ++t) {
        U p = edge[7*d+t] = roll(1|(2<<d),t);
        pair_lab[p] = {d,t};
        for (U m=0; m<128; ++m) if ((m&p)==p) subpairs[m].push_back(p);
    }
    for (U m=0; m<128; ++m) {
        if (popcount(m)==3) check(roll(tri[triple[m].index],triple[m].shift)==m);
        if (popcount(m)==4) check(roll(quad[four[m].index],four[m].shift)==m);
    }
}

// Blocks on X,Y with strictly more points of X. The bit sets record
// covered 3X+Y quadruples (shape and offset), and covered 2X+2Y cells
// (two pair distances and offset of the second start from the first).
struct Half {
    K fans=0, cells=0;
    Vec inside{}, outside{};    // degrees of a pair in X, respectively Y
    Degrees deg{};             // XY, XXY, XYY, by distance then offset

    void add(const Half &r) {
        fans |= r.fans;
        cells |= r.cells;
        for (int i=0; i<3; ++i) {
            inside[i]+=r.inside[i];
            outside[i]+=r.outside[i];
        }
        for (int i=0; i<49; ++i) deg[i]+=r.deg[i];
    }
    bool fits(const Half &r) const {
        return !(fans&r.fans) && !(cells&r.cells);
    }
};

Half orbit(U x, U y) {
    Half r;
    for (U p=x; p; p=(p-1)&x) if (popcount(p)==3) {
        auto [i,a] = triple[p];
        for (U v=y; v; v&=v-1)
            r.fans |= bit(7*i+diff(countr_zero(v),a));
    }
    for (U p:subpairs[x]) {
        auto [d,a] = pair_lab[p];
        ++r.inside[d];
        for (U v=y; v; v&=v-1)
            ++r.deg[7+7*d+diff(countr_zero(v),a)];
        for (U q:subpairs[y]) {
            auto [e,b] = pair_lab[q];
            r.cells |= bit(21*d+7*e+diff(b,a));
        }
    }
    for (U q:subpairs[y]) {
        auto [e,b] = pair_lab[q];
        ++r.outside[e];
        for (U u=x; u; u&=u-1)
            ++r.deg[28+7*e+diff(b,countr_zero(u))];
    }
    for (U u=x; u; u&=u-1) for (U v=y; v; v&=v-1)
        ++r.deg[diff(countr_zero(v),countr_zero(u))];
    check(popcount(r.fans)+popcount(r.cells)+(popcount(x)==4)==5);
    return r;
}

// Reverse the coordinate order and add s to the point labels of the
// old first cycle. Only cells and mixed degrees need to be transformed.
Half reverse_half(const Half &r, int s) {
    Half z;
    z.inside=r.outside;
    z.outside=r.inside;
    for (K f=r.cells; f; f&=f-1) {
        int i=countr_zero(f);
        z.cells |= bit(21*(i/7%3)+7*(i/21)+diff(s,i%7));
    }
    for (int t=0; t<7; ++t) {
        int b=diff(s,t);
        z.deg[b]=r.deg[t];
        for (int d=0; d<3; ++d) {
            z.deg[7+7*d+b]=r.deg[28+7*d+t];
            z.deg[28+7*d+b]=r.deg[7+7*d+t];
        }
    }
    return z;
}

// A two-cycle union has pair degrees 8..15 and triple degrees 2..5.
bool combine(const Half &p, const Half &reversed, Degrees &v) {
    if (p.cells & reversed.cells) return false;
    bool ok=true;
    for (int i=0; i<7; ++i) {
        v[i]=p.deg[i]+reversed.deg[i];
        ok &= v[i]>=8 && v[i]<=15;
    }
    if (!ok) return false;
    for (int i=7; i<49; ++i) {
        v[i]=p.deg[i]+reversed.deg[i];
        ok &= v[i]>=2 && v[i]<=5;
    }
    return ok;
}

// Normalize the first tag to offset zero. For the B->A tags we can
// also choose the smallest image under all common multipliers.
struct Tags {
    Five at{-1,-1,-1,-1,-1};
    Half p;
    U mask() const {
        U m=0;
        for (int i=0; i<5; ++i) if (at[i]>=0) m|=1u<<i;
        return m;
    }
    bool representative() const {
        for (int u=2; u<=6; ++u) {
            Five im{-1,-1,-1,-1,-1};
            U m=0;
            for (int i=0; i<5; ++i) if (at[i]>=0) {
                U a=0;
                for (U f=quad[i]; f; f&=f-1) a|=1u<<(u*countr_zero(f)%7);
                auto [j,t]=four[a];
                im[j]=diff(u*at[i]%7,t);
                m|=1u<<j;
            }
            int base=im[countr_zero(m)];
            for (int &a:im) if (a>=0) a=diff(a,base);
            if (m<mask() || (m==mask() && im<at)) return false;
        }
        return true;
    }
};
vector<Tags> tags(U mask) {
    vector<Tags> v(1);
    for (int i=0; i<5; ++i) if ((mask>>i)&1) {
        vector<Tags> w;
        for (auto &z:v) for (int t=0; t<(z.p.fans?7:1); ++t) {
            Half r=orbit(quad[i],1u<<t);
            if (!z.p.fits(r)) continue;
            Tags q=z;
            q.at[i]=t;
            q.p.add(r);
            w.push_back(q);
        }
        v.swap(w);
    }
    return v;
}

// Select disjoint pairs from the available offsets for each shape.
void fill_pairs(const Half &h, const Five &counts, int i, int start,
                vector<Half> &out) {
    while (i<5 && !counts[i]) ++i;
    if (i==5) {
        out.push_back(h);
        return;
    }
    Five f=counts;
    --f[i];
    for (int j=start; j<21; ++j) {
        Half r=orbit(tri[i],edge[j]);
        if (!h.fits(r)) continue;
        Half q=h;
        q.add(r);
        fill_pairs(q,f,i,f[i]?j+1:0,out);
    }
}

vector<Half> low_side(int r) {
    vector<Half> out;
    for (auto &g:tags(31)) for (U m=0; m<32; ++m) if (popcount(m)==r) {
        Five f;
        for (int t=0; t<5; ++t) f[t]=1-((m>>t)&1);
        fill_pairs(g.p,f,0,0,out);
    }
    return out;
}

// At a fixed pair {0,d} the opposite triples form a partial Steiner
// triple system. Together with the fan test this gives a very small list.
using Groups = std::array<vector<Half>,8>;
void grow(const Half &h, const vector<Half> &one, int start, int n, Groups &g) {
    check(n<=7);
    g[n].push_back(h);
    for (int j=start; j<int(one.size()); ++j) if (h.fits(one[j])) {
        Half q=h;
        q.add(one[j]);
        grow(q,one,j+1,n+1,g);
    }
}
vector<Half> high_side(int n) {
    Groups g[3];
    for (int d=0; d<3; ++d) {
        vector<Half> one;
        for (U a=0; a<128; ++a) if (popcount(a)==3)
            one.push_back(orbit(a,edge[7*d]));
        grow({},one,0,0,g[d]);
        check(g[d][7].empty());
    }
    vector<Half> out;
    for (int i=0; i<=6; ++i) for (int j=0; j<=6; ++j) {
        int k=n-i-j;
        if (k<0 || k>6) continue;
        const vector<Half> *a[]={&g[0][i],&g[1][j],&g[2][k]};
        std::sort(a,a+3,[](auto x,auto y){ return x->size()<y->size(); });
        for (auto &r:*a[0]) for (auto &s:*a[1]) if (!(r.fans&s.fans)) {
            K fans=r.fans|s.fans;
            for (auto &t:*a[2]) if (!(fans&t.fans)) {
                Half q=r;
                q.add(s);
                q.add(t);
                out.push_back(q);
            }
        }
    }
    return out;
}

int shapes(K unused) {
    int m=0;
    for (int i=0; i<5; ++i) {
        int n=popcount(U(field(unused,i)));
        if (n!=1 && n!=3) return -1;
        if (n==3) m|=1<<i;
    }
    return m;
}

// A signature encodes seven counts in base 8. Rotation by s adds s to
// every offset. The 9-term signatures cannot be constant.
constexpr int mask21=(1<<21)-1;
int rotate(int a, int s) {
    return (a>>(21-3*s))|((U(a)<<(3*s))&mask21);
}
int canonical(int a) {
    int t=0;
    for (int i=1; i<7; ++i) if (rotate(a,i)<rotate(a,t)) t=i;
    return t;
}
int signature(const Degrees &d) {
    int k=0;
    for (int i=0; i<7; ++i) k|=(15-d[i])<<(3*i);
    return k;
}

struct Side {
    K unused;
    Degrees deg;
    int other, need, sig;
};
using Sides = std::array<vector<Side>,32>;

struct TwoSides {
    Sides ab, cb;
    void build(const vector<Tags> &ba, const vector<Half> &bc,
               const vector<Half> &high_a, const vector<Half> &high_c) {
        int n_ab=0,n_cb=0;
        bool possible[1000]={};
        for (auto &tag:ba) {
            Half q=reverse_half(tag.p,0);
            for (auto &p:high_a) {
                Degrees deg;
                if (!combine(p,q,deg)) continue;
                Vec need;
                for (int d=0; d<3; ++d) need[d]=15-q.outside[d]-p.outside[d];
                if (*std::min_element(need.begin(),need.end())<0 ||
                    *std::max_element(need.begin(),need.end())>6) continue;
                int a=shapes(all_fans^p.fans);
                check(a>=0 && popcount(U(a))==1);
                ab[a].push_back({all_fans^p.fans,deg,0,code(need),signature(deg)});
                possible[code(need)]=true;
                ++n_ab;
            }
        }
        vector<Half> rev;
        for (auto &b:bc) rev.push_back(reverse_half(b,0));
        for (auto &p:high_c) {
            if (!possible[code(p.outside)]) continue;
            int a=shapes(all_fans^p.fans);
            if (a<0) continue;
            check(popcount(U(a))==2);
            for (auto &q:rev) {
                Degrees deg;
                if (!combine(p,q,deg)) continue;
                cb[a].push_back({all_fans^p.fans,deg,code(q.inside),
                                 code(p.outside),signature(deg)});
                ++n_cb;
            }
        }
        std::cout << "  AB " << n_ab << "  CB " << n_cb << '\n';
    }
};

struct Centre {
    int i, j, s, bc;
    K missing;
};
struct Centres {
    vector<Half> x=low_side(1), y=low_side(2);
    vector<vector<Centre>> joins;
    Centres(): joins(y.size()) {
        int count=0;
        for (int j=0; j<int(y.size()); ++j) for (int s=0; s<7; ++s) {
            Half q=reverse_half(y[j],s);
            for (int i=0; i<int(x.size()); ++i) {
                const Half &p=x[i];
                Vec bc;
                bool ok=true;
                for (int d=0; d<3; ++d) {
                    // There are no 3B+2A blocks. A pair in C can have
                    // at most two of the 3B+2C orbits.
                    ok &= p.inside[d]+q.inside[d]==15;
                    bc[d]=15-p.outside[d]-q.outside[d];
                    ok &= bc[d]>=0 && bc[d]<=2;
                }
                Degrees deg;
                if (!ok || !combine(p,q,deg)) continue;
                check(bc[0]+bc[1]+bc[2]==2);
                K missing=all_cells^(p.cells|q.cells);
                check(popcount(missing)==42);
                joins[j].push_back({i,j,s,code(bc),missing});
                ++count;
            }
        }
        std::cout << "AC halves " << x.size() << " and " << y.size()
                  << ", compatible triples of indices and shift " << count << '\n';
        check(count==54564);
    }
};

// A triangle has three points in the source cycle, one in B and one
// in the other cycle. For each source pair distance the 7 by 7 board
// records the offsets of B (row) and the other singleton (column).
struct Triangles {
    K used[3]{};
    int sig=0;
    bool append(const Triangles &r) {
        if ((used[0]&r.used[0]) || (used[1]&r.used[1]) || (used[2]&r.used[2]))
            return false;
        for (int d=0; d<3; ++d) used[d]|=r.used[d];
        sig+=r.sig;
        return true;
    }
};
Triangles unit[5][7][7];

void prepare_triangles() {
    for (int i=0; i<5; ++i) for (int b=0; b<7; ++b) for (int c=0; c<7; ++c) {
        auto &r=unit[i][b][c];
        for (U p:subpairs[tri[i]]) {
            auto [d,t]=pair_lab[p];
            r.used[d]|=bit(7*diff(b,t)+diff(c,t));
        }
        r.sig=1<<(3*diff(b,c));
    }
}

template<class F>
void match_triangles(K bs, K cs, F send) {
    Triangles single, choices[2][6];
    int count[2]={}, n=0;
    for (int i=0; i<5; ++i) {
        U b=field(bs,i), c=field(cs,i);
        if (popcount(b)==1) {
            if (!single.append(unit[i][countr_zero(b)][countr_zero(c)])) return;
        } else {
            check(n<2 && popcount(b)==3 && popcount(c)==3);
            int x[3], y[3];
            for (int k=0; k<3; ++k,b&=b-1,c&=c-1) {
                x[k]=countr_zero(b);
                y[k]=countr_zero(c);
            }
            do {
                Triangles a;
                if (a.append(unit[i][x[0]][y[0]]) &&
                    a.append(unit[i][x[1]][y[1]]) &&
                    a.append(unit[i][x[2]][y[2]]))
                    choices[n][count[n]++]=a;
            } while (std::next_permutation(x,x+3));
            ++n;
        }
    }
    for (int i=0; i<count[0]; ++i) {
        Triangles a=single;
        if (!a.append(choices[0][i])) continue;
        if (n==1) send(a);
        else for (int j=0; j<count[1]; ++j) {
            Triangles r=a;
            if (r.append(choices[1][j])) send(r);
        }
    }
}

// Each missing 2A+2C cell must receive one B label. For a fixed A
// pair (or C pair), its two opposite vertices must be unused in the
// chosen row. The total number of uses of each row is prescribed.
struct Rectangle {
    int a, c;            // two boards, indexed 0..2 and 3..5
    int x,y, u,v;        // two columns on each board
};
struct Rectangles {
    Rectangle cell[42];
    U free[6][7];        // allowed rows, by board and column
    int need[6][7];      // remaining multiplicities, by board and row

    explicit Rectangles(K missing) {
        int n=0;
        for (K f=missing; f; f&=f-1) {
            int i=countr_zero(f), a=i/21, c=i/7%3, x=i%7;
            cell[n++]={a,3+c,x,(x+1+c)%7,diff(0,x),diff(1+a,x)};
        }
        check(n==42);
    }

    void set_board(int d, const Side &p, const Triangles &r, int t, int s) {
        // Source pair starts at zero. Subtract t from the B coordinate
        // and s from the opposite coordinate, to align the three packings.
        for (int i=0; i<3; ++i) {
            U rows=0;
            for (int b=0; b<7; ++b) {
                need[d+i][b]=p.deg[7+7*i+(b+t)%7]-2;
                if (need[d+i][b]) rows|=1u<<b;
            }
            for (U &v:free[d+i]) v=rows;
            for (K f=r.used[i]; f; f&=f-1) {
                int j=countr_zero(f);
                free[d+i][diff(j%7,s)] &= ~(1u<<diff(j/7,t));
            }
        }
    }

    void use(int d, int b, int x, int y) {
        if (--need[d][b]==0) {
            for (U &v:free[d]) v&=~(1u<<b);
        } else {
            free[d][x]&=~(1u<<b);
            free[d][y]&=~(1u<<b);
        }
    }

    bool possible(K remaining) {
        if (!remaining) return true;
        int n=8,index=-1;
        U options=0;
        for (K f=remaining; f; f&=f-1) {
            int i=countr_zero(f);
            auto [a,c,x,y,u,v]=cell[i];
            U dom=free[a][x]&free[a][y]&roll(free[c][u]&free[c][v],x);
            if (!dom) return false;
            if (popcount(dom)<n) {
                options=dom;
                n=popcount(dom);
                index=i;
            }
        }
        auto [a,c,x,y,u,v]=cell[index];
        U save_a[7],save_c[7];
        std::copy_n(free[a],7,save_a);
        std::copy_n(free[c],7,save_c);
        for (U f=options; f; f&=f-1) {
            int b=countr_zero(f), q=diff(b,x);
            use(a,b,x,y);
            use(c,q,u,v);
            if (possible(remaining^bit(index))) return true;
            ++need[a][b];
            ++need[c][q];
            std::copy_n(save_a,7,free[a]);
            std::copy_n(save_c,7,free[c]);
        }
        return false;
    }

    bool solve(const Side &ab, const Triangles &r, const Side &cb,
               const Triangles &z, int t, int s) {
        set_board(0,ab,r,0,0);
        set_board(3,cb,z,t,s);
        return possible(bit(42)-1);
    }
};

// The two necessary signature equalities are
//   r.sig = rotate(cb.sig,-t),  ab.sig = rotate(z.sig,s-t).
// Here r and z are triangles based in A and C respectively. Normalize
// ab.sig and z.sig by their unique minimal rotations. This eliminates t.
struct Entry {
    K key;
    int shift;
    const Side *p;
    Triangles r;
};
K key(int need, int first, int second) {
    return (K(need)<<42)|(K(first)<<21)|second;
}
vector<Entry> make_a(const Sides &ab, const Half &x) {
    vector<Entry> out;
    K fans=x.fans^all_fans;
    auto &list=ab[shapes(fans)];
    out.reserve(list.size()*3);
    for (auto &p:list) {
        int j=canonical(p.sig);
        match_triangles(p.unused,fans,[&](const Triangles &r) {
            K k=key(p.need,rotate(p.sig,j),rotate(r.sig,j));
            out.push_back({k,j,&p,r});
        });
    }
    return out;
}

// A small chained hash table. The full key is checked on every hit.
struct Table {
    vector<Entry> entries;
    vector<int> first, next;
    int bucket(K k) const {
        return ((k*0x9e3779b97f4a7c15ULL)>>32)&(first.size()-1);
    }
    void build() {
        first.assign(std::bit_ceil(entries.size()+1),-1);
        for (int i=0; i<int(entries.size()); ++i) {
            int b=bucket(entries[i].key);
            next.push_back(first[b]);
            first[b]=i;
        }
    }
};
constexpr int classes[]={2,11,20,101,110,200};
int class_of(int c) {
    int i=0;
    while (i<6 && classes[i]!=c) ++i;
    check(i<6);
    return i;
}
void make_c(const Sides &cb, const Half &y, Table tables[6]) {
    K fans=y.fans^all_fans;
    for (auto &p:cb[shapes(fans)]) {
        Table &table=tables[class_of(p.other)];
        match_triangles(p.unused,fans,[&](const Triangles &z) {
            int j=canonical(z.sig);
            K k=key(p.need,rotate(z.sig,j),rotate(p.sig,j));
            table.entries.push_back({k,j,&p,z});
        });
    }
    for (int i=0; i<6; ++i) tables[i].build();
}

using Count = std::array<long long,2>;
Count fast(const Centre &a, const vector<Entry> &left, const Table &right) {
    Rectangles solver(a.missing);
    Count w{};
    for (auto &x:left) {
        K k=(x.key&~K(mask21))|rotate(x.key&mask21,a.s);
        for (int i=right.first[right.bucket(k)]; i>=0; i=right.next[i]) {
            auto &y=right.entries[i];
            if (k!=y.key) continue;
            int t=(a.s+x.shift+7-y.shift)%7;
            check(x.r.sig==rotate(y.p->sig,diff(0,t)));
            check(x.p->sig==rotate(y.r.sig,diff(a.s,t)));
            ++w[0];
            w[1]+=solver.solve(*x.p,x.r,*y.p,y.r,t,a.s);
        }
    }
    return w;
}

Count run(const Centres &ac, const TwoSides &side) {
    vector<vector<Entry>> left(ac.x.size());
    int nx=int(ac.x.size()), ny=int(ac.y.size());
    vector<int> active(nx);
    for (int j=0; j<ny; ++j) for (auto &a:ac.joins[j]) active[a.i]=1;
    #pragma omp parallel for schedule(dynamic)
    for (int i=0; i<nx; ++i) if (active[i]) left[i]=make_a(side.ab,ac.x[i]);
    long long joined=0,passed=0;
    #pragma omp parallel for schedule(dynamic) reduction(+:joined,passed)
    for (int j=0; j<ny; ++j) {
        if (ac.joins[j].empty()) continue;
        Table tables[6];
        make_c(side.cb,ac.y[j],tables);
        for (auto &a:ac.joins[j]) {
            auto w=fast(a,left[a.i],tables[class_of(a.bc)]);
            joined+=w[0];
            passed+=w[1];
        }
    }
    return {joined,passed};
}
// Positive control for the last test. Use every offset for each pair of
// different distances. At each row we leave two disjoint edges available.
void control() {
    int delta[3][3]={{-1,0,1},{0,-1,3},{1,3,-1}};
    K missing=0;
    Side p{};
    p.deg.fill(4);   // need two uses per row
    Triangles r,z;
    for (int d=0; d<3; ++d) r.used[d]=z.used[d]=bit(49)-1;
    for (int d=0; d<3; ++d) for (int e=0; e<3; ++e) if (d!=e)
        for (int x=0; x<7; ++x) {
            missing|=bit(21*d+7*e+x);
            int b=4*diff(x,delta[d][e])%7;
            K a=K(roll(1u|(2u<<e),x))<<(7*b);
            K c=K(roll(1u|(2u<<d),diff(0,x)))<<(7*diff(b,x));
            check((r.used[d]&a)==a && (z.used[e]&c)==c);
            r.used[d]^=a;
            z.used[e]^=c;
        }
    Rectangles solver(missing);
    check(solver.solve(p,r,p,z,0,0));
    r.used[0]=bit(49)-1;
    check(!solver.solve(p,r,p,z,0,0));
}

// Comparison without the signature normalization or the join table.
// Match both sides in a common coordinate system for all seven shifts.
K translate(K a, int t) {
    K b=0;
    for (int i=0; i<5; ++i) b|=K(roll(field(a,i),t))<<(7*i);
    return b;
}
void compare(const Centres &ac, const TwoSides &side) {
    int j=0;
    while (ac.joins[j].empty()) ++j;
    auto a=ac.joins[j].back();
    K x=ac.x[a.i].fans^all_fans, y=ac.y[a.j].fans^all_fans;
    auto left=make_a(side.ab,ac.x[a.i]);
    Table tables[6];
    make_c(side.cb,ac.y[j],tables);
    auto quick=fast(a,left,tables[class_of(a.bc)]);
    Rectangles solver(a.missing);
    Count slow{};
    for (auto &q:side.cb[shapes(y)]) if (q.other==a.bc)
        for (int t=0; t<7; ++t) {
            Side cb=q;
            for (int i=0; i<3; ++i) for (int b=0; b<7; ++b)
                cb.deg[7+7*i+b]=q.deg[7+7*i+(b+t)%7];
            int sig=0;
            for (int b=0; b<7; ++b) sig|=(15-q.deg[(b+t)%7])<<(3*b);
            vector<Triangles> choices;
            match_triangles(translate(q.unused,diff(0,t)),translate(y,diff(0,a.s)),
                            [&](const Triangles &z){ choices.push_back(z); });
            for (auto &p:side.ab[shapes(x)]) if (p.need==q.need)
                for (auto &z:choices) if (z.sig==p.sig)
                    match_triangles(p.unused,x,[&](const Triangles &r) {
                        if (r.sig==sig) {
                            ++slow[0];
                            slow[1]+=solver.solve(p,r,cb,z,0,0);
                        }
                    });
        }
    std::cout << "  direct comparison " << slow[0] << "  passed " << slow[1] << '\n';
    check(quick==slow && slow[0]>0);
}

void solve(bool test) {
    prepare();
    prepare_triangles();
    control();
    Centres centres;
    auto ha=high_side(14),hc=high_side(13);
    std::cout << "High sides " << ha.size() << " and " << hc.size() << '\n';
    int cases=0;
    for (U m=0; m<32; ++m) if (popcount(m)==3) {
        vector<Tags> ba;
        Five counts{};
        for (auto &g:tags(m)) {
            if (!g.representative()) continue;
            for (int i=0; i<5; ++i) counts[i]=popcount(U(field(g.p.fans,i)))-2;
            if (*std::min_element(counts.begin(),counts.end())>=0)
                ba.push_back(g);
        }
        if (ba.empty()) continue;
        check(m==7 || m==25);
        ++cases;
        vector<Half> bc;
        for (auto &g:tags(m^31)) fill_pairs(g.p,counts,0,0,bc);
        std::cout << "mask " << m << "  BA " << ba.size() << "  BC " << bc.size() << '\n';
        TwoSides side;
        side.build(ba,bc,ha,hc);
        if (test) {
            compare(centres,side);
            continue;
        }
        Count w=run(centres,side);
        std::cout << "  joined " << w[0] << "  passed " << w[1] << std::endl;
        check(w[0]==(m==7 ? 14513092 : 17019776) && w[1]==0);
    }
    check(cases==2);
}
} // namespace

int main(int argc, char **argv) {
    bool test=argc==2 && std::string(argv[1])=="--compare";
    check(argc==1 || test);
    solve(test);
}
