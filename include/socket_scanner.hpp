#ifndef SOCKET_SCANNER_HPP
#define SOCKET_SCANNER_HPP

#include <string>
#include <vector>

struct ScanResult{
	int port;
	bool is_open;
	std::string banner;
};

class SocketScanner{
public:
	SocketScanner(std::string target_ip, int timeout_sec = 2);

	ScanResult scan_port(int port, bool grab_banner = false);

	std::vector<ScanResult> scan_range(int start_port, int end_port, int num_threads = 16, bool grab_banner = false);

private:
	std::string target_ip_;
	int timeout_sec_;
};

namespace NetSentinel{
	bool isValidIPv4(const std::string& ip);
}

#endif
