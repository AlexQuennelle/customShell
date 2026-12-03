#pragma once

#include "ipc/messages.hpp"

#include <QLocalServer>
#include <QObject>

class IPCModule : public QObject
{
	Q_OBJECT; // NOLINT

	public:
	IPCModule(QObject* parent = nullptr);
	~IPCModule() override;

	signals:
	void RequestLauncher(IPC::LauncherPosition);

	private:
	// TODO: Add error handling in return type
	void HandleRequest(IPC::Request request);

	QLocalServer IPC;
	std::string IPCAddr;
	std::vector<QLocalSocket*> connections;
};
