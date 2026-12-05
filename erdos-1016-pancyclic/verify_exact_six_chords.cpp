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

constexpr int slots = 12;
constexpr int chord_count = 6;
constexpr int max_order = 111;

using Chord = std::pair<int, int>;
using Diagram = std::array<Chord, chord_count>;
using Gaps = std::array<int, slots>;
constexpr int all_arcs = (1 << slots) - 1;

int count_bits(int mask) { return __builtin_popcount(unsigned(mask)); }
int first_bit(int mask) { return __builtin_ctz(unsigned(mask)); }

Diagram canonical(Diagram diagram) {
    Diagram best = diagram;
    for (int sign : {-1, 1}) {
        for (int shift = 0; shift < slots; ++shift) {
            Diagram image = diagram;
            for (auto& [a, b] : image) {
                a = (slots + sign * a + shift) % slots;
                b = (slots + sign * b + shift) % slots;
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
    std::array<int, slots> degree{}, adjacent{};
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
        add_edge(i, (i + 1) % slots);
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
    std::array<int, 1 << chord_count> masks{};
    for (int chosen = 0; chosen < (1 << chord_count); ++chosen) {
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
    std::array<int, slots> positions{};
    for (int i = 1; i < slots; ++i) positions[i] = positions[i-1] + gaps[i-1];
    for (int i = 0; i < chord_count; ++i) {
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

bool covers_all(const Diagram& chords, int n) {
    std::vector<std::vector<int>> graph(n);
    auto add_edge = [&](int a, int b) {
        graph[a].push_back(b);
        graph[b].push_back(a);
    };
    for (int a = 0; a < n; ++a) add_edge(a, (a + 1) % n);
    for (auto [a, b] : chords) add_edge(a, b);

    std::vector<bool> lengths(n + 1), visited(n);
    auto search = [&](auto&& self, int root, int v, int length) -> void {
        for (int u : graph[v]) {
            if (u == root && length >= 3) lengths[length] = true;
            if (u > root && !visited[u]) {
                visited[u] = true;
                self(self, root, u, length + 1);
                visited[u] = false;
            }
        }
    };
    for (int a = 0; a < n; ++a) search(search, a, a, 1);
    return std::all_of(lengths.begin() + 3, lengths.end(), [](bool found) { return found; });
}

struct Form {
    int mask;
    int base;
};

struct SlotCycle {
    int arcs;
    int cost;
    int forbidden_zeros;
};

struct State {
    std::uint64_t low;
    std::uint64_t high;

    bool operator==(const State& other) const {
        return low == other.low && high == other.high;
    }
};

struct StateHash {
    std::size_t operator()(const State& state) const {
        return static_cast<std::size_t>(state.low ^ (state.high * 0x9e3779b97f4a7c15ULL));
    }
};

struct Search {
    int n;
    Diagram diagram;
    Diagram answer{};
    Gaps gaps{};
    std::vector<SlotCycle> cycles;
    std::uint64_t nodes = 0;
    std::unordered_set<State, StateHash> visited;
    std::array<std::array<std::uint64_t, slots + 1>, max_order + 1> ways{};
    std::vector<std::uint32_t> seen_forms;
    std::uint32_t generation = 0;

    Search(int order, Diagram shape, const std::set<std::pair<int,int>>& forms)
        : n(order), diagram(shape), seen_forms((all_arcs + 1) * 128) {
        gaps.fill(-1);
        for (auto [arcs, count] : forms) {
            const int active = arcs | (((arcs << 1) & all_arcs) | (arcs >> (slots - 1)));
            const int next_active = (active >> 1) | ((active & 1) << (slots - 1));
            cycles.push_back({arcs, count, active & next_active & ~arcs});
        }
        ways[0][0] = 1;
        for (int k = 1; k <= slots; ++k) {
            ways[0][k] = 1;
            for (int r = 1; r <= n; ++r) {
                ways[r][k] = ways[r - 1][k] + ways[r][k - 1];
            }
        }
    }

    int fixed_sum(int mask) const {
        int result = 0;
        for (; mask; mask &= mask - 1) result += gaps[first_bit(mask)];
        return result;
    }

    bool distribute(int chosen, int amount, int unknown, int left, int zeros) {
        if (!chosen) return visit(unknown, left, zeros);
        const int i = first_bit(chosen);
        const int bit = 1 << i;
        const int rest = chosen ^ bit;
        for (int value = rest ? 0 : amount; value <= amount; ++value) {
            gaps[i] = value;
            if (distribute(rest, amount - value, unknown ^ bit, left - value,
                           zeros | (value == 0 ? bit : 0))) return true;
        }
        gaps[i] = -1;
        return false;
    }

    bool visit(int unknown, int left, int zeros) {
        ++nodes;
        if (!unknown) {
            return original_graph(diagram, gaps, n, answer) && covers_all(answer, n);
        }

        State key{};
        for (int i = 0; i < 8; ++i) key.low = (key.low << 7) | (gaps[i] < 0 ? 127 : gaps[i]);
        for (int i = 8; i < slots; ++i) key.high = (key.high << 7) | (gaps[i] < 0 ? 127 : gaps[i]);
        if (visited.find(key) != visited.end()) return false;
        if (visited.size() < 1000000) visited.insert(key);

        const int known = all_arcs ^ unknown;
        for (Chord chord : diagram) {
            const int arc = chord_arc(chord);
            for (int side : {arc, arc ^ all_arcs}) {
                const int bound = fixed_sum(side & known) + ((side & unknown) ? left : 0);
                if (bound < 2) return false;
            }
        }

        if (++generation == 0) {
            std::fill(seen_forms.begin(), seen_forms.end(), 0);
            generation = 1;
        }
        std::array<Form, 128> flexible{};
        int num_flexible = 0;
        std::array<bool, max_order + 1> fixed_lengths{};
        std::array<int, max_order + 1> starts{};
        for (const auto& cycle : cycles) {
            if (cycle.forbidden_zeros & zeros) continue;
            int base = cycle.cost + fixed_sum(cycle.arcs & known);
            const int variable = cycle.arcs & unknown;
            if (!variable || variable == unknown) {
                if (variable) base += left;
                if (3 <= base && base <= n) fixed_lengths[base] = true;
            } else {
                if (base > n || base + left < 3) continue;
                const int code = 128 * variable + base;
                if (seen_forms[code] == generation) continue;
                seen_forms[code] = generation;
                flexible[num_flexible++] = {variable, base};
                ++starts[base];
            }
        }

        // Distinct required lengths must use distinct formulas. Each flexible
        // formula can reach only the interval [base, base + left].
        int first_start = 0;
        for (int length = 3; length <= n; ++length) {
            if (fixed_lengths[length]) continue;
            first_start = std::max(first_start, length - left);
            while (first_start <= length && starts[first_start] == 0) ++first_start;
            if (first_start > length) return false;
            --starts[first_start];
        }

        std::array<Form, 128> best{}, choices{};
        int num_best = 0;
        std::uint64_t best_cost = ways[left][count_bits(unknown)];
        for (int offset = 0; offset <= n - 3; ++offset) {
            const int length = offset % 2 == 0 ? 3 + offset / 2 : n - offset / 2;
            if (fixed_lengths[length]) continue;
            std::uint64_t total_cost = 0;
            int num_choices = 0;
            for (int i = 0; i < num_flexible; ++i) {
                auto [mask, base] = flexible[i];
                int amount = length - base;
                if (amount < 0 || amount > left) continue;
                const int complement = unknown ^ mask;
                std::uint64_t cost = ways[amount][count_bits(mask)];
                const auto opposite_cost = ways[left - amount][count_bits(complement)];
                if (opposite_cost < cost) {
                    mask = complement;
                    amount = left - amount;
                    cost = opposite_cost;
                }
                choices[num_choices++] = {mask, amount};
                total_cost += cost;
                if (total_cost >= best_cost) break;
            }
            if (!num_choices) return false;
            if (total_cost < best_cost) {
                std::copy_n(choices.begin(), num_choices, best.begin());
                num_best = num_choices;
                best_cost = total_cost;
            }
        }

        if (!num_best) return distribute(unknown, left, unknown, left, zeros);
        for (int i = 0; i < num_best; ++i) {
            auto [mask, amount] = best[i];
            if (distribute(mask, amount, unknown, left, zeros)) return true;
        }
        return false;
    }
};

int main(int argc, char** argv) {
    if (argc == 2 && std::string_view(argv[1]) == "--check") {
        const Diagram at_65 = {{{0,2}, {0,58}, {1,39}, {11,40}, {39,59}, {57,60}}};
        const Diagram at_66_and_67 = {{{0,27}, {18,30}, {28,33}, {29,33}, {31,38}, {32,39}}};
        for (int n : {65, 66, 67}) {
            if (!covers_all(n == 65 ? at_65 : at_66_and_67, n)) return 1;
            std::cout << "Order " << n << ": witness checked.\n";
        }
        return 0;
    }
    const int n = argc > 1 ? std::atoi(argv[1]) : 74;
    const int start = argc > 2 ? std::atoi(argv[2]) : 0;
    const int end = argc > 3 ? std::atoi(argv[3]) : 554;
    if (n < 10 || n > max_order || start < 0 || start >= end || end > 554) {
        std::cerr << "Usage: verify_exact_six_chords [--check | order [first_diagram last_diagram]]\n";
        return 2;
    }
    std::set<Diagram> diagrams;
    Diagram initial{};
    enumerate_diagrams(all_arcs, 0, initial, diagrams);
    if (diagrams.size() != 554) return 2;
    int index = 0, checked = 0;
    std::uint64_t states = 0;
    for (const auto& diagram : diagrams) {
        const int current = index++;
        if (current < start || current >= end) continue;
        const auto forms = length_forms(diagram);
        if (forms.size() < static_cast<std::size_t>(n - 2)) continue;
        Search search(n, diagram, forms);
        const bool found = search.visit(all_arcs, n, 0);
        states += search.nodes;
        ++checked;
        if (found) {
            std::cout << "Order " << n << ", diagram " << current << ":";
            for (auto [a, b] : search.answer) std::cout << " (" << a << "," << b << ")";
            std::cout << std::endl;
            return 0;
        }
        if (checked % 10 == 0) {
            std::cout << "Order " << n << ", through diagram " << current
                      << ": no witness in " << states << " states" << std::endl;
        }
    }
    std::cout << "Order " << n << ": no witness in diagrams [" << start << "," << end
              << "), " << checked << " searched, " << states << " states." << std::endl;
}
