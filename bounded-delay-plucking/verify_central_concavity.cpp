// Exact central concavity of Mahonian coefficients, using symmetry and GMP.
// Build: g++ -O3 -std=c++17 verify_central_concavity.cpp -lgmpxx -lgmp -o verify
// Run: ./verify 999
#include <gmpxx.h>
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <vector>

using Z = mpz_class;
// Coefficients outside the support are zero. Store only the first half.
static Z zero(0);
static const Z& coefficient(const std::vector<Z>& half, long degree, long k) {
    if (k < 0 || k > degree) return zero;
    return half[std::min(k, degree - k)];
}

int main(int argc, char** argv) {
    const int limit = argc > 1 ? std::stoi(argv[1]) : 999;
    if (limit < 2) throw std::invalid_argument("limit must be >= 2");
    std::vector<Z> prev(1, Z(1));
    long old_degree = 0;
    long verified_sizes = 0, verified_indices = 0;
    int last_failure = 0;
    for (int m = 2; m <= limit; ++m) {
        long deg = old_degree + m - 1;
        std::vector<Z> next(deg / 2 + 1);
        Z sum(0);
        for (long k = 0; k <= deg / 2; ++k) {
            sum += coefficient(prev, old_degree, k);
            sum -= coefficient(prev, old_degree, k - m);
            next[k] = sum;
        }
        // |k - deg/2| <= 2m+2. Integer arithmetic, and use reflection.
        const long lo = std::max(0L, (deg - 4L*m - 4 + 1) / 2);
        const long hi = deg / 2;
        long bad = 0;
        Z delta;
        for (long k = lo; k <= hi; ++k) {
            delta = coefficient(next, deg, k-1);
            delta += coefficient(next, deg, k+1);
            delta -= 2 * coefficient(next, deg, k);
            if (delta >= 0) ++bad;
        }
        // If radius extends past support the outside zeros fail strict concavity.
        if (deg < 4L*m + 4) ++bad;
        if (bad) last_failure = m;
        if (m >= 143) {
            if (bad) {
                std::cerr << "FAILED at m=" << m << ", bad half-indices=" << bad << "\n";
                return 1;
            }
            ++verified_sizes;
            verified_indices += 2 * (hi - lo + 1) - (deg % 2 == 0 ? 1 : 0);
        }
        if (m == 142 || m == 143 || m == limit || m % 100 == 0)
            std::cout << "m=" << m << ", bad half-indices=" << bad << std::endl;
        prev.swap(next);
        old_degree = deg;
    }
    std::cout << "last failure: " << last_failure << "\n"
              << "verified sizes from 143: " << verified_sizes << "\n"
              << "verified full indices from 143: " << verified_indices << "\n";
}
