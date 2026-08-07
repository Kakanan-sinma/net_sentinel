#include "report_formatter.hpp"
#include <iostream>
#include <iomanip>

#define GREEN "\033[32m"
#define CYAN  "\033[36m"
#define RESET "\033[0m"

void ReportFormatter::print_header(const std::string& target_ip, int start_port, int end_port, int threads){
	std::cout << CYAN << "=================================================\n";
	std::cout << " [NET_SENTINEL] Starting Scan Session\n";
	std::cout << " Target IP : " << target_ip << "\n";
	std::cout << " Port Range: " << start_port << " - " << end_port << "\n";
	std::cout << " Threads   : " << threads << "\n";
	std::cout << "=====================================================\n" << RESET;
}

void ReportFormatter::print_result(const ScanResult& result){
	if(result.is_open){
		std::cout << GREEN << "[+] PORT " << std::setw(5) << result.port << " [OPEN]" << RESET;
		if(!result.banner.empty()){
			std::cout << " | Banner: " << result.banner;
		}
		std::cout << "\n";
	}
}

void ReportFormatter::print_summary(const std::vector<ScanResult>& results, double elapsed_seconds){
	std::cout << CYAN << "------------------------------------------------\n";
	std::cout << " Scan Completed!\n";
	std::cout << " Total Open Ports Found: " << results.size() << "\n";
	std::cout << " Time Elapsed          : " << std::fixed << std::setprecision(2) << elapsed_seconds << " seconds\n";
	std::cout << "=====================================================\n" << RESET;
}
