#include <bits/stdc++.h>
#include <nlohmann/json.hpp> // JSON library: https://github.com/nlohmann/json
using namespace std;
using json = nlohmann::json;

// Convert string from given base to decimal (long long)
long long convertToDecimal(string value, int base) {
    long long result = 0;
    for (char c : value) {
        int digit;
        if (isdigit(c)) digit = c - '0';
        else if (isalpha(c)) digit = tolower(c) - 'a' + 10;
        else continue;
        result = result * base + digit;
    }
    return result;
}

// Multiply two polynomials
vector<long long> multiplyPoly(vector<long long> &a, vector<long long> &b) {
    vector<long long> res(a.size() + b.size() - 1, 0);
    for (size_t i = 0; i < a.size(); i++) {
        for (size_t j = 0; j < b.size(); j++) {
            res[i + j] += a[i] * b[j];
        }
    }
    return res;
}

int main() {
    // Example input (replace this with actual test case JSON string)
    string input = R"({
        "keys": {
            "n": 4,
            "k": 3
        },
        "1": {
            "base": "10",
            "value": "4"
        },
        "2": {
            "base": "2",
            "value": "111"
        },
        "3": {
            "base": "10",
            "value": "12"
        },
        "6": {
            "base": "4",
            "value": "213"
        }
    })";

    // Parse JSON
    json j = json::parse(input);
    int n = stoi(j["keys"]["n"].dump());
    int k = stoi(j["keys"]["k"].dump());

    vector<long long> roots;
    for (auto& el : j.items()) {
        if (el.key() == "keys") continue;
        int base = stoi(el.value()["base"].get<string>());
        string val = el.value()["value"].get<string>();
        long long root = convertToDecimal(val, base);
        roots.push_back(root);
    }

    // Only need first k roots
    roots.resize(k);

    // Build polynomial: (x - r1)(x - r2)...(x - rk)
    vector<long long> poly = {1}; // start with P(x)=1
    for (long long r : roots) {
        vector<long long> term = {1, -r}; // (x - r)
        poly = multiplyPoly(poly, term);
    }

    // Output polynomial coefficients
    cout << "Polynomial coefficients (highest degree first):\n";
    for (long long c : poly) cout << c << " ";
    cout << endl;

    return 0;
}
