#include <iostream>
#include <cstdlib>      // getenv
#include "httplib.h"    // cpp-httplib

int main() {
    httplib::Server app;

    app.Get("/", [](const httplib::Request&, httplib::Response& res) {
        res.set_content("Hola desde C++ en Render", "text/plain");
    });

    app.Get("/health", [](const httplib::Request&, httplib::Response& res) {
        res.set_content("OK", "text/plain");
    });

    // Render te pasa el puerto en la variable de entorno PORT
    const char* p = std::getenv("PORT");
    int port = p ? std::stoi(p) : 8080;

    std::cout << "Listening on port " << port << std::endl;

    // IMPORTANTE en Render: escuchar en 0.0.0.0
    app.listen("0.0.0.0", port);

    return 0;
}
