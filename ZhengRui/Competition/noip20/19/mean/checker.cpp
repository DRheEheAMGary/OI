#include <algorithm>
#include <cctype>
#include <fstream>
#include <vector>

template <class Read, class End>
bool valid_plan(int k, std::vector<long long> a, bool reference_impossible, Read read, End at_end) {
    const int n = 1 << k;
    long long rounds;
    if (!read(rounds)) return false;
    if (rounds == -1) return reference_impossible && at_end();
    if (rounds < 0 || rounds > k) return false;

    std::vector<int> used(n, -1);
    for (int r = 0; r < rounds; ++r) {
        long long count;
        if (!read(count) || count < 0 || count > n / 2) return false;
        for (int j = 0; j < count; ++j) {
            long long u, v;
            if (!read(u) || !read(v) || u < 1 || u > n || v < 1 || v > n || u == v) return false;
            --u; --v;
            if (used[u] == r || used[v] == r) return false;
            used[u] = used[v] = r;
            const long long sum = a[u] + a[v];
            if (sum % 2) return false;
            a[u] = a[v] = sum / 2;
        }
    }
    return at_end() && std::all_of(a.begin(), a.end(), [&](long long x) { return x == a.front(); });
}

#ifndef MEAN_PLATFORM_CHECKER
int main(int argc, char **argv) {
    if (argc != 4) return 2;
    std::ifstream in(argv[1]), out(argv[2]), reference(argv[3]);
    long long reference_rounds;
    if (!(reference >> reference_rounds)) return 2;
    int k;
    if (!(in >> k) || k < 0 || k > 17) return 2;
    std::vector<long long> a(1 << k);
    for (auto &x : a) if (!(in >> x)) return 2;
    auto read = [&](long long &value) {
        if (!(out >> value)) return false;
        int next = out.peek();
        return next == std::char_traits<char>::eof() || std::isspace(static_cast<unsigned char>(next));
    };
    auto at_end = [&]() {
        out >> std::ws;
        return out.peek() == std::char_traits<char>::eof();
    };
    return valid_plan(k, a, reference_rounds == -1, read, at_end) ? 0 : 1;
}
#endif
