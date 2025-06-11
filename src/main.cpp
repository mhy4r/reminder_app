#include <iostream>
#include "system.hpp"
#include "../APHTTP/server/server.hpp"
#include "date.hpp"
#include "../handlers/handler.hpp"

void mapServerPaths(Server& server, System* sys) {
    server.setNotFoundErrPage("static/404.html");

    server.get("/signup", new ShowPage("static/signup.html"));
    server.get("/signup.css", new ShowFile("static/signup.css", "text/css"));
    server.get("/signup.js", new ShowFile("static/signup.js", "application/javascript"));
    server.post("/signup", new SignupHandler(sys));

    server.get("/login", new ShowPage("static/login.html"));
    server.post("/login", new LoginHandler(sys));
    
    server.get("/main", new ShowPage("static/main.html"));
    server.get("/main.css", new ShowFile("static/main.css", "text/css"));
    server.get("/main.js", new ShowFile("static/main.js", "application/javascript"));
    server.get("/main", new MainHandler(sys));
    server.get("/", new ShowPage("static/main.html"));
    server.get("/", new MainHandler(sys));
    server.post("/logout", new LogoutHandler(sys));

    server.get("/add_task", new ShowPage("static/add_task.html"));
    server.get("/add_task.js", new ShowFile("static/add_task.js", "application/javascript"));
    server.post("/add_task", new AddTaskHandler(sys));

    server.get("/delete_task", new ShowPage("static/delete_task.html"));
    server.get("/delete_task.css", new ShowFile("static/delete_task.css", "text/css"));
    server.get("/delete_task.js", new ShowFile("static/delete_task.js", "application/javascript"));
    server.post("/task/delete", new DeleteTaskHandler(sys));

    server.get("/edit_task", new ShowPage("static/edit_task.html"));
    server.get("/edit_task.js", new ShowFile("static/edit_task.js", "application/javascript"));
    server.post("/edit_task", new EditTaskHandler(sys));

    server.get("/add_event", new ShowPage("static/add_event.html"));
    server.get("/add_event.css", new ShowFile("static/add_event.css", "text/css"));
    server.get("/add_event.js", new ShowFile("static/add_event.js", "application/javascript"));
    server.post("/add_event", new AddEventHandler(sys));

    server.get("/invitations", new ShowPage("static/invitations.html"));
    server.get("/invitations.css", new ShowFile("static/invitations.css", "text/css"));
    server.get("/invitations.js", new ShowFile("static/invitations.js", "application/javascript"));
    server.get("/api/invitations", new InvitationsAPIHandler(sys));

    server.get("/reports", new ShowPage("static/reports.html"));
    server.get("/reports.css", new ShowFile("static/reports.css", "text/css"));
    server.get("/reports.js", new ShowFile("static/reports.js", "application/javascript"));
    server.get("/api/report", new ReportHandler(sys));

}

int main(int argc, char* argv[])
{
    try {
        System system;
        system.read_csv(argv[argc-1]);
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
