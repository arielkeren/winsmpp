#pragma once

#include <ws2tcpip.h>

#include "Request.h"
#include "Response.h"

constexpr unsigned short DEFAULT_SMPP_PORT = 2775;

class Client {
   public:
    Client();

    ~Client();

    void connect(const std::string& host,
                 unsigned short port = DEFAULT_SMPP_PORT);

    void send(const Request& request) const;

    Response receive() const;

   private:
    SOCKET m_socket;
};
