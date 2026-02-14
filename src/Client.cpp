#include "Client.h"

#include <winsock2.h>
#include <ws2tcpip.h>

#include <cstddef>
#include <stdexcept>
#include <vector>

#include "Request.h"
#include "Response.h"

constexpr size_t BUFFER_SIZE = 4096;
constexpr unsigned char WINSOCK_MAJOR = 2;
constexpr unsigned char WINSOCK_MINOR = 2;

Client::Client() : m_socket(INVALID_SOCKET) {
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(WINSOCK_MAJOR, WINSOCK_MINOR), &wsa)) {
        throw std::runtime_error("WSAStartup failed");
    }

    m_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (m_socket == INVALID_SOCKET) {
        throw std::runtime_error("Failed to create socket");
    }
}

Client::~Client() {
    if (m_socket != INVALID_SOCKET) {
        closesocket(m_socket);
        WSACleanup();
    }
}

void Client::connect(const std::string& host, unsigned short port) {
    if (m_socket == INVALID_SOCKET) {
        throw std::runtime_error("Socket is not initialized");
    }

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(port);

    if (inet_pton(AF_INET, host.c_str(), &server.sin_addr) <= 0) {
        throw std::runtime_error("Invalid address");
    }

    if (::connect(m_socket, (sockaddr*)&server, sizeof(server)) ==
        SOCKET_ERROR) {
        throw std::runtime_error("Failed to connect to server");
    }
}

void Client::send(const Request& request) const {
    std::vector<std::byte> serialized_request = request.serialize();
    ::send(m_socket, reinterpret_cast<const char*>(serialized_request.data()),
           serialized_request.size(), 0);
}

Response Client::receive() const {
    std::string response;
    char buffer[BUFFER_SIZE];

    while (true) {
        int bytes = recv(m_socket, buffer, sizeof(buffer), 0);
        if (bytes < 0) {
            throw std::runtime_error("Failed to receive response");
        }
        if (bytes == 0) {
            break;
        }

        response.append(buffer, bytes);

        if (bytes < static_cast<int>(sizeof(buffer))) {
            break;
        }
    }

    if (response.empty()) {
        throw std::runtime_error("Failed to receive response");
    }

    return Response(response);
}
