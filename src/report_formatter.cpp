#include "report_formatter.hpp"
#include <iostream>
#include <iomanip>
#include <fstream>

#define GREEN "\033[32m"
#define CYAN  "\033[36m"
#define RESET "\033[0m"

namespace NetSentinel{
	bool saveToJSON(const std::string& filename, const std::string& target, const std::vector<ScanResult>& results, double elapsed_time){
		std::ofstream file(filename);
		if(!file.is_open()){
			std::cerr << "X Error: Cannot create JSON file: " << filename << "\n";
			return false;
		}
		file << "{\n";
		file << "  \"target\": \"" << target << "\",\n";
		file << "  \"total_open_ports\": " << results.size() << ",\n";
		file << "  \"scan_time_seconds\": " << elapsed_time << ",\n";
		file << "  \"results\": [\n";

		for(size_t i = 0; i < results.size(); ++i){
			file << "	{\n";
			file << "	  \"port\": " << results[i].port << ",\n";
			file << "	  \"status\": \"OPEN\",\n";
			file << "	  \"banner\": \"" << results[i].banner << "\"\n";
			file << "	}" << (i + 1 < results.size() ? "," : "") << "\n";
		}

		file << "  ]\n";
		file << "}\n";

		file.close();
		std::cout << "   [NET_SENTINEL] Scan results saved to: " << filename << "\n";
		return true;
	}
}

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
