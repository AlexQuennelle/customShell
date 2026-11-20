#include "shellBackend.hpp"
#include "compositors/niriBackend.h"
#include "compositors/waylandBackend.hpp"
#include "workspace/extWorkspaceManager.h"
#include "workspace/niriWorkspaceManager.h"

#include <filesystem>
#include <unistd.h>

ShellBackend::ShellBackend(QObject* parent) : QObject(parent)
{
	// TODO: Broadcast socket location to external processes
	std::string runtimeDir{std::getenv("XDG_RUNTIME_DIR")};
	// std::string sockName{IPC_SOCKET_NAME};
	// this->IPCAddr = runtimeDir + '/' + sockName;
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
		// setenv("SHELL_SOCKET", this->IPCAddr.c_str(), 1);
		qDebug() << "Creating IPC socket at" << this->IPCAddr;
		this->connect(&this->IPC, &QLocalServer::newConnection,
					  [this]() -> void
					  {
						  this->connections.emplace_back(
							  this->IPC.nextPendingConnection());
						  qDebug() << "New IPC connection";
						  auto* sock{this->connections.back()};
						  sock->waitForConnected();
						  connect(sock, &QLocalSocket::readyRead,
								  [sock, this]() -> void
								  {
									  auto message{sock->readAll()};
									  qDebug() << message;
									  sock->write("WOOHOO\n");
								  });
						  connect(sock, &QLocalSocket::disconnected,
								  [sock, this]() -> void
								  {
									  qDebug() << "Disconnecting";
									  std::erase(this->connections, sock);
								  });
					  });
		this->IPC.listen(this->IPCAddr.c_str());
	}

	this->compositor = std::make_unique<niri::NiriBackend>();
	this->connect(compositor.get(), &niri::NiriBackend::ActiveWindowChanged,
				  this, &ShellBackend::ActiveWindowChanged);
	this->workspaceManager = std::make_unique<niri::WorkspaceManager>(
		dynamic_cast<niri::NiriBackend&>(*compositor));
	this->connect(workspaceManager.get(), &IWorkspaceManager::WorkspacesChanged,
				  this, &ShellBackend::WorkspacesChanged);
	this->connect(&this->clockTimer, &QTimer::timeout, [this]() -> void
				  { emit this->TimeUpdated(QDateTime::currentDateTime()); });
	this->clockTimer.start(100);
	emit this->TimeUpdated(QDateTime::currentDateTime());
	// this->compositor = std::make_unique<WaylandBackend>();
	// this->workspaceManager = std::make_unique<WLWorkspaceManager>();
}
ShellBackend::~ShellBackend()
{
	if (!this->IPCAddr.empty())
	{
		this->IPC.close();
		this->IPC.removeServer(this->IPCAddr.c_str());
	}
};

auto ShellBackend::GetWorkspaces(const QString& outputName) -> QList<Workspace*>
{
	return workspaceManager->GetWorkspaces(outputName);
}
void ShellBackend::CreateWorkspace(const QString& name)
{
	workspaceManager->CreateWorkspace(name);
}
void ShellBackend::RemoveWorkspace(const QString& id)
{
	workspaceManager->RemoveWorkspace(id);
}
void ShellBackend::SetWorkspaceOutput(const QString& id,
									  const QString& outputName)
{
	workspaceManager->SetWorkspaceOutput(id, outputName);
}
void ShellBackend::SetWorkspaceName(const QString& id, const QString& name)
{
	workspaceManager->SetWorkspaceName(id, name);
}
void ShellBackend::SetWorkspaceIndex(const QString& id, uint64_t index)
{
	workspaceManager->SetWorkspaceIndex(id, index);
}
void ShellBackend::ActivateWorkspace(const QString& id)
{
	workspaceManager->ActivateWorkspace(id);
};
