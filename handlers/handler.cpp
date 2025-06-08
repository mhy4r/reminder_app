#include "handler.hpp"
#include "../../APHTTP/utils/response.hpp"
#include <sstream>

Response* SignupHandler::callback(Request* req) {
    std::string username = req->getBodyParam("username");
    std::string password = req->getBodyParam("password");

    std::cout << "[DEBUG] SignupHandler got: " << username << ", " << password << std::endl;

    std::vector<std::string> tokens = {
        "POST", "signup", "?", "username", username, "password", password
    };

    try {
        sys_->command_handler(tokens);

        auto* res = new Response(Response::Status::ok);
        res->setHeader("Content-Type", "text/html");
        res->setBody("<p>Signup successful!</p><a href='/'>Back</a>");
        return res;

    } catch (const std::invalid_argument& ex) {
        std::ostringstream os;
        os << "<h3>Error: " << ex.what() << "</h3><a href='/'>Back to signup</a>";

        auto* res = new Response(Response::Status::badRequest);
        res->setHeader("Content-Type", "text/html");
        res->setBody(os.str());
        return res;
    }
}

Response* LoginHandler::callback(Request* req) {
    std::string username = req->getBodyParam("username");
    std::string password = req->getBodyParam("password");

    std::vector<std::string> tokens = {
        "POST", "login", "?", "username", username, "password", password
    };

    try {
        sys_->command_handler(tokens);
        return Response::redirect("/main");
    } catch (const std::invalid_argument& ex) {
        auto* res = new Response(Response::Status::badRequest);
        res->setHeader("Content-Type", "text/html");
        res->setBody("<h3>Login failed: " + std::string(ex.what()) + "</h3><a href='/login'>Try again</a>");
        return res;
    }
}

Response* MainHandler::callback(Request*) {
    try {
        sys_->should_be_loggedin();

        std::ifstream in("static/main.html");
        std::stringstream buffer;
        buffer << in.rdbuf();

        auto* res = new Response(Response::Status::ok);
        res->setHeader("Content-Type", "text/html");
        res->setBody(buffer.str());
        return res;

    } catch (...) {
        auto* res = new Response(Response::Status::unauthorized);
        res->setHeader("Content-Type", "text/html");
        res->setBody("<h3>Please login first.</h3><a href='/login'>Login</a>");
        return res;
    }
}
