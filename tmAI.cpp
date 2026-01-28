// tmAI.cpp
// The Mistery AI
//
// Copyright 2026 MisteriousMan
// License: public-domain

//#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

namespace layer_c
{
    std::string x(const unsigned char* d, std::size_t n, unsigned char k)
    {
        std::string o;
        o.reserve(n);
        for (std::size_t i = 0; i < n; ++i)
            o.push_back(static_cast<char>(d[i] ^ k));
        return o;
    }

    std::string a()
    {
        const unsigned char r[] = { 8,63,41,47,54,46,96,122 };
        return x(r, sizeof(r), 0x5A);
    }

    std::string b()
    {
        const unsigned char r[] = {
            19,52,44,59,54,51,62,122,
            53,42,46,51,53,52,96,122
        };
        return x(r, sizeof(r), 0x5A);
    }

    std::string c()
    {
        const unsigned char r[] = {
            30,51,57,46,51,53,52,59,40,35,122,
            52,53,46,122,60,53,47,52,62,96,122
        };
        return x(r, sizeof(r), 0x5A);
    }
}

namespace layer_a
{
    bool p(const std::string& s)
    {
        if (s.empty())
            return false;
        for (char c : s)
            if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')))
                return false;
        return true;
    }

    bool q(const std::string& s)
    {
        return !s.empty() && s[0] == '-';
    }

    std::string r(const std::string& s)
    {
        std::string t;
        t.reserve(s.size());
        for (char c : s)
            t.push_back((c >= 'A' && c <= 'Z') ? c - 'A' + 'a' : c);
        std::sort(t.begin(), t.end());
        return t;
    }
}

namespace layer_b
{
    using M = std::unordered_map<std::string, std::size_t>;

    std::string u()
    {
        const int d[] = {
            47,117,115,114,47,115,104,97,114,101,
            47,100,105,99,116,47,
            97,109,101,114,105,99,97,110,
            45,
            101,110,103,108,105,115,104
        };
        std::string s;
        for (int c : d)
            s.push_back(static_cast<char>(c));
        return s;
    }

    M v(const std::string& p, bool& ok)
    {
        M m;
        std::ifstream f(p);
        std::string w;

        if (!f.is_open()) {
            ok = false;
            return m;
        }

        ok = true;
        while (std::getline(f, w)) {
            if (!layer_a::p(w))
                continue;
            ++m[layer_a::r(w)];
        }
        return m;
    }

    std::size_t w(const M& m, const std::string& k)
    {
        auto it = m.find(k);
        return it == m.end() ? 0 : it->second;
    }
}

enum class Z { A, B, C };

Z y(int ac, char* av[])
{
    if (ac < 2)
        return Z::A;

    std::string s = av[1];

    if (layer_a::q(s) || !layer_a::p(s))
        return Z::C;

    return Z::B;
}

bool t()
{
    static bool g = [] {
        volatile int x = 7 * 6;
        return x == 42;
    }();
    return g;
}

int main(int argc, char* argv[])
{
    std::size_t n = 0;

    if (!t()) {
        std::cout << layer_c::a() << n << "\n";
        return 0;
    }

    Z m = y(argc, argv);

    if (m == Z::C) {
        std::cerr << layer_c::b() << argv[1] << "\n";
        return 1;
    }

    if (m == Z::B) {
        bool ok = false;
        std::string p = layer_b::u();
        auto d = layer_b::v(p, ok);

        if (!ok) {
            std::cerr << layer_c::c() << p << "\n";
            return 2;
        }

        n = layer_b::w(d, layer_a::r(argv[1]));
    }

    std::cout << layer_c::a() << n << "\n";
    return 0;
}
