#pragma once
#include <QPointer>
#include <QWidget>

class QLabel;
class QHBoxLayout;

class BasePopupWidget : public QWidget
{
	Q_OBJECT
public:
	enum class ArrowDirection { Left, Top, Right, Bottom };

	BasePopupWidget(QWidget* parent = nullptr);
	~BasePopupWidget();

	void setArrow(bool hasArrow, ArrowDirection direction = ArrowDirection::Left);
	void setArrowSize(int width, int height);
	void setRadius(int radiusX, int radiusY);
	void setMargins(const QMargins& margins);
	void setIcon(const QIcon& icon);
	void setText(const QString& text);
	void setCustomWidget(QWidget* widget);

protected:
	void paintEvent(QPaintEvent* event) override;
	void updateContentLayout();

protected:
	bool m_hasArrow = false;
	int m_nArrowWidth = 8;
	int m_nArrowHeight = 8;
	int m_nRadiusX = 4;
	int m_nRadiusY = 4;
	ArrowDirection m_arrowDircion = ArrowDirection::Left;
	QMargins m_margins = { 4,4,4,4 };
	QIcon m_icon;
	QString m_text;
	QLabel* m_iconLabel = nullptr;
	QLabel* m_textLabel = nullptr;
	QHBoxLayout* m_contentLayout = nullptr;
	QPointer<QWidget> m_customWidget = nullptr;
};