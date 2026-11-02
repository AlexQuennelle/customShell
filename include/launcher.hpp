#pragma once

#include <QQuickView>

class Launcher : public QQuickView
{
	Q_OBJECT; // NOLINT

	Q_PROPERTY(QPointF position READ GetPosition NOTIFY positionChanged)
	Q_PROPERTY(qreal width READ GetWidth NOTIFY widthChanged)
	Q_PROPERTY(qreal height READ GetHeight NOTIFY heightChanged)

	public:
	Launcher(QWindow* parent = nullptr);

	auto GetPosition() const -> QPointF;
	auto GetWidth() const -> qreal;
	auto GetHeight() const -> qreal;

	signals:
	void positionChanged();
	void widthChanged();
	void heightChanged();

	public slots: // NOLINT
	void Show(const QStringView mode, const QPointF pos = {});
	void Hide();
	void Toggle(const QPointF pos = {});

	private:
	qreal launcherWidth{400.0};
	qreal launcherHeight{600.0};
	QPointF position{0.0, 0.0};
	bool visible{false};
};
