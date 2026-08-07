#ifndef BANNER_GRABBER_HPP
#define BANNER_GRABBER_HPP

#include <string>

class BannerGrabber {
public:

	static std::string read_banner(int socket_fd, int timeout_sec = 2);
};

#endif
