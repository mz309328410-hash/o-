#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <set>
#include <string_view>
#include <unordered_set>
#include <utility>
#include <vector>

using Chord = std::pair<int, int>;
using Diagram = std::array<Chord, 5>;
using Gaps = std::array<int, 10>;
constexpr int all_arcs = (1 << 10) - 1;

int count_bits(int mask) { return __builtin_popcount(unsigned(mask)); }
int first_bit(int mask) { return __builtin_ctz(unsigned(mask)); }

Diagram canonical(Diagram diagram) {
    Diagram best = diagram;
    for (int sign : {-1, 1}) {
        for (int shift = 0; shift < 10; ++shift) {
            Diagram image = diagram;
            for (auto& [a, b] : image) {
                a = (10 + sign * a + shift) % 10;
                b = (10 + sign * b + shift) % 10;
                if (a > b) std::swap(a, b);
            }
            std::sort(image.begin(), image.end());
            best = std::min(best, image);
        }
    }
    return best;
}

void enumerate_diagrams(int free, int pos, Diagram& diagram, std::set<Diagram>& out) {
    if (!free) {
        out.insert(canonical(diagram));
        return;
    }
    int a = first_bit(free);
    free ^= 1 << a;
    for (int rest = free; rest; rest &= rest - 1) {
        int b = first_bit(rest);
        diagram.at(pos) = {a, b};
        enumerate_diagrams(free ^ (1 << b), pos + 1, diagram, out);
    }
}

int chord_arc(Chord chord) {
    return (1 << chord.second) - (1 << chord.first);
}

bool is_cycle(const Diagram& diagram, int chosen, int arcs) {
    std::array<int, 10> degree{}, adjacent{};
    int active = 0;
    auto add_edge = [&](int a, int b) {
        ++degree[a];
        ++degree[b];
        adjacent[a] |= 1 << b;
        adjacent[b] |= 1 << a;
        active |= (1 << a) | (1 << b);
    };
    for (int rest = arcs; rest; rest &= rest - 1) {
        int i = first_bit(rest);
        add_edge(i, (i + 1) % 10);
    }
    for (int rest = chosen; rest; rest &= rest - 1) {
        auto [a, b] = diagram[first_bit(rest)];
        add_edge(a, b);
    }
    if (active == 0) return false;
    for (int v : degree) if (v != 0 && v != 2) return false;
    int seen = 0, frontier = active & -active;
    while (frontier) {
        int bit = frontier & -frontier;
        seen |= bit;
        frontier = (frontier ^ bit) | (adjacent[first_bit(bit)] & ~seen);
    }
    return seen == active;
}

std::set<std::pair<int,int>> length_forms(const Diagram& diagram) {
    std::set<std::pair<int,int>> result;
    std::array<int, 32> masks{};
    for (int chosen = 0; chosen < 32; ++chosen) {
        if (chosen) masks[chosen] = masks[chosen & (chosen - 1)]
                                  ^ chord_arc(diagram[first_bit(chosen)]);
        for (int arcs : {masks[chosen], masks[chosen] ^ all_arcs}) {
            if (is_cycle(diagram, chosen, arcs)) {
                result.insert({arcs, count_bits(chosen)});
            }
        }
    }
    return result;
}

bool original_graph(const Diagram& diagram, const Gaps& gaps, int n, Diagram& chords) {
    std::array<int, 10> positions{};
    for (int i = 1; i < 10; ++i) positions[i] = positions[i-1] + gaps[i-1];
    for (int i = 0; i < 5; ++i) {
        auto [a, b] = diagram[i];
        a = positions[a] % n;
        b = positions[b] % n;
        if (a > b) std::swap(a, b);
        if (b-a <= 1 || b-a >= n-1) return false;
        chords[i] = {a, b};
    }
    std::sort(chords.begin(), chords.end());
    return std::adjacent_find(chords.begin(), chords.end()) == chords.end();
}

template <class Chords>
bool covers_all(const Chords& chords, int n) {
    std::vector<std::vector<int>> graph(n);
    auto add_edge = [&](int a, int b) {
        graph[a].push_back(b);
        graph[b].push_back(a);
    };
    for (int i = 0; i < n; ++i) add_edge(i, (i+1)%n);
    for (auto [a, b] : chords) add_edge(a, b);
    auto dfs = [&](auto&& self, int root, int v, std::uint64_t used, int length) -> std::uint64_t {
        std::uint64_t found = 0;
        for (int u : graph[v]) {
            if (u == root && length >= 3) found |= std::uint64_t(1) << length;
            if (u > root && !(used & (std::uint64_t(1) << u))) {
                found |= self(self, root, u, used | (std::uint64_t(1) << u), length+1);
            }
        }
        return found;
    };
    std::uint64_t found = 0;
    for (int i = 0; i < n; ++i) found |= dfs(dfs, i, i, std::uint64_t(1) << i, 1);
    return found == (std::uint64_t(1) << (n+1)) - 8;
}

struct Search {
    int n;
    Diagram diagram;
    std::set<std::pair<int,int>> forms;
    std::uint64_t nodes = 0;
    std::unordered_set<std::uint64_t> failed;
    std::array<std::array<long long, 11>, 64> ways{};
    Diagram result{};
    Gaps gaps{};

    Search(int n_, Diagram d) : n(n_), diagram(d), forms(length_forms(d)) {
        gaps.fill(-1);
        ways[0][0] = 1;
        for (int k = 1; k <= 10; ++k) {
            ways[0][k] = 1;
            for (int r = 1; r <= n; ++r) {
                ways[r][k] = ways[r-1][k] + ways[r][k-1];
            }
        }
    }

    int fixed_total(int mask) const {
        int sum = 0;
        for (; mask; mask &= mask - 1) sum += gaps[first_bit(mask)];
        return sum;
    }

    bool distribute(int pending, int amount, int all_unknown, int left_total) {
        if (!pending) return visit(all_unknown, left_total);
        int i = first_bit(pending);
        int rest = pending ^ (1 << i);
        for (int value = rest ? 0 : amount; value <= amount; ++value) {
            gaps[i] = value;
            if (distribute(rest, amount-value, all_unknown ^ (1 << i), left_total-value)) return true;
        }
        gaps[i] = -1;
        return false;
    }

    bool visit(int unknown, int left) {
        ++nodes;
        std::uint64_t key = 0;
        for (int value : gaps) key = (key << 6) | (value < 0 ? 63 : value);
        if (!failed.insert(key).second) return false;
        if (!unknown) {
            return left == 0 && original_graph(diagram, gaps, n, result) && covers_all(result, n);
        }
        for (Chord chord : diagram) {
            int arc = chord_arc(chord);
            for (int side : {arc, arc ^ all_arcs}) {
                if (!(side & unknown) && fixed_total(side) < 2) return false;
            }
        }
        struct Form { int mask, base; };
        std::vector<Form> flexible;
        std::uint64_t fixed_lengths = 0;
        for (auto [mask, chord_count] : forms) {
            int variable = mask & unknown;
            int base = chord_count + fixed_total(mask & ~unknown);
            if (variable == unknown) base += left;
            if (!variable || variable == unknown) {
                if (base >= 3 && base <= n) fixed_lengths |= std::uint64_t(1) << base;
            } else {
                flexible.push_back({variable, base});
            }
        }
        if (__builtin_popcountll(fixed_lengths) + flexible.size() < unsigned(n-2)) return false;
        std::vector<std::pair<int,int>> best;
        long long best_ways = ways[left][count_bits(unknown)];
        for (int len = 3; len <= n; ++len) {
            if (fixed_lengths & (std::uint64_t(1) << len)) continue;
            std::vector<std::pair<int,int>> choices;
            long long total_ways = 0;
            for (auto [mask, base] : flexible) {
                int amount = len - base;
                if (amount < 0 || amount > left) continue;
                int complement = mask ^ unknown;
                long long cost = ways[amount][count_bits(mask)];
                long long other = ways[left-amount][count_bits(complement)];
                if (other < cost) {
                    mask = complement;
                    amount = left - amount;
                    cost = other;
                }
                std::pair<int,int> choice{mask, amount};
                if (std::find(choices.begin(), choices.end(), choice) != choices.end()) continue;
                total_ways += cost;
                choices.push_back(choice);
                if (total_ways >= best_ways) break;
            }
            if (!total_ways) return false;
            if (total_ways < best_ways) {
                best_ways = total_ways;
                best = std::move(choices);
            }
        }
        if (best.empty()) return distribute(unknown, left, unknown, left);
        for (auto [mask, amount] : best) {
            if (distribute(mask, amount, unknown, left)) return true;
        }
        return false;
    }
};

struct RangeSearch {
    Diagram diagram;
    int lo, hi;
    std::set<std::pair<int, int>> forms;
    std::array<std::array<long long, 11>, 64> ways{};
    std::unordered_set<std::uint64_t> visited;
    Gaps gaps{};
    Diagram answer{};
    std::uint64_t nodes = 0;
    int order = 0;

    RangeSearch(Diagram shape, int min_n, int max_n)
        : diagram(shape), lo(min_n), hi(max_n), forms(length_forms(diagram)) {
        hi = std::min(hi, int(forms.size())+2);
        gaps.fill(-1);
        ways[0][0] = 1;
        for (int k = 1; k <= 10; ++k) {
            ways[0][k] = 1;
            for (int r = 1; r <= hi; ++r) {
                ways[r][k] = ways[r-1][k] + ways[r][k-1];
            }
        }
    }

    int fixed_sum(int mask) const {
        int sum = 0;
        for (; mask; mask &= mask - 1) sum += gaps[first_bit(mask)];
        return sum;
    }

    bool distribute(int pending, int amount, int unknown, int sum) {
        if (!pending) return visit(unknown, sum);
        int index = first_bit(pending);
        int rest = pending ^ (1 << index);
        for (int value = rest ? 0 : amount; value <= amount; ++value) {
            gaps[index] = value;
            if (distribute(rest, amount-value, unknown ^ (1 << index), sum+value)) return true;
        }
        gaps[index] = -1;
        return false;
    }

    bool visit(int unknown, int sum) {
        ++nodes;
        if (sum > hi) return false;
        if (!unknown) {
            if (sum < lo || !original_graph(diagram, gaps, sum, answer) || !covers_all(answer, sum)) {
                return false;
            }
            order = sum;
            return true;
        }
        std::uint64_t key = 0;
        for (int value : gaps) key = (key << 6) | (value < 0 ? 63 : value);
        if (!visited.insert(key).second) return false;

        for (Chord chord : diagram) {
            int arc = chord_arc(chord);
            for (int side : {arc, arc ^ all_arcs}) {
                if (!(side & unknown) && fixed_sum(side) < 2) return false;
            }
        }

        // For every possible order, each length 3..lo and each
        // deficiency 0..lo-3 from the full order must be represented.
        using Form = std::pair<int, int>;
        std::array<std::vector<Form>, 2> options;
        std::array<std::uint64_t, 2> fixed_lengths{};
        const int min_left = std::max(0, lo-sum);
        const int max_left = hi-sum;
        for (auto [mask, cost] : forms) {
            for (int kind : {0, 1}) {
                int side = kind == 0 ? mask : all_arcs^mask;
                int known = fixed_sum(side & ~unknown) + (kind == 0 ? cost : -cost);
                int variable = side & unknown;
                if (variable) {
                    options[kind].push_back({variable, known});
                } else if (known >= 0 && known <= lo) {
                    fixed_lengths[kind] |= std::uint64_t(1) << known;
                }
            }
        }
        std::vector<std::pair<int, int>> best;
        long long best_count = 0;
        for (int n = min_left; n <= max_left; ++n) best_count += ways[n][count_bits(unknown)];
        for (int offset = 0; offset <= lo-3; ++offset) {
            for (int kind : {0, 1}) {
                int target = offset + (kind == 0 ? 3 : 0);
                if (fixed_lengths[kind] & (std::uint64_t(1)<<target)) continue;
                std::vector<std::pair<int, int>> choices;
                long long count = 0;
                for (auto [mask, known] : options[kind]) {
                    int value = target-known;
                    if (value < 0 || value > max_left) continue;
                    if (mask == unknown && value < min_left) continue;
                    std::pair<int, int> choice{mask, value};
                    if (std::find(choices.begin(), choices.end(), choice) != choices.end()) continue;
                    choices.push_back(choice);
                    count += ways[value][count_bits(mask)];
                    if (count >= best_count) break;
                }
                if (!count) return false;
                if (count < best_count) {
                    best = std::move(choices);
                    best_count = count;
                }
            }
        }
        if (best.empty()) {
            for (int n = min_left; n <= max_left; ++n) {
                if (distribute(unknown, n, unknown, sum)) return true;
            }
            return false;
        }
        for (auto [mask, value] : best) {
            if (distribute(mask, value, unknown, sum)) return true;
        }
        return false;
    }
};

int main(int argc, char** argv) {
    std::set<Diagram> diagrams;
    Diagram diagram{};
    enumerate_diagrams(all_arcs, 0, diagram, diagrams);
    if (diagrams.size() != 79) return 1;

    if (argc == 2 && std::string_view(argv[1]) == "--check") {
        std::size_t max_forms = 0;
        for (const auto& shape : diagrams) {
            max_forms = std::max(max_forms, length_forms(shape).size());
        }
        if (max_forms != 56) return 1;
        std::cout << "79 diagrams, at most 56 length formulas.\n";
        const Diagram five = {{{1, 10}, {6, 31}, {7, 9}, {8, 14}, {9, 12}}};
        if (!covers_all(five, 40)) return 1;
        std::cout << "40 vertices: known five-chord witness checked.\n";
        const std::array<Chord, 22> extra = {{
            {0, 2}, {0, 3}, {0, 4}, {0, 5}, {0, 16}, {0, 17},
            {0, 18}, {0, 18}, {0, 19}, {0, 19}, {0, 20}, {0, 20},
            {0, 21}, {0, 21}, {0, 22}, {0, 22}, {0, 23}, {0, 23},
            {1, 35}, {1, 36}, {29, 53}, {29, 54}
        }};
        for (int n = 41; n <= 62; ++n) {
            const std::array<Chord, 6> six = {{
                {1, 10}, {6, n-9}, {7, 9}, {8, 14}, {9, 12}, extra[n-41]
            }};
            if (!covers_all(six, n)) return 1;
        }
        std::cout << "41 through 62 vertices: all 22 six-chord witnesses checked.\n";
        return 0;
    }

    if (argc >= 2 && std::string_view(argv[1]) == "--range") {
        const int lo = argc > 2 ? std::atoi(argv[2]) : 47;
        const int hi = argc > 3 ? std::atoi(argv[3]) : 58;
        const int start = argc > 4 ? std::atoi(argv[4]) : 0;
        const int end = argc > 5 ? std::atoi(argv[5]) : int(diagrams.size());
        if (lo < 5 || hi > 58 || lo > hi || start < 0 || start >= end ||
            end > int(diagrams.size())) {
            std::cerr << "Usage: verify_five_chords --range [lo hi [first_diagram last_diagram]]\n";
            return 2;
        }
        int i = 0;
        for (const auto& shape : diagrams) {
            const int index = i++;
            if (index < start || index >= end) continue;
            RangeSearch search(shape, lo, hi);
            if (search.hi < lo) continue;
            const bool found = search.visit(all_arcs, 0);
            std::cout << "Range " << lo << ".." << hi << " diagram " << index
                      << ": " << search.nodes << " nodes";
            if (found) {
                std::cout << " witness at n=" << search.order;
                for (auto [a,b] : search.answer) std::cout << " (" << a << "," << b << ")";
            } else {
                std::cout << " none";
            }
            std::cout << std::endl;
            if (found) return 0;
        }
        std::cout << "No witness in orders " << lo << ".." << hi << " at diagrams "
                  << start << ".." << end << std::endl;
        return 0;
    }

    int n = argc > 1 ? std::atoi(argv[1]) : 41;
    int start = argc > 2 ? std::atoi(argv[2]) : 0;
    int end = argc > 3 ? std::atoi(argv[3]) : int(diagrams.size());
    if (n < 5 || n > 62 || start < 0 || start >= end || end > int(diagrams.size())) {
        std::cerr << "Usage: verify_five_chords [--check | n [first_diagram last_diagram]]\n";
        return 2;
    }
    int i = 0;
    for (auto shape : diagrams) {
        int index = i++;
        if (index < start || index >= end) continue;
        Search search(n, shape);
        if (search.forms.size() < unsigned(n-2)) continue;
        bool yes = search.visit(all_arcs, n);
        std::cout << n << " diagram " << index << ": " << search.nodes << " nodes " << yes;
        if (yes) for (auto [a,b] : search.result) std::cout << " (" << a << "," << b << ")";
        std::cout << std::endl;
        if (yes) return 0;
    }
    std::cout << n << " no witness in diagram range " << start << ".." << end << std::endl;
    return 0;
}
