// Exact two-shift test for all nonnegative H of width <= 2m+1.
// Build: g++ -O3 -std=c++17 verify_two_shift.cpp -lgmpxx -lgmp -o verify_two
// Run: ./verify_two 142
#include <gmpxx.h>
#include <iostream>
#include <vector>
#include <stdexcept>

using Z = mpz_class;
static Z zero(0);
static const Z& coeff(const std::vector<Z>& a, long k) {
    return k < 0 || k >= (long)a.size() ? zero : a[k];
}
int main(int argc, char** argv) {
    int limit = argc > 1 ? std::stoi(argv[1]) : 142;
    if (limit < 2) throw std::invalid_argument("limit must be >= 2");
    std::vector<Z> a(1, Z(1));
    int last_failing_m = 0;
    long long checked_pairs = 0;
    for (int m = 2; m <= limit; ++m) {
        std::vector<Z> b(a.size() + m - 1);
        Z s(0);
        for (long k = 0; k < (long)b.size(); ++k) {
            s += coeff(a,k);
            s -= coeff(a,k-m);
            b[k] = s;
        }
        a.swap(b);
        long degree = a.size()-1;
        bool ok = true;
        int bad_h = -1;
        for (int h = 1; h <= 2*m+1; ++h) {
            bool have = false;
            Z pn, pd;
            for (long k = degree/2+1; k <= degree/2+h; ++k) {
                Z n = coeff(a,k-1) - coeff(a,k);
                Z d = coeff(a,k-h) - coeff(a,k-h-1);
                if (n < 0 || d < 0) throw std::logic_error("kernel not unimodal");
                if (n == 0 && d == 0) continue;
                if (have) {
                    ++checked_pairs;
                    // Order n/d, allowing +infinity when d=0.
                    if (pn * d > n * pd) {
                        ok = false; bad_h = h; break;
                    }
                }
                have = true; pn = n; pd = d;
            }
            if (!ok) break;
        }
        if (!ok) {
            last_failing_m = m;
            std::cout << "m=" << m << " fails at shift " << bad_h << "\n";
            if (m >= 35) return 1;
        }
        if (m == limit || m%20==0) std::cout << "m=" << m << ", status=" << (ok ? "pass" : "fail") << "\n";
    }
    std::cout << "last failing m: " << last_failing_m << "\n"
              << "adjacent nonzero ratio checks: " << checked_pairs << "\n";
}
