#pragma once
#include <QPushButton>
#include <QRadioButton>
#include <QMargins>
#include <QPointer>
#include <QPoint>

// Windows.h中将min、max定义为了宏，与std::min、std::max冲突，可以通过定义NOMINMAX宏解决
#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

class QTimer;

class BasePushButton : public QAbstractButton
{
	Q_OBJECT
public:
	BasePushButton(QWidget* parent = nullptr);
	~BasePushButton();

	void setRadius(int xRadius, int yRadius);
	void setBorder(int border);
	void setSpacing(int spacing);
	void setMargins(const QMargins& margins);
	void setMargins(int left, int top, int right, int bottom);

	void setBgColor(QColor color, QColor hoverColor = QColor(), QColor downColor = QColor());
	void setBorderColor(QColor color, QColor hoverColor = QColor(), QColor downColor = QColor());
	void setTextColor(QColor color, QColor hoverColor = QColor(), QColor downColor = QColor());

protected:
	void enterEvent(QEnterEvent* event) override;
	void leaveEvent(QEvent* event) override;
	void paintEvent(QPaintEvent* event) override;

protected:
	bool m_bHover = false;
	int m_nXRadius = 0;
	int m_nYRadius = 0;
	int m_nBorder = 0;
	int m_nSpacing = -1;
	QMargins m_margins = { 4,4,4,4 };
	QColor m_colorBg;
	QColor m_colorBgHover;
	QColor m_colorBgDown;
	QColor m_colorBorder;
	QColor m_colorBorderHover;
	QColor m_colorBorderDown;
	QColor m_colorText;
	QColor m_colorTextHover;
	QColor m_colorTextDown;
};

class BaseRadioButton : public QRadioButton
{
	Q_OBJECT
public:
	BaseRadioButton(QWidget* parent = nullptr);
	~BaseRadioButton();
};

class BasePopupButton : public BasePushButton
{
	Q_OBJECT
public:
	enum class Direction { Left = 0, Top, Right, Bottom };

	BasePopupButton(QWidget* parent = nullptr);
	~BasePopupButton();

	void setPopupSpacing(int spacing);
	void setPopupDirection(Direction direction);
	void setPopupWidget(QWidget* popupWidget);

protected:
	bool eventFilter(QObject* watched, QEvent* event) override;
	bool event(QEvent* event) override;

	void setUseTimerToHidePopup(bool bUse);
	void showPopupWidget();
	void hidePopupWidget(bool bForce = false);
	QRect adjustPopupWidget();
	QRect getGlobalSafeGeometry(QRect btnRect = QRect(), QRect popupRect = QRect());
	bool isMouseInShowPopupArea();
	bool isMouseInShowPopupArea(const QPoint& mouseGlobalPos);

protected slots:
	void onPopupTimeout();
	void onAppStateChanged(Qt::ApplicationState state);
	void onFocusWindowChanged(QWindow* focusWindow);

private:
#ifdef Q_OS_WIN
	static LRESULT CALLBACK mouseHookProc(int code, WPARAM wParam, LPARAM lParam);
#endif
	void startMouseHook();
	void stopMouseHook();
	void handleMouseMove(const QPoint& globalPos);

private:
#ifdef Q_OS_WIN
	static BasePopupButton* s_mouseHookOwner;
	HHOOK m_mouseHook = nullptr;
#endif // Q_OS_WIN

	int m_nPopupSpacing = 8;
	Direction m_popupDirection = Direction::Left;
	QTimer* m_popupTimer = nullptr;
	QPointer<QWidget> m_popupWidget = nullptr;
	bool m_bUseTimerToHidePopup = true;
};

class PrimaryPushButton : public BasePushButton
{
	Q_OBJECT
public:
	PrimaryPushButton(QWidget* parent = nullptr);
	~PrimaryPushButton();
};

class SecondaryPushButton : public BasePushButton
{
	Q_OBJECT
public:
	SecondaryPushButton(QWidget* parent = nullptr);
	~SecondaryPushButton();
};