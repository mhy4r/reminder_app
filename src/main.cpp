#include <iostream>
#include "system.hpp"
#include "../APHTTP/server/server.hpp"
#include "date.hpp"
#include "../handlers/handler.hpp"

void mapServerPaths(Server& server, System* sys) {
    server.setNotFoundErrPage("static/404.html");

    server.get("/", new ShowPage("static/signup.html"));
    server.get("/signup.css", new ShowFile("static/signup.css", "text/css"));
    server.get("/signup.js", new ShowFile("static/signup.js", "application/javascript"));
    server.post("/signup", new SignupHandler(sys));

    server.get("/login", new ShowPage("static/login.html"));
    server.post("/login", new LoginHandler(sys));

    server.get("/main", new MainHandler(sys));
}


int main(int argc, char* argv[])
{
    try {
        System system;
        system.read_csv(argv[argc-1]);
        // system.run();
        int port = argc > 2 ? std::stoi(argv[1]) : 5000;
        Server server(port);
        mapServerPaths(server, &system);
        std::cout << "Server running on port: " << port << std::endl;
        server.run();
    }
    catch (const std::invalid_argument& e) {
        std::cerr << e.what() << std::endl;
    }
    catch (const Server::Exception& e) {
        std::cerr << e.getMessage() << std::endl;
    }
    return 0;
}
