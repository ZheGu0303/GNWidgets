#pragma once

#include <QObject>
#include <QPoint>
#include <QRect>

bool IsPointInBoundary(QPoint point, QRect rect1, QRect rect2)
{
	// 判断point是否在rect1、rect2、rect1和rect2之间的空间内
	int nLeft = std::min(rect1.right(), rect2.right());
	int nTop = std::min(rect1.bottom(), rect2.bottom());
	int nRight = std::max(rect1.left(), rect2.left());
	int nBottom = std::max(rect1.top(), rect2.top());
	QRect betweenRect(QPoint(nLeft, nTop), QPoint(nRight, nBottom));

	if (rect1.contains(point) || rect2.contains(point) || betweenRect.contains(point))
		return true;
	else
		return false;
}