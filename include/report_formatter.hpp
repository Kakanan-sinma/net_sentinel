#ifndef REPORT_FORMATTER_HPP
#define REPORT_FORMATTER_HPP

#include "socket_scanner.hpp"
#include <vector>

class ReportFormatter{
public:
	static void print_header(const std::string& target_ip, int start_port, int end_port, int threads);
	static void print_result(const ScanResult& result);
	static void print_summary(const std::vector<ScanResult>& results, double elapsed_seconds);
};

#endif
