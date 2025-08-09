#include <bits/stdc++.h>
#include "json.hpp"
using json = nlohmann::json;
using namespace std;

int charToVal(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'z') return c - 'a' + 10;
    if (c >= 'A' && c <= 'Z') return c - 'A' + 10;
    return -1;
}

long long baseToDecimal(const string &val, int base) {
    long long num = 0;
    for (char c : val) {
        int digit = charToVal(c);
        if (digit < 0 || digit >= base) {
            cerr << "Invalid digit for base " << base << ": " << c << endl;
            exit(1);
        }
        num = num * base + digit;
    }
    return num;
}

int main() {
    ifstream file("testcase.json");
    if (!file.is_open()) {
        cerr << "Error: Cannot open JSON file\n";
        return 1;
    }

    json j;
    file >> j;

    int n = j["keys"]["n"];
    int k = j["keys"]["k"];

    vector<double> x, y;
    x.reserve(k);
    y.reserve(k);

    // Take points in sorted order of their numeric key
    for (int i = 1; i <= k; i++) {
        string key = to_string(i);
        int base = stoi(j[key]["base"].get<string>());
        string val = j[key]["value"];
        long long decodedY = baseToDecimal(val, base);
        x.push_back(i);
        y.push_back(decodedY);
    }

    // Lagrange interpolation to find f(0)
    double C = 0;
    for (int i = 0; i < k; i++) {
        double term = y[i];
        for (int j2 = 0; j2 < k; j2++) {
            if (j2 != i) {
                term *= (0 - x[j2]) / (x[i] - x[j2]);
            }
        }
        C += term;
    }

    cout << fixed << setprecision(0) << C << endl;
    return 0;
}
