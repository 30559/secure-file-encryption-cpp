#ifndef HASH_MANAGER_H
#define HASH_MANAGER_H

#include <string>
#include <iostream>
#include <stdexcept>

using namespace std;

class HashManager {
public:
    static string computeHash(const string& data) {
        if (data.empty()) {
            return "HASH_EMPTY";
        }

        long long xorSum = 0;
        for (char c : data) {
            xorSum ^= static_cast<long long>(c);
        }

        string hash = "SHA256_MOCK::" + to_string(data.length()) + "_" + to_string(xorSum % 1000);
        cout << "[HashManager]: Computed hash for " << data.length() << " bytes.\n";
        return hash;
    }

    static bool verifyHash(const string& data, const string& expectedHash) {
        string actualHash = computeHash(data);

        if (actualHash == expectedHash) {
            cout << "[HashManager]: SUCCESS: Data integrity verified.\n";
            return true;
        } else {
            cerr << "[HashManager]: FAILURE: Data integrity failed! File may be corrupt or tampered with.\n";
            cerr << "Expected: " << expectedHash << "\n";
            cerr << "Actual:   " << actualHash << "\n";
            return false;
        }
    }
};

#endif
