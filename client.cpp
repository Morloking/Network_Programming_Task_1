#include "client.h"

#include <cstdint>
#include <string>

#include <winsock2.h>     
#include <ws2tcpip.h> 

namespace client {
	Client::Client() {
		Init();
	}
	Client::~Client() {
		if (sock_ != INVALID_SOCKET) { closesocket(sock_); }
		if (wsa_initialized_) { WSACleanup(); }
	}
	bool Client::Init() {
		WSADATA wsadata{};
		if (WSAStartup(MAKEWORD(2, 2), &wsadata) != 0) { return false; }
		wsa_initialized_ = true;
		return true;
	}
	bool Client::Connect(const std::string& host, uint16_t port) {
		if (sock_ != INVALID_SOCKET) { closesocket(sock_); sock_ = INVALID_SOCKET; }
		
		addrinfo hints{};
		hints.ai_family = AF_UNSPEC;
		hints.ai_socktype = SOCK_STREAM;
		hints.ai_protocol = IPPROTO_TCP;

		std::string port_str = std::to_string(port);
		
		addrinfo* result = nullptr;
		if (getaddrinfo(host.c_str(), port_str.c_str(), &hints, &result) != 0) { return false; }

		for (addrinfo* addr_inf = result; addr_inf != nullptr; addr_inf = addr_inf->ai_next) {
			sock_ = socket(addr_inf->ai_family, addr_inf->ai_socktype, addr_inf->ai_protocol);
			if (sock_ == INVALID_SOCKET) { continue; }
			if (connect(sock_, addr_inf->ai_addr, static_cast<int>(addr_inf->ai_addrlen)) == SOCKET_ERROR) {
				closesocket(sock_);
				sock_ = INVALID_SOCKET;
				continue;
			}
			break;
		}
		freeaddrinfo(result);

		return sock_ != INVALID_SOCKET;

	}
	bool Client::Send(const std::string& data) {
		if (sock_ == INVALID_SOCKET) { return false; }
		auto send_result = send(sock_, data.c_str(), static_cast<int>(data.length()), 0);
		return (send_result != SOCKET_ERROR && send_result == static_cast<int>(data.length()));
	}
	bool Client::Receive(std::string& out_str) {
		if (sock_ == INVALID_SOCKET) { return false; }
		out_str.resize(4096);
		auto receive_result = recv(sock_, out_str.data(), static_cast<int>(out_str.length()), 0);
		if (receive_result > 0) {
			out_str.resize(receive_result);
			return true;
		}
		if (receive_result == SOCKET_ERROR || receive_result == 0) { out_str.clear();  return false; }
		return false;
	}
	bool Client::IsInitialized() const { return wsa_initialized_; }
}