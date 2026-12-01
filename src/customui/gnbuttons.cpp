#include "gnbuttons.h"
#include <QPainter>
#include <QStyleOption>
#include <QEnterEvent>
#include <QApplication>
#include <QTimer>
#include <QStyle>
#include <QCursor>
#include <QMessageBox>
#include "utils.hpp"

#ifdef Q_OS_WIN
namespace
{
class PopupMouseMoveEvent : public QEvent
{
public:
	static Type eventType()
	{
		static const Type type = static_cast<Type>(QEvent::registerEventType());
		return type;
	}

	 explicit PopupMouseMoveEvent(const QPoint& globalPos)
		: QEvent(eventType()), m_globalPos(globalPos)
	{
	}

	QPoint globalPos() const
	{
		return m_globalPos;
	}

private:
	QPoint m_globalPos;
};
}

BasePopupButton* BasePopupButton::s_mouseHookOwner = nullptr;
#endif

BasePushButton::BasePushButton(QWidget* parent)
	: QAbstractButton(parent)
{
	setAttribute(Qt::WA_Hover);
}

BasePushButton::~BasePushButton() = default;

void BasePushButton::setRadius(int xRadius, int yRadius)
{
	m_nXRadius = xRadius;
	m_nYRadius = yRadius;
	update();
}

void BasePushButton::setBorder(int border)
{
	m_nBorder = border;
	update();
}

void BasePushButton::setSpacing(int spacing)
{
	m_nSpacing = spacing;
	update();
}

void BasePushButton::setMargins(const QMargins& margins)

{
	m_margins = margins;
	update();
}

void BasePushButton::setBgColor(QColor color, QColor hoverColor, QColor downColor)
{
	m_colorBg = color;
	m_colorBgHover = hoverColor;
	m_colorBgDown = downColor;
	update();
}

void BasePushButton::setBorderColor(QColor color, QColor hoverColor, QColor downColor)
{
	m_colorBorder = color;
	m_colorBorderHover = hoverColor;
	m_colorBorderDown = downColor;
	update();
}

void BasePushButton::setTextColor(QColor color, QColor hoverColor, QColor downColor)
{
	m_colorText = color;
	m_colorTextHover = hoverColor;
	m_colorTextDown = downColor;
	update();
}

void BasePushButton::enterEvent(QEnterEvent* event)
{
	Q_UNUSED(event)
	m_bHover = true;
	update();
	QAbstractButton::enterEvent(event);
}

void BasePushButton::leaveEvent(QEvent* event)
{
	Q_UNUSED(event)
	m_bHover = false;
	update();
	QAbstractButton::leaveEvent(event);
}

void BasePushButton::paintEvent(QPaintEvent* event)
{
	Q_UNUSED(event)

	QPainter p(this);
	p.setRenderHint(QPainter::Antialiasing);

	// choose background color
	QColor bg = palette().color(QPalette::Window);
	if (isDown() && m_colorBgDown.isValid())
		bg = m_colorBgDown;
	else if (m_bHover && m_colorBgHover.isValid())
		bg = m_colorBgHover;
	else if (m_colorBg.isValid())
		bg = m_colorBg;

	// choose border color
	QColor border = m_colorBorder;
	if (isDown() && m_colorBorderDown.isValid())
		border = m_colorBorderDown;
	else if (m_bHover && m_colorBorderHover.isValid())
		border = m_colorBorderHover;

	// choose text color
	QColor textColor = palette().color(QPalette::Text);
	if (isDown() && m_colorTextDown.isValid())
		textColor = m_colorTextDown;
	else if (m_bHover && m_colorTextHover.isValid())
		textColor = m_colorTextHover;
	else if (m_colorText.isValid())
		textColor = m_colorText;

	QRectF r = rect();
	// adjust for half border so stroke stays inside
	if (m_nBorder > 0)
	{
		qreal half = m_nBorder / 2.0;
		r.adjust(half, half, -half, -half);
	}

	{
		// QPen pen(border.isValid() ? border : Qt::NoPen);
		// 大坑，border是QColor类型，Qt::NoPen是个枚举类型，类型不同。三木运算符会将两个类型汇总成同一个类型（未知类型），导致border为无效颜色时，无法设置为NoPen
		
		// draw bg and border
		p.save();

		QBrush brush(bg.isValid() ? bg : palette().button().color());
		QPen pen(Qt::NoPen);
		if (border.isValid())
		{
			pen.setStyle(Qt::SolidLine);
			pen.setColor(border);
		}

		if (m_nBorder > 0)
			pen.setWidth(m_nBorder);

		p.setPen(pen);
		p.setBrush(brush);
		if (m_nXRadius >= 0 && m_nYRadius >= 0)
			p.drawRoundedRect(r, m_nXRadius, m_nYRadius);
		else
			p.drawRect(r);

		p.restore();
	}

	// draw icon and text centered
	int spacing = m_nSpacing;
	if (spacing < 0)
	{
		// use style default margin as a reasonable spacing
		spacing = style()->pixelMetric(QStyle::PM_ButtonMargin, nullptr, this);
		if (spacing < 0) spacing = 4;
	}

	const QIcon ic = icon();
	const QString txt = text();
	QSize iconSz = ic.isNull() ? QSize(0,0) : iconSize();
	QFontMetrics fm(font());
	int textW = txt.isEmpty() ? 0 : fm.horizontalAdvance(txt);
	int textH = txt.isEmpty() ? 0 : fm.height();

	int totalW = iconSz.width() + (iconSz.width() && !txt.isEmpty() ? spacing : 0) + textW;
	int startX = int(r.left() + (r.width() + m_margins.left() - m_margins.right() - totalW) / 2);
	int centerY = int(r.top() + (r.height() + m_margins.top() - m_margins.bottom()) / 2);

	// draw icon
	if (!ic.isNull())
	{
		QRect iconRect(startX, centerY - iconSz.height()/2, iconSz.width(), iconSz.height());
		ic.paint(&p, iconRect);
	}

	// draw text
	if (!txt.isEmpty())
	{
		int textStartX = startX;
		if (!iconSz.isNull())
			textStartX += (iconSz.width() + spacing);

		p.save();
		p.setPen(textColor);
		QRect textRect(textStartX, centerY - textH/2, textW+1, textH);
		p.drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter, txt);
		p.restore();
	}
}

BaseRadioButton::BaseRadioButton(QWidget* parent)
	: QRadioButton(parent)
{
}


BaseRadioButton::~BaseRadioButton() = default;

BasePopupButton::BasePopupButton(QWidget* parent /* = nullptr */)
	:BasePushButton(parent)
{
	m_popupTimer = new QTimer(this);
	m_popupTimer->setInterval(100);
	connect(m_popupTimer, &QTimer::timeout, this, &BasePopupButton::onPopupTimeout);
	connect(qApp, &QGuiApplication::applicationStateChanged, this, &BasePopupButton::onAppStateChanged);
	connect(qApp, &QGuiApplication::focusWindowChanged, this, &BasePopupButton::onFocusWindowChanged);
	
	installEventFilter(this);
}

BasePopupButton::~BasePopupButton()
{
	if (!m_bUseTimerToHidePopup)
		stopMouseHook();
}

void BasePopupButton::setPopupSpacing(int spacing)
{
	m_nPopupSpacing = spacing;
}

void BasePopupButton::setPopupDirection(Direction direction)
{
	m_popupDirection = direction;
}

void BasePopupButton::setPopupWidget(QWidget* popupWidget)
{
	// TODO: 应该将popupWidget的mouseTracking属性还原
	if (m_popupWidget)
		m_popupWidget->removeEventFilter(this);

	m_popupWidget = popupWidget;
	if (m_popupWidget)
	{
		m_popupWidget->setMouseTracking(true);
		m_popupWidget->installEventFilter(this);
		adjustPopupWidget();
	}
}

bool BasePopupButton::eventFilter(QObject* watched, QEvent* event)
{
	if (QEvent::Enter == event->type())
	{
		if (watched == this)
		{
			if (m_bUseTimerToHidePopup)
				m_popupTimer->stop();
			else
				stopMouseHook();

			showPopupWidget();
			return true;
		}
	}
	else if (QEvent::Leave == event->type())
	{
		if (watched == this || watched == m_popupWidget)
		{
			if (m_bUseTimerToHidePopup)
				m_popupTimer->start();
			else
				startMouseHook();

			hidePopupWidget();
			return true;
		}
	}

	return BasePushButton::eventFilter(watched, event);
}

bool BasePopupButton::event(QEvent* event)
{
#ifdef Q_OS_WIN
	if (event->type() == PopupMouseMoveEvent::eventType())
	{
		auto* mouseMoveEvent = static_cast<PopupMouseMoveEvent*>(event);
		handleMouseMove(mouseMoveEvent->globalPos());
		return true;
	}
#endif

	return BasePushButton::event(event);
}

#ifdef Q_OS_WIN
LRESULT CALLBACK BasePopupButton::mouseHookProc(int code, WPARAM wParam, LPARAM lParam)
{
	if (code == HC_ACTION && wParam == WM_MOUSEMOVE && s_mouseHookOwner)
	{
		const auto* mouseData = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
		QCoreApplication::postEvent(
			s_mouseHookOwner,
			new PopupMouseMoveEvent(QPoint(mouseData->pt.x, mouseData->pt.y)));
	}

	return CallNextHookEx(nullptr, code, wParam, lParam);
}
#endif

void BasePopupButton::startMouseHook()
{
#ifdef Q_OS_WIN
	if (m_mouseHook)
		return;

	if (s_mouseHookOwner && s_mouseHookOwner != this)
		s_mouseHookOwner->stopMouseHook();

	// 通过鼠标钩子检测鼠标位置判断当前popupWidget是否应该隐藏，仅作为一种可行的实现方法，不用优先使用
	// GPT答鼠标钩子触发比较频繁，性能应该会比100ms定时器差
	// TODO: 测一下两种方式的性能

	m_mouseHook = SetWindowsHookExW(
		WH_MOUSE_LL,
		&BasePopupButton::mouseHookProc,
		GetModuleHandleW(nullptr),
		0);
	if (m_mouseHook)
		s_mouseHookOwner = this;
#else
	Q_ASSERT(false);
	QMessageBox::warning(nullptr, __FUNCTION__, QString("%1: %2").arg(__FUNCTION__).arg("The function is not implemented on this platform, and the hidden logic of the pop-up widget is affected. Please check the code"));
#endif // Q_OS_WIN
}

void BasePopupButton::stopMouseHook()
{
#ifdef Q_OS_WIN
	if (m_mouseHook)
	{
		UnhookWindowsHookEx(m_mouseHook);
		m_mouseHook = nullptr;
	}

	if (s_mouseHookOwner == this)
		s_mouseHookOwner = nullptr;
#else
	Q_ASSERT(false);
	QMessageBox::warning(nullptr, __FUNCTION__, QString("%1: %2").arg(__FUNCTION__).arg("The function is not implemented on this platform, and the hidden logic of the pop-up widget is affected. Please check the code"));
#endif // Q_OS_WIN
}

void BasePopupButton::handleMouseMove(const QPoint& globalPos)
{
	if (!m_popupWidget || !m_popupWidget->isVisible())
	{
		if (m_bUseTimerToHidePopup)
			m_popupTimer->stop();
		else
			stopMouseHook();
		return;
	}

	if (!isMouseInShowPopupArea(globalPos))
		hidePopupWidget(true);
}


void BasePopupButton::setUseTimerToHidePopup(bool bUse)
{
	m_popupTimer->stop();

	// 只在Windows上实现了非QTimer方式隐藏popup的方式，其他平台还是要用QTimer
#ifdef Q_OS_WIN
	stopMouseHook();
	m_bUseTimerToHidePopup = bUse;
#else
	m_bUseTimerToHidePopup = true;
#endif
}

void BasePopupButton::showPopupWidget()
{
	QRect popupWidgetGlobalGeo = adjustPopupWidget();
	if (m_popupWidget)
	{
		m_popupWidget->show();
		m_popupWidget->raise();
	}

	m_bHover = true;
	update();
}

void BasePopupButton::hidePopupWidget(bool bForce)
{
	if (bForce || !isMouseInShowPopupArea())
	{
		if (m_popupWidget)
			m_popupWidget->hide();

		m_bHover = false;
		update();
	}
}

QRect BasePopupButton::adjustPopupWidget()
{
	if (!m_popupWidget)
		return QRect();

	// compute button rect in global coordinates
	QRect btnGlobalRect(mapToGlobal(QPoint(0, 0)), size());
	// ensure popup has a reasonable size
	QSize popupSz = m_popupWidget->size();

	QPoint popupTopLeft(0, 0);
	switch (m_popupDirection)
	{
	case BasePopupButton::Direction::Left:
	{
		popupTopLeft.setX(btnGlobalRect.left() - m_nPopupSpacing - popupSz.width());
		popupTopLeft.setY(btnGlobalRect.top() + (btnGlobalRect.height() - popupSz.height()) / 2);
	}
	break;
	case BasePopupButton::Direction::Top:
	{
		popupTopLeft.setX(btnGlobalRect.left() + (btnGlobalRect.width() - popupSz.width()) / 2);
		popupTopLeft.setY(btnGlobalRect.top() - m_nPopupSpacing - popupSz.height());
	}
	break;
	case BasePopupButton::Direction::Right:
	{
		popupTopLeft.setX(btnGlobalRect.right() + m_nPopupSpacing);
		popupTopLeft.setY(btnGlobalRect.top() + (btnGlobalRect.height() - popupSz.height()) / 2);
	}
	break;
	case BasePopupButton::Direction::Bottom:
	{
		popupTopLeft.setX(btnGlobalRect.left() + (btnGlobalRect.width() - popupSz.width()) / 2);
		popupTopLeft.setY(btnGlobalRect.bottom() + m_nPopupSpacing);
	}
	break;
	default:
		break;
	}

	if (m_popupWidget->parentWidget() && !m_popupWidget->isWindow())
	{
		// if m_popupWidget has parent widget and isn't a window, need to convert to the coordinates of the parent widget
		popupTopLeft = m_popupWidget->parentWidget()->mapFromGlobal(popupTopLeft);
	}

	m_popupWidget->move(popupTopLeft);
	return QRect(popupTopLeft, m_popupWidget->size());
}

QRect BasePopupButton::getGlobalSafeGeometry(QRect btnRect, QRect popupRect)
{
	// popupWidget与按钮之间的空白区域，鼠标在此区域移动时不应该隐藏popupWidget

	if (!m_popupWidget)
		return QRect();

	if (btnRect.isNull())
		btnRect = QRect(mapToGlobal(QPoint(0, 0)), size());
	if (popupRect.isNull())
		popupRect = QRect(m_popupWidget->mapToGlobal(QPoint(0, 0)), m_popupWidget->size());

	int nLeft = std::min(btnRect.right(), popupRect.right());
	int nTop = std::min(btnRect.bottom(), popupRect.bottom());
	int nRight = std::max(btnRect.left(), popupRect.left());
	int nBottom = std::max(btnRect.top(), popupRect.top());
	QRect safeGeometry(
		std::min(nLeft, nRight),
		std::min(nTop, nBottom),
		std::abs(nRight - nLeft),
		std::abs(nBottom - nTop));

	return safeGeometry;
}

bool BasePopupButton::isMouseInShowPopupArea()
{
	return isMouseInShowPopupArea(QCursor::pos());
}

bool BasePopupButton::isMouseInShowPopupArea(const QPoint& mouseGlobalPos)
{
	QRect btnRect(mapToGlobal(QPoint(0, 0)), size());
	// 如果还没有设置popupWidget，就让popupRect与btnRect相同，相当于只判断鼠标是否在按钮上，不影响后面的结果
	QRect popupRect = m_popupWidget ? QRect(m_popupWidget->mapToGlobal(QPoint(0, 0)), m_popupWidget->size()) : btnRect;

	return btnRect.contains(mouseGlobalPos) || popupRect.contains(mouseGlobalPos) || getGlobalSafeGeometry().contains(mouseGlobalPos);
}

void BasePopupButton::onPopupTimeout()
{
	hidePopupWidget();
}

void BasePopupButton::onAppStateChanged(Qt::ApplicationState state)
{
	if (state != Qt::ApplicationActive)
		hidePopupWidget(true);
}

void BasePopupButton::onFocusWindowChanged(QWindow* focusWindow)
{
	if (!focusWindow)
	{
		hidePopupWidget(true);
		return;
	}

	const QWindow* buttonWindow = window() ? window()->windowHandle() : nullptr;
	const QWindow* popupWindow = m_popupWidget ? m_popupWidget->windowHandle() : nullptr;

	// 焦点仍然属于当前按钮、弹窗或遮罩窗口时，不隐藏
	if (focusWindow != buttonWindow &&
		focusWindow != popupWindow)
	{
		hidePopupWidget(true);
	}
}

// TODO: 是否需要增加高分屏适配的函数，比如dpiScaled(width)

PrimaryPushButton::PrimaryPushButton(QWidget* parent)
	: BasePushButton(parent)
{
	QColor yellow(255, 219, 41);
	QColor black(33, 36, 41);
	setBgColor(yellow, black);
	setTextColor(black, yellow);
	setRadius(25, 30);
	setSpacing(28);
	QFont textFont = font();
	textFont.setBold(true);
	textFont.setPixelSize(20);
	setFont(textFont);

	resize(200, 60);
}

PrimaryPushButton::~PrimaryPushButton() = default;

SecondaryPushButton::SecondaryPushButton(QWidget* parent)
	:BasePushButton(parent)
{
	QColor grayDark(92, 94, 98);
	QColor grayLight(118, 120, 123);
	QColor black(41, 44, 48);
	QColor textColor(229, 229, 229);
	setBgColor(black);
	setBorderColor(grayDark, grayLight);
	setTextColor(textColor);
	setBorder(2);
	setRadius(4, 4);
	setSpacing(6);

	resize(60, 26);
}

SecondaryPushButton::~SecondaryPushButton() = default;