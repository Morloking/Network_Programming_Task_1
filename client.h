#pragma once

#include <winsock2.h>     
#include <cstdint>
#include <string>

namespace client {
	
	class Client {
	public:
		Client();
		~Client();
		
		bool Connect(const std::string& host, uint16_t port);
		bool Send(const std::string& data);
		bool Receive(std::string& out_str);

		bool IsInitialized() const;
	private:
		bool Init();
		SOCKET sock_ = INVALID_SOCKET;
		bool wsa_initialized_ = false;
	};
}