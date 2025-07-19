#ifndef SIGNUP_HANDLER_HPP
#define SIGNUP_HANDLER_HPP

#include "../APHTTP/server/route.hpp"
#include "../APHTTP/server/server.hpp"
#include "../APHTTP/utils/response.hpp"
#include "system.hpp"

class AuthenticatedPageHandler : public RequestHandler {
public:
    AuthenticatedPageHandler(const std::string& pagePath, System* sys)
      : page_(pagePath), sys_(sys) {}

    Response* callback(Request* req) override {
        if (req->getSessionId().empty()) {
            return Response::redirect("/login");
        }
        return page_.callback(req);
    }

private:
    ShowPage page_;
    System* sys_;
};

class SignupHandler : public RequestHandler {
public:
    SignupHandler(System* sys) : sys_(sys) {}
    Response* callback(Request* req) override;

private:
    System* sys_;
};

class LoginHandler : public RequestHandler {
public:
    LoginHandler(System* sys) : sys_(sys) {}
    Response* callback(Request* req) override;

private:
    System* sys_;
};

class MainHandler : public RequestHandler {
public:
    MainHandler(System* sys) : sys_(sys) {}
    Response* callback(Request* req) override;

private:
    System* sys_;
};

class LogoutHandler : public RequestHandler {
public:
    LogoutHandler(System* s) { sys_ = s; }
    Response* callback(Request* req);
private:
    System* sys_;
};

class AddTaskHandler : public RequestHandler {
public:
    AddTaskHandler(System* s) { sys_ = s; }
    Response* callback(Request* req);
private:
    System* sys_;
};

class DeleteTaskHandler : public RequestHandler {
public:
    DeleteTaskHandler(System* sys) : sys_(sys) {}
    Response* callback(Request* req);
private:
    System* sys_;
};

class EditTaskHandler : public RequestHandler {
public:
    EditTaskHandler(System* sys) : sys_(sys) {}
    Response* callback(Request* req);
private:
    System* sys_;
};

class AddEventHandler : public RequestHandler {
public:
    AddEventHandler(System* sys) : sys_(sys) {}

    Response* callback(Request* req) override;

private:
    System* sys_;
};

class InvitationsAPIHandler : public RequestHandler {
public:
    InvitationsAPIHandler(System* sys) : sys_(sys) {}
    Response* callback(Request* req) override;

private:
    System* sys_;
};

class ReportHandler : public RequestHandler {
public:
    ReportHandler(System* sys) : sys_(sys) {}
    Response* callback(Request* req) override;

private:
    System* sys_;
};

class AcceptInvitationHandler : public RequestHandler {
public:
    AcceptInvitationHandler(System* sys) : sys_(sys) {}
    Response* callback(Request* req) override;

private:
    System* sys_;
};

class RejectInvitationHandler : public RequestHandler {
public:
    RejectInvitationHandler(System* sys) : sys_(sys) {}
    Response* callback(Request* req) override;

private:
    System* sys_;
};

#endif