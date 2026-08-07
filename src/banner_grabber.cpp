#include "banner_grabber.hpp"
#include <unistd.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <cstring>

std::string BannerGrabber::read_banner(int socket_fd, int timeout_sec){
	fd_set read_fds;
	FD_ZERO(&read_fds);
	FD_SET(socket_fd, &read_fds);

	struct timeval tv;
	tv.tv_sec = timeout_sec;
	tv.tv_usec = 0;

	int select_res = select(socket_fd + 1, &read_fds, nullptr, nullptr, &tv);
	if(select_res > 0 && FD_ISSET(socket_fd, &read_fds)){
		char buffer[1024];
		std::memset(buffer, 0, sizeof(buffer));

		const char* probe = "HEAD / HTTP/1.0\r\n\r\n";
		send(socket_fd, probe, std::strlen(probe), MSG_NOSIGNAL);

		ssize_t bytes_read = recv(socket_fd, buffer, sizeof(buffer) - 1, 0);
		if(bytes_read > 0){
			std::string banner(buffer);
			size_t pos = banner.find_first_of("\r\n");
			if(pos != std::string::npos){
				banner = banner.substr(0, pos);
			}
			return banner;
		}
	}
	return "Unknown / No Banner";
}
