// Exact symbolic comparison for five applicants and at most three firm priorities.
// Build: c++ -std=c++17 -O3 -Wall -Wextra verify_five_applicants_three_rankings.cpp -o /tmp/verify-five-three
// Run: /tmp/verify-five-three
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <map>
#include <stdexcept>
#include <unordered_map>
#include <vector>
using I = std::int64_t;
constexpr int N = 5, D = 21, R = 120, STATES = 7776;
using Rank = std::array<int,N>; // rank indexed by applicant (smaller = better)
using Poly = std::array<I,D>;   // ascending powers of x = M - 5
using Prefix = std::array<int,4>;
std::vector<Rank> rankings;
std::array<Poly,STATES> factors;
constexpr std::array<int,N> pow6{1,6,36,216,1296};

Poly multiply_linear(const Poly& p, int c) {
    Poly out{};
    for (int j=0; j<D; ++j) {
        out[j] += c*p[j];
        if (j+1<D) out[j+1] += p[j];
        else assert(p[j]==0);
    }
    return out;
}
Poly product(const Rank& exponents) {
    Poly p{}; p[0]=1;
    for (int t=0;t<N;++t) for(int j=0;j<exponents[t];++j) p=multiply_linear(p,N-t);
    return p;
}
void init() {
    Rank p{0,1,2,3,4};
    do { rankings.push_back(p); } while(std::next_permutation(p.begin(),p.end()));
    assert(rankings.size()==R);
    for (int code=0;code<STATES;++code) {
        Rank e{}; int v=code, total=0;
        for (int t=0;t<N;++t) { e[t]=v%6; v/=6; total+=e[t]; }
        // Every terminal path contains >=5 proposals; hence degree <=20.
        if(total>=N) { Rank ex{}; for(int t=0;t<N;++t) ex[t]=N-e[t]; factors[code]=product(ex); }
    }
}
Poly baseline() {
    Rank e{4,4,4,4,4}; Poly base=product(e);
    for(I& a:base) a*=N;
    for(int t=0;t<N-1;++t) {
        Rank v=e; --v[t]; Poly p=product(v);
        for(int j=0;j<D;++j) base[j]+=(t+1)*p[j];
    }
    return base;
}
struct Walker {
    std::array<Rank,4> priority{};
    Rank tried{};
    std::array<int,4> holder{};
    std::array<I,STATES> terminal{};
    std::vector<int> nonzero;
    explicit Walker(const Prefix& q) {
        for(int k=0;k<4;++k) priority[k]=rankings[q[k]];
    }
    void walk(int seen, unsigned free, int proposals, int code) {
        assert(free!=0);
        const int a=__builtin_ctz(free), before=tried[a], t=__builtin_popcount(static_cast<unsigned>(before));
        const unsigned without=free^(1u<<a); ++proposals; code+=pow6[t];
        if(seen==N-1) {
            // Final unseen firm accepts the last free applicant; its rank is irrelevant.
            if(terminal[code]==0) nonzero.push_back(code);
            terminal[code]+=proposals;
        } else {
            holder[seen]=a; tried[a]=before|(1<<seen);
            walk(seen+1,without,proposals,code);
        }
        // All seen firms not yet tried by a are equally likely next choices.
        for(int f=0;f<seen;++f) {
            if(before&(1<<f)) continue;
            tried[a]=before|(1<<f);
            const int incumbent=holder[f];
            if(priority[f][incumbent]<priority[f][a]) walk(seen,free,proposals,code);
            else { holder[f]=a; walk(seen,without|(1u<<incumbent),proposals,code); holder[f]=incumbent; }
        }
        tried[a]=before;
    }
    Poly run() {
        walk(0,31,0,0); Poly p{};
        for(int i:nonzero) for(int j=0;j<D;++j) p[j]+=terminal[i]*factors[i][j];
        return p;
    }
};
int prefix_key(const Prefix& p) { int key=0; for(int a:p) key=key*R+a; return key; }
std::unordered_map<int,Poly> cache;
Poly common;
const Poly& difference(const Prefix& p) {
    int key=prefix_key(p); auto it=cache.find(key);
    if(it!=cache.end()) return it->second;
    Poly v=Walker(p).run();
    for(int j=0;j<D;++j) v[j]-=common[j];
    return cache.emplace(key,v).first->second;
}
bool directional_reversal(const Rank& a,const Rank& b) {
    for(int i=0;i<N;++i) for(int j=i+1;j<N;++j) for(int k=j+1;k<N;++k) {
        std::array<int,3> t{i,j,k}; std::sort(t.begin(),t.end(),[&](int x,int y){return a[x]<a[y];});
        if(b[t[2]]<b[t[0]]) return true;
    }
    return false;
}
bool pair_reversal(int a,int b) {
    return directional_reversal(rankings[a],rankings[b]) || directional_reversal(rankings[b],rankings[a]);
}
Poly sum_orders(std::array<int,N> order) {
    std::sort(order.begin(),order.end()); Poly p{};
    do {
        const Prefix prefix{order[0],order[1],order[2],order[3]};
        const Poly q=difference(prefix);
        for(int j=0;j<D;++j) p[j]+=q[j];
    } while(std::next_permutation(order.begin(),order.end()));
    return p;
}
void print_poly(const Poly& p) { for(I a:p) std::cout<<a<<' '; std::cout<<'\n'; }
int main(int argc,char** argv) {
    init(); common=baseline();
    if(argc==5) { Prefix p{}; for(int k=0;k<4;++k) {p[k]=std::stoi(argv[k+1]); if(p[k]<0||p[k]>=R) return 2;} print_poly(Walker(p).run()); return 0; }
    if(argc!=1) return 2;
    if(Walker({0,0,0,0}).run()!=common) throw std::runtime_error("baseline mismatch");
    std::cout<<"baseline verified\n"<<std::flush;
    cache.reserve(450000);
    int checked=0, equal=0, negative=0, constant_failure=0, equality_failure=0;
    I least_positive=INT64_MAX;
    auto check=[&](std::array<int,N> order, bool reverses) {
        const Poly p=sum_orders(order); bool nonnegative=std::all_of(p.begin(),p.end(),[](I x){return x>=0;});
        bool zero=std::all_of(p.begin(),p.end(),[](I x){return x==0;});
        if(!nonnegative || zero==reverses || (p[0]==0)!=zero) {
            if(!nonnegative) ++negative;
            if(zero==reverses) ++equality_failure;
            if((p[0]==0)!=zero) ++constant_failure;
            if(negative+equality_failure+constant_failure<10) {
                std::cerr<<"failure: "; for(int x:order) std::cerr<<x<<' '; std::cerr<<" reversal="<<reverses<<" difference="; for(I x:p) std::cerr<<x<<' '; std::cerr<<'\n';
            }
        }
        ++checked; if(zero) ++equal; if(p[0]>0) least_positive=std::min(least_positive,p[0]);
    };
    // Same canonical two-type profiles as the existing Python verifier.
    for(int a=1;a<R;++a) for(int ca=1;ca<N;++ca) {
        std::array<int,N> order{}; std::fill_n(order.end()-ca,ca,a); check(order,pair_reversal(0,a));
    }
    std::cout<<"two types: "<<checked<<" cases, "<<equal<<" equality, "<<cache.size()<<" prefixes\n"<<std::flush;
    if(checked!=476 || equal!=28 || negative || equality_failure || constant_failure) return 1;
    checked=equal=0; least_positive=INT64_MAX;
    for(int a=1;a<R;++a) {
        for(int b=a+1;b<R;++b) {
            const bool reverses=pair_reversal(0,a)||pair_reversal(0,b)||pair_reversal(a,b);
            // For each distinct triple 0,a,b, cover every positive multiplicity vector summing to 5.
            for(int c0=1;c0<=3;++c0) for(int ca=1;ca<=4-c0;++ca) {
                int cb=N-c0-ca; if(cb<1) continue;
                std::array<int,N> order{}; std::fill_n(order.begin()+c0,ca,a); std::fill_n(order.begin()+c0+ca,cb,b);
                check(order,reverses);
            }
        }
        if(a%10==0 || a==R-2) std::cout<<"progress a="<<a<<" cases="<<checked<<" equality="<<equal<<" prefixes="<<cache.size()<<" negative="<<negative<<"\n"<<std::flush;
    }
    std::cout<<"three types: "<<checked<<" cases, "<<equal<<" equality, "<<cache.size()<<" cached prefixes, "<<negative<<" negative coefficient cases, "<<equality_failure<<" equality failures, "<<constant_failure<<" constant-term failures; smallest positive constant: "<<least_positive<<'\n';
    return checked==42126 && negative==0 && equality_failure==0 && constant_failure==0 ? 0:1;
}
