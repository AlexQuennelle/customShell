#include "ipc/messages.hpp"

#include <cerrno>
#include <cstring>
#include <filesystem>
#include <print>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

auto main(int argc, char* argv[]) -> int
{
	if (argc == 1)
	{
		// TODO: proper help dialog
		std::println("Please provide a message");
		std::exit(0);
	}
	// TODO: Add command parsing
	std::string command{argv[1]};
	IPC::Request request;
	if (command == "Launcher")
	{
		request.request = IPC::RequestLauncher{IPC::LauncherPosition::Button};
	}
	std::string message{
		glz::write<glzOpts{}>(request).value_or("ERROR") + '\n',
	};

	const int socketFD{socket(AF_UNIX, SOCK_STREAM, 0)};
	if (socketFD == -1)
	{
		std::println(stderr, "ERROR: {}", std::strerror(errno));
		std::exit(1);
	}

	sockaddr_un addr{};
	addr.sun_family = AF_UNIX;

	std::string runtimeDir{std::getenv("XDG_RUNTIME_DIR")};
	std::string sockPath{runtimeDir + '/' + IPC_SOCKET_NAME};
	std::strncpy(addr.sun_path, sockPath.c_str(), sockPath.size() + 1);
	const auto addrSize{
		static_cast<socklen_t>(
			offsetof(sockaddr_un, sun_path) + sockPath.size() + 1),
	};

	if (!std::filesystem::exists(sockPath))
	{
		std::println(stderr, "ERROR: Could not connect to shell instance");
		close(socketFD);
		std::exit(1);
	}
	// GROSS
	const int connectResult{
		connect(socketFD, reinterpret_cast<sockaddr*>(&addr), addrSize),
	};
	if (connectResult == -1)
	{
		std::println(stderr, "ERROR: {}", std::strerror(errno));
		close(socketFD);
		std::exit(1);
	}

	std::string_view view{message.subview()};
	while (view.length() > 0)
	{
		const auto written{write(socketFD, view.data(), view.length())};

		if (written > 0)
		{
			view = view.subview(written);
			continue;
		}

		if (written == -1 && errno == EINTR)
		{
			continue;
		}

		std::println(stderr, "ERROR: {}", std::strerror(errno));
		close(socketFD);
		std::exit(1);
	}

	std::array<char, 1024> buffer{};
	std::string response{};
	bool endFound{false};
	while (!endFound)
	{
		const auto byteNum{read(socketFD, buffer.data(), buffer.size())};

		if (byteNum == 0)
		{
			std::println(stderr, "Connection terminated by server");
			break;
		}
		else
		{
			std::string fragment{std::string(buffer.data(), byteNum)};
			size_t end{fragment.find('\n')};

			if (end != -1ul)
			{
				endFound = true;
				fragment = fragment.substr(0, end + 1);
			}

			response.append(fragment);
			continue;
		}

		if (byteNum == -1)
		{
			if (errno == EINTR)
			{
				continue;
			}
			else
			{
				std::println(stderr, "ERROR: {}", std::strerror(errno));
				close(socketFD);
				std::exit(1);
			}
		}
	}
	if (endFound)
	{
		using namespace IPC;
		auto successSwitch = Overload{
			[](std::string string) -> void { std::println("{}", string); },
		};
		auto responseSwitch = Overload{
			[successSwitch](ResponseSuccess success) -> void
			{ std::visit(successSwitch, success.success); },
			[](ResponseError error) -> void
			{ std::println(stderr, "ERROR: {}", error.error); },
		};
		IPC::Response res;
		auto err = glz::read<glzOpts{}>(res, response);
		if (err.ec == glz::error_code::none)
		{
			std::visit(responseSwitch, res.data);
		}
	}

	close(socketFD);
	std::exit(0);
}
