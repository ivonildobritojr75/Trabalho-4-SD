// slave_numeros.cpp
#include "httplib.h"
#include "json.hpp"
#include <string>
#include <cctype>

using json = nlohmann::json;
using namespace httplib;

int count_digits(const std::string &s) {
    int cnt = 0;
    for (unsigned char c : s) if (std::isdigit(c)) ++cnt;
    return cnt;
}

int main() {
    Server svr;

    svr.Get("/health", [](const Request&, Response& res){
        res.set_content("OK", "text/plain");
    });

    svr.Post("/numeros", [](const Request& req, Response& res){
        std::string body = req.body;
        int n = count_digits(body);
        json j;
        j["numeros"] = n;
        res.set_content(j.dump(), "application/json");
    });

    const int PORT = 8002;
    printf("Slave Numeros listening on %d\n", PORT);
    svr.listen("0.0.0.0", PORT);
    return 0;
}
