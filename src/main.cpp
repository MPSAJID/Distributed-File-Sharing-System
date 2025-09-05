#include <Poco/Net/HTTPServer.h>
#include <Poco/Net/HTTPRequestHandler.h>
#include <Poco/Net/HTTPRequestHandlerFactory.h>
#include <Poco/Net/HTTPServerRequest.h>
#include <Poco/Net/HTTPServerResponse.h>
#include <Poco/Util/ServerApplication.h>
#include <iostream>

#include "Poco/DateTime.h"
#include "Poco/DateTimeFormatter.h"

using namespace Poco::Net;
using namespace Poco::Util;
using namespace std;

// A simple request handler
class HelloRequestHandler : public HTTPRequestHandler {
public:
    void handleRequest(HTTPServerRequest& request, HTTPServerResponse& response) override {
        response.setStatus(HTTPResponse::HTTP_OK);
        response.setContentType("text/plain");

        ostream& out = response.send();
        // out << "Hello, World! From Poco Server 🚀" << endl;

        if(request.getURI() == "/hello"){
            out<<"hello from c++ server"<<endl;
        }else if(request.getURI() == "/ping"){
            out<<"pong\n";
        }else if(request.getURI() == "/time"){
            out<<"time on server is : "<<Poco::DateTimeFormatter::format(Poco::DateTime(), "%d-%m-%Y %H:%M:%S\n");
        }else{
            out<<"route not found\n";
        }

    }
};

// Factory to create handlers
class HelloRequestHandlerFactory : public HTTPRequestHandlerFactory {
public:
    HTTPRequestHandler* createRequestHandler(const HTTPServerRequest& request) override {
        return new HelloRequestHandler;
    }
};

// The main server app
class HelloServerApp : public ServerApplication {
protected:
    int main(const vector<string>& args) override {
        HTTPServer s(new HelloRequestHandlerFactory(), ServerSocket(9090), new HTTPServerParams);
        s.start();
        cout << "Server started on http://localhost:9090/" << endl;

        waitForTerminationRequest(); // wait for CTRL-C or kill
        s.stop();

        return Application::EXIT_OK;
    }
};

int main(int argc, char** argv) {
    HelloServerApp app;
    return app.run(argc, argv);
}
