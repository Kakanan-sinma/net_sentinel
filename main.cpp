#include "socket_scanner.hpp"
#include "report_formatter.hpp"

#include <iostream>
#include <string>
#include <chrono>
#include <vector>

int main(int argc, char* argv[]){
	if(argc < 5){
		std::cout << "Usage: " << argv[0] << " <IP> <Start Port> <End Port> <Threads> [--banner] [-o output.json]\n";
		return 1;
	}

	std::string target_ip = argv[1];
	int start_port = 0;
	int end_port = 0;
	int num_threads = 1;

	try{
		start_port = std::stoi(argv[2]);
		end_port = std::stoi(argv[3]);
		num_threads = std::stoi(argv[4]);
	}catch(const std::exception& e){
		std::cerr << "X Error: Invalid numerical arguments for ports or threads.\n";
		return 1;
	}

	if(!NetSentinel::isValidIPv4(target_ip)){
		std::cerr << "X Error: Invalid IPv4 Address format: '" << target_ip << "'\n";
		std::cerr << "Please provide a valid IP address (e.g., 127.0.0.1 or 45.33.32.156)\n";
		return 1;
	}

	bool grab_banner = false;
	std::string output_json_file = "";

	for(int i = 5; i < argc; ++i){
		std::string arg = argv[i];
		if(arg == "--banner"){
			grab_banner = true;
		}else if(arg == "-o" && i + 1 < argc){
			output_json_file = argv[++i];
		}
	}

	std::cout << "=====================================================\n";
	std::cout << " [NET_SENTINEL] Starting Scan Session\n";
	std::cout << " Target IP : " << target_ip << "\n";
	std::cout << " Port Range: " << start_port << " - " << end_port << "\n";
	std::cout << " Threads   : " << num_threads << "\n";
	std::cout << "=====================================================\n";

	auto start_time = std::chrono::high_resolution_clock::now();

	SocketScanner scanner(target_ip);
	std::vector<ScanResult> open_ports = scanner.scan_range(
		start_port, end_port, num_threads, grab_banner
	);

	auto end_time = std::chrono::high_resolution_clock::now();
	std::chrono::duration<double> elapsed = end_time - start_time;

	ReportFormatter::print_summary(open_ports, elapsed.count());

	if(!output_json_file.empty()){
		NetSentinel::saveToJSON(output_json_file, target_ip, open_ports, elapsed.count());
	}

	return 0;
}
