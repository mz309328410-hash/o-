// Exact verification of three-delay stars with 0 <= n <= 34.
// Compile: g++ -O3 -std=c++17 verify_three_delays.cpp -lgmpxx -lgmp -o verify_three
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include <gmpxx.h>
using Z = mpz_class;
using Mask = uint64_t;
using Matrix = std::vector<std::vector<Z>>;
using Move = std::array<int,2>;

std::vector<Z> factorial(int m) {
    std::vector<Z> a{1};
    for (int r=2;r<=m;++r) {
        std::vector<Z> b(a.size()+r-1);
        for (size_t i=0;i<a.size();++i)
            for (int j=0;j<r;++j) b[i+j]+=a[i];
        a=std::move(b);
    }
    return a;
}
int exponent(int x,int y) { return x+y-(x<y); }
Mask bit(int x) { return Mask(1)<<x; }
Z negpart(const Z& z) { return z<0?z:Z(0); }

// Bound the weighted sum for every S,T with F subset S subset T,
// P subset T subset P union U. Matrices have zero diagonal.
Z lower(const Matrix& W, Mask F, Mask P, Mask U) {
    const int n=W.size();
    std::vector<Z> c(n);
    for(int y=0;y<n;++y)
        for(int x=0;x<n;++x)
            if (F&bit(x)) c[y]+=W[x][y];
    Z value=0;
    for(int y=0;y<n;++y)
        if(P&bit(y)) value+=c[y];
    for(int x=0;x<n;++x) {
        if((F&bit(x))||!((P|U)&bit(x))) continue;
        Z row=0;
        for(int y=0;y<n;++y) {
            if(P&bit(y)) row+=W[x][y];
            else if((U&bit(y))&&W[x][y]<0) row+=W[x][y];
        }
        if(P&bit(x)) value+=negpart(row);
        else value+=negpart(c[x]+negpart(row));
    }
    return value;
}

struct Stats { uint64_t candidates=0, witnesses=0, nodes=0, branches=0, maxnodes=0; };
bool prune(const std::array<Matrix,3>& W, Mask F, Mask P, Mask U,
           uint64_t& nodes) {
    ++nodes;
    // The three objectives are D(J)-D(K), D(J), and -D(K).
    for(const auto& M:W) if(lower(M,F,P,U)>=0) return true;
    if(!U) return false; // a failure to certify, not necessarily a counterexample.
    // Pick the smallest still-undecided leaf. Both children must pass.
    Mask b=U&(~U+1);
    U^=b;
    return prune(W,F,P,U,nodes)&&prune(W,F,P|b,U,nodes);
}

Stats certify(int n) {
    auto a=factorial(n-2);
    const int C=(a.size()-1)/2, w=2*n-3;
    auto coeff=[&](int k)->Z {return k>=0&&k<int(a.size())?a[k]:Z(0);};
    auto d=[&](int k)->Z {return coeff(k)-coeff(k-1);};
    std::vector<std::vector<Move>> moves(w+1);
    for(int x=0;x<n;++x)for(int y=0;y<n;++y)
        if(x!=y)moves[exponent(x,y)].push_back({x,y});
    Stats st;
    Mask all=(bit(n)-1);
    // Directly enumerate translated p,q,J,K, unlike the relative-gap scan.
    for(int p=0;p<w;++p)for(int q=p+1;q<=w;++q)
        for(int J=C+p+1;J<C+q;++J)for(int K=J+1;K<=C+q;++K) {
            if(d(J-q)*d(K-p)<=d(J-p)*d(K-q))continue;
            ++st.candidates;
            std::array<Matrix,3> W;
            for(auto& M:W) M=Matrix(n,std::vector<Z>(n));
            for(int x=0;x<n;++x)for(int y=0;y<n;++y)if(x!=y){
                int e=exponent(x,y);
                W[1][x][y]=d(J-e);
                W[2][x][y]=-d(K-e);
                W[0][x][y]=W[1][x][y]+W[2][x][y];
            }
            for(auto [i,l]:moves[p])for(auto [s,t]:moves[q]){
                ++st.witnesses;
                Mask F=bit(i)|bit(s), P=F|bit(l)|bit(t);
                uint64_t nodes=0;
                if(!prune(W,F,P,all^P,nodes)) {
                    std::cerr<<"Uncertified witness: n,p,q,J,K,i,l,s,t = "
                             <<n<<' '<<p<<' '<<q<<' '<<J<<' '<<K<<' '
                             <<i<<' '<<l<<' '<<s<<' '<<t<<'\n';
                    throw std::runtime_error("certificate incomplete");
                }
                st.nodes+=nodes;
                if(nodes>1)++st.branches;
                st.maxnodes=std::max(st.maxnodes,nodes);
            }
        }
    return st;
}

// Exhaustive small sizes, independent of the determinant/branch certificate:
// enumerate ordered ternary assignments; directly multiply the prefix
// polynomial by [n-2]_q!, and look for a negative then a positive difference.
void small(int n) {
    auto a=factorial(std::max(0,n-2));
    uint64_t cases=1, nonzero=0;
    for(int i=0;i<n;++i)cases*=3;
    std::vector<int> delay(n), h(std::max(1,2*n-2));
    for(uint64_t code=0;code<cases;++code){
        uint64_t b=code;
        for(int x=0;x<n;++x){delay[x]=1+b%3;b/=3;}
        std::fill(h.begin(),h.end(),0);
        if(n==0)h[0]=1;
        else if(n==1)h[0]=(delay[0]==1);
        else for(int x=0;x<n;++x)if(delay[x]==1)
            for(int y=0;y<n;++y)if(x!=y&&delay[y]<=2)
                ++h[exponent(x,y)];
        if(std::none_of(h.begin(),h.end(),[](int x){return x!=0;})) continue;
        ++nonzero;
        std::vector<Z> bcoef(h.size()+a.size()-1);
        for(size_t i=0;i<h.size();++i)if(h[i])
            for(size_t j=0;j<a.size();++j)bcoef[i+j]+=h[i]*a[j];
        bool falling=false;
        for(size_t j=1;j<bcoef.size();++j){
            if(bcoef[j]<bcoef[j-1])falling=true;
            if(falling&&bcoef[j]>bcoef[j-1])
                throw std::runtime_error("nonunimodal small star");
        }
    }
    std::cout<<"small "<<n<<" assignments "<<cases<<" nonzero "<<nonzero<<std::endl;
}
int main(int argc,char** argv) {
    int lo=argc>1?std::stoi(argv[1]):0, hi=argc>2?std::stoi(argv[2]):34;
    if(lo<0||hi>34||lo>hi)throw std::invalid_argument("use 0 <= lo <= hi <= 34");
    for(int n=lo;n<=hi;++n) {
        if(n<=12){small(n);continue;}
        auto r=certify(n);
        std::cout<<"n "<<n<<" candidates "<<r.candidates<<" witnesses "<<r.witnesses
                 <<" nodes "<<r.nodes<<" split_witnesses "<<r.branches
                 <<" max_nodes "<<r.maxnodes<<std::endl;
    }
}
