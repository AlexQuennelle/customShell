#include "ipc/ipcModule.hpp"

#include "ipc/messages.hpp"

#include <QDebug>
#include <QLocalSocket>
#include <filesystem>

IPCModule::IPCModule(QObject* parent) : QObject(parent)
{
	std::string runtimeDir{std::getenv("XDG_RUNTIME_DIR")};
	this->IPCAddr = runtimeDir + '/' + IPC_SOCKET_NAME;
	bool IPCExists{std::filesystem::exists(this->IPCAddr)};
	if (IPCExists)
	{
		this->IPCAddr = "";
		qDebug()
			<< "IPC socket already exists. Shell instance will not connect.";
	}
	else
	{
		qDebug() << "Creating IPC socket at" << this->IPCAddr;
		auto connectionHandler = [this]() -> void
		{
			this->connections.emplace_back(this->IPC.nextPendingConnection());
			qDebug() << "New IPC connection";
			auto* sock{this->connections.back()};
			auto readHandler = [sock]() -> void
			{
				auto message{sock->readAll()};
				// TODO: Add message parsing
				qDebug() << message;

				IPC::Response response{
					IPC::ResponseSuccess("Request Handled!"),
				};
				auto out{
					glz::write<glzOpts{}>(response).value_or("ERROR") + '\n',
				};
				sock->write(out.c_str());
			};
			auto disconnectHandler = [sock, this]() -> void
			{
				qDebug() << "Disconnecting";
				std::erase(this->connections, sock);
			};
			sock->waitForConnected();
			connect(sock, &QLocalSocket::readyRead, readHandler);
			connect(sock, &QLocalSocket::disconnected, disconnectHandler);
		};
		this->connect(&this->IPC, &QLocalServer::newConnection,
					  connectionHandler);
		this->IPC.listen(this->IPCAddr.c_str());
	}
}
IPCModule::~IPCModule()
{
	if (!this->IPCAddr.empty())
	{
		this->IPC.close();
		this->IPC.removeServer(this->IPCAddr.c_str());
	}
};
