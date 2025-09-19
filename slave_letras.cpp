// slave_letras.cpp
#include "httplib.h"
#include "json.hpp"
#include <string>
#include <cctype>

using json = nlohmann::json;
using namespace httplib;

int count_letters(const std::string &s) {
    int cnt = 0;
    for (unsigned char c : s) if (std::isalpha(c)) ++cnt;
    return cnt;
}

int main() {
    Server svr;

    svr.Get("/health", [](const Request&, Response& res){
        res.set_content("OK", "text/plain");
    });

    svr.Post("/letras", [](const Request& req, Response& res){
        std::string body = req.body;
        int n = count_letters(body);
        json j;
        j["letras"] = n;
        res.set_content(j.dump(), "application/json");
    });

    const int PORT = 8001;
    printf("Slave Letras listening on %d\n", PORT);
    svr.listen("0.0.0.0", PORT);
    return 0;
}
