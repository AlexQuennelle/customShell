#include "launcher.hpp"

Launcher::Launcher(QWindow* parent) : QQuickView(parent) { }

auto Launcher::GetPosition() const -> QPointF { return this->position; }
auto Launcher::GetWidth() const -> qreal { return this->launcherWidth; }
auto Launcher::GetHeight() const -> qreal { return this->launcherHeight; }

void Launcher::Show(const QStringView mode, const QPointF pos)
{
	if (!this->visible)
	{
		QRect clickable{
			static_cast<int>(this->position.x()),
			static_cast<int>(this->position.y()),
			static_cast<int>(this->launcherWidth),
			static_cast<int>(this->launcherHeight),
		};
		this->setMask(QRegion(clickable));
		this->position = pos;
		emit this->positionChanged();
		this->QQuickView::show();
	}
	this->visible = true;
}
void Launcher::Hide()
{
	if (this->visible)
		this->QQuickView::hide();
	this->visible = false;
}
void Launcher::Toggle(const QPointF pos)
{
	this->visible = !this->visible;
	if (this->visible)
	{
		QRect clickable{
			static_cast<int>(this->position.x()),
			static_cast<int>(this->position.y()),
			static_cast<int>(this->launcherWidth),
			static_cast<int>(this->launcherHeight),
		};
		this->setMask(QRegion(clickable));
		this->position = pos;
		emit this->positionChanged();
		this->QQuickView::show();
	}
	else
	{
		this->QQuickView::hide();
	}
}
