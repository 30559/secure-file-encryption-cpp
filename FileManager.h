#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>

using namespace std;

class FileManager {
public:
    static string readFile(const string& filePath) {
        ifstream file(filePath, ios::in | ios::binary);

        if (!file.is_open()) {
            throw runtime_error("Error: Could not open file for reading: " + filePath);
        }

        stringstream buffer;
        try {
            buffer << file.rdbuf();
        } catch (const exception& e) {
            throw runtime_error("Error reading file content: " + string(e.what()));
        }

        file.close();
        return buffer.str();
    }

    static void writeFile(const string& filePath, const string& data) {
        ofstream file(filePath, ios::out | ios::binary);

        if (!file.is_open()) {
            throw runtime_error("Error: Could not open file for writing: " + filePath);
        }

        file.write(data.data(), data.size());
        file.close();
        cout << "Success: Data written to " << filePath << endl;
    }
};

#endif
