#include "socket_scanner.hpp"
#include "banner_grabber.hpp"

#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/select.h>
#include <thread>
#include <mutex>
#include <atomic>

namespace NetSentinel{
	bool isValidIPv4(const std::string& ip){
		struct sockaddr_in sa;
		return inet_pton(AF_INET, ip.c_str(), &(sa.sin_addr)) == 1;
	}
}

SocketScanner::SocketScanner(std::string target_ip, int timeout_sec)
	:target_ip_(target_ip), timeout_sec_(timeout_sec){}

ScanResult SocketScanner::scan_port(int port, bool grab_banner){
	ScanResult result{port, false, ""};

	int sock = socket(AF_INET, SOCK_STREAM, 0);
	if(sock < 0) return result;

	int flags = fcntl(sock, F_GETFL, 0);
	fcntl(sock, F_SETFL, flags | O_NONBLOCK);

	struct sockaddr_in server_addr{};
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(port);
	inet_pton(AF_INET, target_ip_.c_str(), &server_addr.sin_addr);

	int res = connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));
	if(res < 0){
		if(errno == EINPROGRESS){
			fd_set write_fds;
			FD_ZERO(&write_fds);
			FD_SET(sock, &write_fds);

			struct timeval tv;
			tv.tv_sec = timeout_sec_;
			tv.tv_usec = 0;

			if(select(sock + 1, nullptr, &write_fds, nullptr, &tv) > 0){
				int so_error = 0;
				socklen_t len = sizeof(so_error);
				getsockopt(sock, SOL_SOCKET, SO_ERROR, &so_error, &len);
				if(so_error == 0){
					result.is_open = true;
				}
			}
		}
	}else{
		result.is_open = true;
	}

	if(result.is_open && grab_banner){
		result.banner = BannerGrabber::read_banner(sock, timeout_sec_);
	}


	close(sock);
	return result;
}

std::vector<ScanResult> SocketScanner::scan_range(int start_port, int end_port, int num_threads, bool grab_banner){
	std::vector<ScanResult> results;
	std::mutex results_mutex;
	std::atomic<int> current_port(start_port);

	auto worker = [&](){
		while(true){
			int port = current_port.fetch_add(1);
			if(port > end_port) break;

			ScanResult res = scan_port(port, grab_banner);
			if(res.is_open){
				std::lock_guard<std::mutex> lock(results_mutex);
				results.push_back(res);
			}
		}
	};

	std::vector<std::thread> threads;
	for(int i = 0; i < num_threads; ++i){
		threads.emplace_back(worker);
	}

	for(auto& t : threads){
		if(t.joinable()) t.join();
	}

	return results;
}


