// master.cpp
#include "httplib.h"
#include "json.hpp"
#include <future>
#include <string>
#include <iostream>

using json = nlohmann::json;
using namespace httplib;

bool is_healthy(const std::string& host, int port) {
    Client cli(host.c_str(), port);
    cli.set_read_timeout(5, 0);
    auto res = cli.Get("/health");
    return res && res->status == 200;
}

json post_text(const std::string& host, int port, const std::string& path, const std::string& text) {
    Client cli(host.c_str(), port);
    cli.set_read_timeout(10, 0);
    auto res = cli.Post(path.c_str(), text, "text/plain");
    if (!res || res->status != 200) {
        return json::object();
    }
    try {
        return json::parse(res->body);
    } catch (...) {
        return json::object();
    }
}

int main() {
    Server svr;

    const std::string slave1_host = "slave_letras";
    const int slave1_port = 8001;

    const std::string slave2_host = "slave_numeros";
    const int slave2_port = 8002;

    svr.Post("/process", [&](const Request& req, Response& res){
        std::string body = req.body;

        // Check health first
        if (!is_healthy(slave1_host, slave1_port) || !is_healthy(slave2_host, slave2_port)) {
            res.status = 503;
            json j; j["error"] = "One or more slaves unavailable";
            res.set_content(j.dump(), "application/json");
            return;
        }

        // Launch parallel tasks
        auto f1 = std::async(std::launch::async, [&](){
            return post_text(slave1_host, slave1_port, "/letras", body);
        });

        auto f2 = std::async(std::launch::async, [&](){
            return post_text(slave2_host, slave2_port, "/numeros", body);
        });

        json r1 = f1.get();
        json r2 = f2.get();

        json out;
        int letras = r1.value("letras", 0);
        int numeros = r2.value("numeros", 0);
        out["letras"] = letras;
        out["numeros"] = numeros;
        out["total"] = letras + numeros;
        res.set_content(out.dump(), "application/json");
    });

    const int PORT = 8000;
    printf("Master listening on %d\n", PORT);
    svr.listen("0.0.0.0", PORT);
    return 0;
}
