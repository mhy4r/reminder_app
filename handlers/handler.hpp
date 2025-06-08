#ifndef SIGNUP_HANDLER_HPP
#define SIGNUP_HANDLER_HPP

#include "../APHTTP/server/route.hpp"
#include "../APHTTP/server/server.hpp"
#include "../APHTTP/utils/response.hpp"
#include "system.hpp"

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

#endif
