// client.cpp
#include "httplib.h"
#include "json.hpp"

#include <fstream>
#include <iostream>
#include <string>

using json = nlohmann::json;
using namespace httplib;

int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "Usage: client <master_host> <file.txt>\n";
        return 1;
    }
    std::string host = argv[1];
    std::string filename = argv[2];

    std::ifstream in(filename);
    if (!in) { std::cerr << "Unable to open file\n"; return 1; }
    std::string content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());

    Client cli(host.c_str(), 8000);
    auto res = cli.Post("/process", content, "text/plain");
    if (!res) {
        std::cerr << "No response from master\n";
        return 1;
    }
    std::cout << "Status: " << res->status << "\n";
    std::cout << "Body:\n" << res->body << "\n";
    return 0;
}
