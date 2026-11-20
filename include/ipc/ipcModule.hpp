#pragma once

#include <QLocalServer>
#include <QObject>

class IPCModule : public QObject
{
	Q_OBJECT; // NOLINT

	public:
	IPCModule(QObject* parent = nullptr);
	~IPCModule() override;

	private:
	QLocalServer IPC;
	std::string IPCAddr;
	std::vector<QLocalSocket*> connections;
};
