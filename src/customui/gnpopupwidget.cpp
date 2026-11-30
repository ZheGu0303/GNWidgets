#include "gnpopupwidget.h"
#include <QFocusEvent>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QStyle>

BasePopupWidget::BasePopupWidget(QWidget* parent /* = nullptr */)
	:QWidget(parent)
{
	setWindowFlags(windowFlags() | Qt::Tool | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
	setFocusPolicy(Qt::NoFocus);
	setAttribute(Qt::WA_ShowWithoutActivating);
	setAttribute(Qt::WA_TranslucentBackground);

	m_iconLabel = new QLabel(this);
	m_iconLabel->setFixedSize(24, 24);
	m_iconLabel->setScaledContents(true);
	m_iconLabel->hide();

	m_textLabel = new QLabel(this);
	m_textLabel->setTextInteractionFlags(Qt::NoTextInteraction);
	m_textLabel->hide();

	m_contentLayout = new QHBoxLayout(this);
	m_contentLayout->setSpacing(8);
	m_contentLayout->addWidget(m_iconLabel);
	m_contentLayout->addWidget(m_textLabel);
	updateContentLayout();
}

BasePopupWidget::~BasePopupWidget() = default;

void BasePopupWidget::setArrow(bool hasArrow, ArrowDirection direction)
{
	m_hasArrow = hasArrow;
	m_arrowDircion = direction;
	updateContentLayout();
	update();
}

void BasePopupWidget::setArrowSize(int width, int height)
{
	m_nArrowWidth = width;
	m_nArrowHeight = height;
	update();
}

void BasePopupWidget::setRadius(int radiusX, int radiusY)
{
	m_nRadiusX = radiusX;
	m_nRadiusY = radiusY;
}

void BasePopupWidget::setMargins(const QMargins& margins)
{
	m_margins = margins;
	update();
}

void BasePopupWidget::setIcon(const QIcon& icon)
{
	m_icon = icon;
	if (!m_icon.isNull())
		m_iconLabel->setPixmap(m_icon.pixmap(m_iconLabel->size(), QIcon::Normal, QIcon::On));
	m_iconLabel->setVisible(!m_icon.isNull() && m_customWidget.isNull());
	updateContentLayout();
}

void BasePopupWidget::setText(const QString& text)
{
	m_text = text;
	m_textLabel->setText(m_text);
	m_textLabel->setVisible(!m_text.isEmpty() && m_customWidget.isNull());
	updateContentLayout();
}

void BasePopupWidget::setCustomWidget(QWidget* widget)
{
	if (m_customWidget == widget)
		return;

	if (m_customWidget)
		m_customWidget->hide();

	m_customWidget = widget;
	if (m_customWidget)
	{
		m_customWidget->setParent(this);
		m_contentLayout->addWidget(m_customWidget);
		m_customWidget->show();
	}

	const bool useCustomWidget = !m_customWidget.isNull();
	m_iconLabel->setVisible(!useCustomWidget && !m_icon.isNull());
	m_textLabel->setVisible(!useCustomWidget && !m_text.isEmpty());
	updateContentLayout();
}

void BasePopupWidget::updateContentLayout()
{
	if (!m_contentLayout)
		return;

	const int arrowMargin = m_hasArrow ? m_nArrowHeight : 0;
	int left = m_margins.left();
	int top = m_margins.top();
	int right = m_margins.right();
	int bottom = m_margins.bottom();

	if (m_hasArrow)
	{
		switch (m_arrowDircion)
		{
		case ArrowDirection::Left: left += arrowMargin; break;
		case ArrowDirection::Top: top += arrowMargin; break;
		case ArrowDirection::Right: right += arrowMargin; break;
		case ArrowDirection::Bottom: bottom += arrowMargin; break;
		}
	}

	m_contentLayout->setContentsMargins(left, top, right, bottom);
	m_contentLayout->invalidate();
	adjustSize();
}

void BasePopupWidget::paintEvent(QPaintEvent* event)
{
	Q_UNUSED(event)

	QPainter painter(this);
	painter.setRenderHint(QPainter::Antialiasing);

	const QColor border = palette().color(QPalette::Mid);
	const QColor background = palette().color(QPalette::Window);
	painter.save();
	painter.setPen(Qt::NoPen);
	painter.setBrush(background);

	QRect contentRect;
	if (m_hasArrow)
	{
		const qreal centerX = width() / 2.0;
		const qreal centerY = height() / 2.0;
		const qreal arrowSize = 10.0;
		QPolygonF arrow;

		switch (m_arrowDircion)
		{
		case ArrowDirection::Left:
			contentRect = rect().adjusted(m_nArrowHeight, 1, -1, -1);
			arrow << QPointF(1, centerY) << QPointF(m_nArrowHeight, centerY - m_nArrowWidth / 2)
				<< QPointF(m_nArrowHeight, centerY + m_nArrowWidth / 2);
			break;
		case ArrowDirection::Top:
			contentRect = rect().adjusted(1, m_nArrowHeight, -1, -1);
			arrow << QPointF(centerX, 1) << QPointF(centerX - m_nArrowWidth / 2, m_nArrowHeight)
				<< QPointF(centerX + m_nArrowWidth / 2, m_nArrowHeight);
			break;
		case ArrowDirection::Right:
			contentRect = rect().adjusted(1, 1, 0 - m_nArrowHeight, -1);
			arrow << QPointF(width() - 1, centerY) << QPointF(width() - m_nArrowHeight, centerY - m_nArrowWidth / 2)
				<< QPointF(width() - m_nArrowHeight, centerY + m_nArrowWidth / 2);
			break;
		case ArrowDirection::Bottom:
			contentRect = rect().adjusted(1, arrowSize + 1, -1, 0 - m_nArrowHeight);
			arrow << QPointF(centerX, height() - 1) << QPointF(centerX - m_nArrowWidth / 2, height() - m_nArrowHeight)
				<< QPointF(centerX + m_nArrowWidth / 2, height() - m_nArrowHeight);
			break;
		}

		painter.drawPolygon(arrow);
	}
	else
	{
		contentRect = rect().adjusted(1, 1, -1, -1);
	}

	painter.drawRoundedRect(contentRect, m_nRadiusX, m_nRadiusY);
	painter.restore();
}