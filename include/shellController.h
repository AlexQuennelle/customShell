#pragma once

#include "launcher.hpp"
#include "shellBackend.hpp"
#include "statusBar.hpp"

#include <qobject.h>
#include <qquickview.h>

class ShellController : public QObject
{
	Q_OBJECT; // NOLINT

	public:
	explicit ShellController(ShellBackend& backend, QObject* parent = nullptr);

	private:
	void InitStatusBars();

	void OnActiveWindowChanged(const QString& output,
							   std::optional<WindowInfo&> window);
	void OnWorkspacesChanged(const QString& output, QList<Workspace*>& group);

	void OnRequestShowLauncher(QStringView mode);
	void OnRequestHideLauncher();

	std::optional<ShellBackend&> backend;
	std::map<QString, std::unique_ptr<StatusBar>> statusBars;
	Launcher launcher;
};
