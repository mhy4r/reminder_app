#include <iostream>
#include "system.hpp"
#include "../APHTTP/server/server.hpp"
#include "date.hpp"
#include "../handlers/handler.hpp"

void mapServerPaths(Server& server, System* sys) {
    server.setNotFoundErrPage("static/404.html");
    server.get("/about_me", new AuthenticatedPageHandler("static/about_me.html", sys));

    server.get("/css/styles.css", new ShowFile("static/css/styles.css", "text/css"));
    server.get("/js/common.js", new ShowFile("static/js/common.js", "application/javascript"));

    server.get("/signup", new ShowPage("static/signup.html"));
    server.get("/js/signup.js", new ShowFile("static/js/signup.js", "application/javascript"));
    server.post("/signup", new SignupHandler(sys));

    server.get("/login", new ShowPage("static/login.html"));
    server.get("/js/login.js", new ShowFile("static/js/login.js", "application/javascript"));
    server.post("/login", new LoginHandler(sys));

    server.get("/main", new AuthenticatedPageHandler("static/main.html", sys));
    server.get("/js/main.js", new ShowFile("static/js/main.js", "application/javascript"));
    server.get("/main", new MainHandler(sys));
    server.get("/", new AuthenticatedPageHandler("static/main.html", sys));
    server.get("/", new MainHandler(sys));
    server.post("/logout", new LogoutHandler(sys));

    server.get("/add_task", new AuthenticatedPageHandler("static/add_task.html", sys));
    server.get("/js/add_task.js", new ShowFile("static/js/add_task.js", "application/javascript"));
    server.post("/add_task", new AddTaskHandler(sys));

    server.get("/edit_task", new AuthenticatedPageHandler("static/edit_task.html", sys));
    server.get("/js/edit_task.js", new ShowFile("static/js/edit_task.js", "application/javascript"));
    server.post("/edit_task", new EditTaskHandler(sys));

    server.get("/delete_task", new AuthenticatedPageHandler("static/delete_task.html", sys));
    server.get("/js/delete_task.js", new ShowFile("static/js/delete_task.js", "application/javascript"));
    server.post("/task/delete", new DeleteTaskHandler(sys));

    server.get("/add_event", new AuthenticatedPageHandler("static/add_event.html", sys));
    server.get("/js/add_event.js", new ShowFile("static/js/add_event.js", "application/javascript"));
    server.post("/add_event", new AddEventHandler(sys));

    server.get("/invitations", new AuthenticatedPageHandler("static/invitations.html", sys));
    server.get("/js/invitations.js", new ShowFile("static/js/invitations.js", "application/javascript"));
    server.get("/api/invitations", new InvitationsAPIHandler(sys));

    server.get("/reports", new AuthenticatedPageHandler("static/reports.html", sys));
    server.get("/js/reports.js", new ShowFile("static/js/reports.js", "application/javascript"));
    server.get("/api/report", new ReportHandler(sys));

    server.post("/invitations/accept",  new AcceptInvitationHandler(sys));
server.post("/invitations/reject",  new RejectInvitationHandler(sys));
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
