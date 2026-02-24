#include <iostream>
#include "httplib.h"
#include "SearchEngine.h"

int main() {
    httplib::Server server;

    SearchEngine engine;
    engine.init("documents.txt");   // 🔥 correct function

    server.Get("/search", [&](const httplib::Request& req, httplib::Response& res) {
        if (!req.has_param("q")) {
            res.status = 400;
            res.set_content("Query missing", "application/json");
            return;
        }

        std::string query = req.get_param_value("q");

        std::string result = engine.searchAPI(query);  // 🔥 correct function

        res.set_content(result, "application/json");
    });

    std::cout << "Server running at http://localhost:18080\n";
    server.listen("0.0.0.0", 18080);
}
