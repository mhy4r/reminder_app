#include "handler.hpp"
#include "../../APHTTP/utils/response.hpp"
#include <sstream>

Response* SignupHandler::callback(Request* req) {
    std::string username = '"' + req->getBodyParam("username") + '"';
    std::string password = '"' + req->getBodyParam("password") + '"';

    std::vector<std::string> tokens = {
        "POST", "signup", "?", "username", username, "password", password
    };

    try {
        sys_->command_handler(tokens);

        auto* res = new Response(Response::Status::ok);
        res->setHeader("Content-Type", "text/html");
        res->setSessionId(username);

        std::ostringstream html;
        html << "<!DOCTYPE html><html><head>"
             << "<meta http-equiv='refresh' content='2;url=/main'>"
             << "<link rel='stylesheet' href='/static/css/styles.css'>"
             << "<title>Signup Success</title></head><body>"
             << "<div class='form-container'>"
             << "<h2>Signup Successful</h2>"
             << "<p>User <strong>" << username << "</strong> created successfully.</p>"
             << "<p>Redirecting to main page...</p>"
             << "</div></body></html>";

        res->setBody(html.str());
        return res;

    } catch (const std::invalid_argument& ex) {
        std::ostringstream os;
        os << "<h3>Error: " << ex.what() << "</h3><a href='/signup'>Back to signup</a>";

        auto* res = new Response(Response::Status::badRequest);
        res->setHeader("Content-Type", "text/html");
        res->setBody(os.str());
        return res;
    }
}

Response* LoginHandler::callback(Request* req) {
    std::string username = '"' + req->getBodyParam("username") + '"';
    std::string password = '"' + req->getBodyParam("password") + '"';

    std::vector<std::string> tokens = {
        "POST", "login", "?", "username", username, "password", password
    };

    try {
        sys_->command_handler(tokens);
        auto* res = Response::redirect("/main");
        res->setSessionId(username);
        return res;
    } catch (const std::invalid_argument& ex) {
        auto* res = new Response(Response::Status::badRequest);
        res->setHeader("Content-Type", "text/html");
        res->setBody("<h3>Login failed: " + std::string(ex.what()) + "</h3><a href='/login'>Try again</a>");
        return res;
    }
}

Response* MainHandler::callback(Request* req) {
    try {
        if (req->getSessionId().empty()) return Response::redirect("/login");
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

Response* LogoutHandler::callback(Request*) {
    try {
        sys_->logout();
        auto* res = Response::redirect("/login");
        res->setSessionId("");
        return res;
    } catch (...) {
        auto* res = new Response(Response::Status::unauthorized);
        res->setHeader("Content-Type", "text/html");
        res->setBody("<h3>You are not logged in.</h3><a href='/login'>Login</a>");
        return res;
    }
}

Response* AddTaskHandler::callback(Request* req) {
    std::string date = req->getBodyParam("date");
    std::string time = req->getBodyParam("time");
    std::string title = req->getBodyParam("title");
    std::string description = req->getBodyParam("description");

    std::vector<std::string> tokens = {
        "POST", "task", "?", "date", date, "time", time, "title", title
    };
    std::vector<bool> given_opt = {false};

    if (!description.empty()) {
        tokens.push_back("description");
        tokens.push_back(description);
        given_opt[0] = true;
    }

    try {
        sys_->should_be_loggedin();
        sys_->command_handler(tokens);
        return Response::redirect("/main");
    } catch (const std::invalid_argument& ex) {
        auto* res = new Response(Response::Status::badRequest);
        res->setHeader("Content-Type", "text/html");
        res->setBody("<h3>Task creation failed: " + std::string(ex.what()) + "</h3><a href='/add_task'>Try again</a>");
        return res;
    }
}

Response* DeleteTaskHandler::callback(Request* req) {
    try {
        std::string taskId = req->getQueryParam("task_id");
        if (taskId.empty()) {
            throw Server::Exception("Missing task_id");
        }

        std::vector<std::string> tokens = {
            "DELETE", "task", "?", "task_id", taskId
        };
        sys_->should_be_loggedin();
        sys_->command_handler(tokens);

        auto* res = new Response(Response::Status::ok);
        res->setHeader("Content-Type", "text/html");
        std::ostringstream os;
        os << "<p>Task " << taskId << " deleted successfully.</p>"
            << "<p><a href='/main'>Back to Main</a></p>";
        res->setBody(os.str());
        return res;
    }
    catch (const std::invalid_argument& ex) {
        auto* res = new Response(Response::Status::badRequest);
        res->setHeader("Content-Type", "text/html");
        std::ostringstream os;
        os << "<h3>Error: " << ex.what() << "</h3>"
            << "<p><a href='/delete_task'>Back to Delete Task</a></p>";
        res->setBody(os.str());
        return res;
    }
    catch (const std::exception& ex) {
        auto* res = new Response(Response::Status::internalServerError);
        res->setHeader("Content-Type", "text/html");
        std::ostringstream os;
        os << "<h3>Server error: " << ex.what() << "</h3>"
            << "<p><a href='/delete_task'>Back to Delete Task</a></p>";
        res->setBody(os.str());
        return res;
    }
}

Response* EditTaskHandler::callback(Request* req) {
    std::string id = req->getBodyParam("task_id");
    std::string date = req->getBodyParam("date");
    std::string time = req->getBodyParam("time");
    std::string title = req->getBodyParam("title");
    std::string desc = req->getBodyParam("description");

    std::vector<std::string> tokens = {
        "PUT", "task", "?", "task_id", id
    };

    std::vector<std::pair<std::string, std::string>> optionals = {
        {"date", date}, {"time", time}, {"title", title}, {"description", desc}
    };

    bool atLeastOne = false;
    for (const auto& [k, v] : optionals) {
        if (!v.empty()) {
            tokens.push_back(k);
            tokens.push_back(v);
            atLeastOne = true;
        }
    }

    if (!atLeastOne) {
        auto* res = new Response(Response::Status::badRequest);
        res->setHeader("Content-Type", "text/html");
        res->setBody("<p>At least one optional field must be provided.</p><a href='/edit_task'>Back</a>");
        return res;
    }

    try {
        sys_->should_be_loggedin();
        sys_->command_handler(tokens);
        auto* res = new Response(Response::Status::ok);
        res->setHeader("Content-Type", "text/html");
        res->setBody("<p>Task edited successfully.</p><a href='/main'>Go to Main</a>");
        return res;
    } catch (std::invalid_argument& e) {
        auto* res = new Response(Response::Status::badRequest);
        res->setHeader("Content-Type", "text/html");
        res->setBody(std::string("<p>Error: ") + e.what() + "</p><a href='/edit_task'>Back</a>");
        return res;
    }
}

Response* AddEventHandler::callback(Request* req) {
    try {
        std::string type = req->getBodyParam("event_type");

        std::vector<std::string> tokens = {"POST"};

        if (type == "normal") {
            tokens.push_back("event");
            tokens.push_back("?");
            tokens.insert(tokens.end(), {
                "date", req->getBodyParam("date"),
                "start_time", req->getBodyParam("start_time"),
                "duration", req->getBodyParam("duration"),
                "title", '"' + req->getBodyParam("title") + '"'
            });
            if (!req->getBodyParam("description").empty()) {
                tokens.push_back("description");
                tokens.push_back('"' + req->getBodyParam("description") + '"');
            }
        }
        else if (type == "join") {
            tokens.push_back("join_event");
            tokens.push_back("?");
            tokens.insert(tokens.end(), {
                "guests", '"' + req->getBodyParam("guests") + '"',
                "date", req->getBodyParam("date"),
                "start_time", req->getBodyParam("start_hour"),
                "end_time", req->getBodyParam("end_hour"),
                "title", '"' + req->getBodyParam("title") + '"'
            });
            if (!req->getBodyParam("description").empty()) {
                tokens.push_back("description");
                tokens.push_back('"' + req->getBodyParam("description") + '"');
            }
        }
        else if (type == "periodic") {
            tokens.push_back("periodic_event");
            tokens.push_back("?");
            std::string freq = req->getBodyParam("periodic_type");
            tokens.push_back("type");
            tokens.push_back(freq);

            if (freq == "Daily") {
                tokens.insert(tokens.end(), {
                    "start_date", req->getBodyParam("start_date"),
                    "end_date", req->getBodyParam("end_date"),
                    "start_time", req->getBodyParam("start_time"),
                    "duration", req->getBodyParam("duration"),
                    "title", req->getBodyParam("title")
                });
                if (!req->getBodyParam("description").empty()) {
                    tokens.push_back("description");
                    tokens.push_back('"' + req->getBodyParam("description") + '"');
                }
            } else if (freq == "Weekly") {
                tokens.insert(tokens.end(), {
                    "start_date", req->getBodyParam("start_date"),
                    "end_date", req->getBodyParam("end_date"),
                    "start_time", req->getBodyParam("start_time"),
                    "duration", req->getBodyParam("duration"),
                    "title", '"' + req->getBodyParam("title") + '"',
                    "week_days", req->getBodyParam("weekdays")
                });
                if (!req->getBodyParam("description").empty()) {
                    tokens.push_back("description");
                    tokens.push_back('"' + req->getBodyParam("description") + '"');
                }
            } else if (freq == "Monthly") {
                tokens.insert(tokens.end(), {
                    "start_date", req->getBodyParam("start_date"),
                    "end_date", req->getBodyParam("end_date"),
                    "start_time", req->getBodyParam("start_time"),
                    "duration", req->getBodyParam("duration"),
                    "title", '"' + req->getBodyParam("title") + '"',
                    "day", req->getBodyParam("day_of_month")
                });
                if (!req->getBodyParam("description").empty()) {
                    tokens.push_back("description");
                    tokens.push_back('"' + req->getBodyParam("description") + '"');
                }
            }
        }
        sys_->should_be_loggedin();
        std::cout << "\n\n\n\n\n\n\n\n\n\n\n\n";
        for (auto& x : tokens)
            std::cout << x << ",";
        std::cout << "\n\n\n\n\n\n\n\n\n\n\n\n";
        sys_->command_handler(tokens);

        auto* res = new Response(Response::Status::ok);
        res->setHeader("Content-Type", "text/html");
        res->setBody("<h3>Event created successfully!</h3><a href='/main'>Back to main</a>");
        return res;
    } catch (const std::invalid_argument& ex) {
        auto* res = new Response(Response::Status::badRequest);
        res->setHeader("Content-Type", "text/html");
        res->setBody("<h3>Error: " + std::string(ex.what()) + "</h3><a href='/add_event'>Try again</a>");
        return res;
    }
}

Response* InvitationsAPIHandler::callback(Request*) {
    try {
        sys_->should_be_loggedin();
        auto invites = sys_->get_invitations();

         std::ostringstream body;
        body << "[";

        for (size_t i = 0; i < invites.size(); ++i) {
            auto& inv = invites[i];
            std::string rawTitle = inv->get_title();
            for (size_t pos = 0; (pos = rawTitle.find('"', pos)) != std::string::npos; pos += 2) {
                rawTitle.insert(pos, "\\");
            }
            body << "{"
                 << "\"id\":" << inv->get_id() << ","
                 << "\"title\":\"" << rawTitle << "\","
                 << "\"date\":\"" << inv->get_date().print_date() << "\","
                 << "\"start\":" << inv->get_start_hour() << ","
                 << "\"end\":" << inv->get_interval().second
                 << "}";

            if (i < invites.size() - 1)
                body << ",";
        }

        body << "]";

        Response* res = new Response(Response::Status::ok);
        res->setHeader("Content-Type", "application/json");
        res->setBody(body.str());
        return res;
    }
    catch (...) {
        Response* res = new Response(Response::Status::unauthorized);
        res->setHeader("Content-Type", "text/plain");
        res->setBody("Unauthorized");
        return res;
    }
}

Response* ReportHandler::callback(Request* req) {
    try {
        sys_->should_be_loggedin();

        std::string to = req->getQueryParam("to");
        std::string from = req->getQueryParam("from");
        std::string type = req->getQueryParam("type");
        std::vector<std::string> tokens = {
            "GET", "report", "?"
        };

        tokens.push_back("to");
        tokens.push_back(to);

        if (!from.empty()) {
            tokens.push_back("from");
            tokens.push_back(from);
        }

        if (type != "everything") {
            tokens.push_back("type");
            tokens.push_back(type);
        }

        sys_->command_handler(tokens);

        std::ostringstream out;
        std::streambuf* old = std::cout.rdbuf(out.rdbuf());
        sys_->command_handler(tokens);
        std::cout.rdbuf(old);

        auto* res = new Response(Response::Status::ok);
        res->setHeader("Content-Type", "text/plain");
        res->setBody(out.str());
        return res;

    } catch (const std::invalid_argument& ex) {
        auto* res = new Response(Response::Status::badRequest);
        res->setHeader("Content-Type", "text/plain");
        res->setBody("Error: " + std::string(ex.what()));
        return res;
    }
}

Response* AcceptInvitationHandler::callback(Request* req) {
    if (req->getSessionId().empty()) {
        return Response::redirect("/login");
    }

    std::string idStr = req->getBodyParam("invitation_id");
    if (idStr.empty()) {
        auto res = new Response(Response::Status::badRequest);
        res->setHeader("Content-Type", "text/plain");
        res->setBody("Missing invitation_id");
        return res;
    }

    try {
        sys_->confirm_invitation(idStr);
        auto res = new Response(Response::Status::ok);
        res->setHeader("Content-Type", "text/plain");
        res->setBody("OK");
        return res;
    } catch (const std::exception& e) {
        auto res = new Response(Response::Status::internalServerError);
        res->setHeader("Content-Type", "text/plain");
        res->setBody(std::string("Error: ") + e.what());
        return res;
    }
}

Response* RejectInvitationHandler::callback(Request* req) {
    if (req->getSessionId().empty()) {
        return Response::redirect("/login");
    }

    std::string idStr = req->getBodyParam("invitation_id");
    if (idStr.empty()) {
        auto res = new Response(Response::Status::badRequest);
        res->setHeader("Content-Type", "text/plain");
        res->setBody("Missing invitation_id");
        return res;
    }

    try {
        sys_->reject_invitation(idStr);
        auto res = new Response(Response::Status::ok);
        res->setHeader("Content-Type", "text/plain");
        res->setBody("OK");
        return res;
    } catch (const std::exception& e) {
        auto res = new Response(Response::Status::internalServerError);
        res->setHeader("Content-Type", "text/plain");
        res->setBody(std::string("Error: ") + e.what());
        return res;
    }
}
