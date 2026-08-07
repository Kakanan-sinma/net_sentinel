#include "socket_scanner.hpp"
#include "report_formatter.hpp"
#include <iostream>
#include <string>
#include <chrono>
#include <algorithm>

int main(int argc, char* argv[]){
	if(argc < 4){
		std::cout << "Usage: " << argv[0] << " <Target_IP> <Start_Port> <End_Port> [Threads] [--banner]\n";
		std::cout << "Example: " << argv[0] << " 127.0.0.1 1 1000 32 --banner\n";
		return 1;
	}

	std::string target_ip = argv[1];
	int start_port = std::stoi(argv[2]);
	int end_port = std::stoi(argv[3]);
	int threads = (argc >= 5 && std::string(argv[4]) != "--banner") ? std::stoi(argv[4]) : 16;

	bool grab_banner = false;
	for(int i = 1; i < argc; ++i){
		if(std::string(argv[i]) == "--banner"){
			grab_banner = true;
			break;
		}
	}

	ReportFormatter::print_header(target_ip, start_port, end_port, threads);

	SocketScanner scanner(target_ip);

	auto start_time = std::chrono::high_resolution_clock::now();

	std::vector<ScanResult> results = scanner.scan_range(start_port, end_port, threads, grab_banner);

	auto end_time = std::chrono::high_resolution_clock::now();
	std::chrono::duration<double> elapsed = end_time - start_time;

	std::sort(results.begin(), results.end(), [](const ScanResult& a, const ScanResult& b){
		return a.port < b.port;
	});

	for(const auto& res : results){
		ReportFormatter::print_result(res);
	}

	ReportFormatter::print_summary(results, elapsed.count());

	return 0;
}
