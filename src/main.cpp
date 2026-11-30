#include <iostream>
#include <QMainWindow>
#include "launcherapp.h"
#include "customui/gnbuttons.h"
#include "customui/gnpopupwidget.h"

int main(int argc, char *argv[])
{
    LauncherApp app(argc, argv);
    QMainWindow window;
    window.resize(800, 600);

    // 测试主按钮 -------------------------------------------
	PrimaryPushButton pb(&window);
    pb.setIcon(QIcon(":/icons/logo_mihoyo.png"));
	pb.setText(QString(L"测试文字"));
    pb.setBgColor(QColor(255, 255, 255, 255));
	pb.move(10, 10);

    // 测试次级按钮 -------------------------------------------
    SecondaryPushButton spb(&window);
    spb.setText(QString(L"文本"));
    spb.move(10, 100);

    // 测试popup按钮和窗口 -------------------------------------------
    BasePopupButton popupBtn(&window);
    BasePopupWidget popupWidget(&popupBtn);
    popupWidget.resize(80, 80);
    QPalette popupPalette = popupWidget.palette();
    popupPalette.setColor(QPalette::Window, QColor(Qt::white));
    popupWidget.setPalette(popupPalette);
    popupWidget.setArrow(true, BasePopupWidget::ArrowDirection::Left);
    popupWidget.setText("test text");
    popupWidget.raise();

    QWidget customWidget(&window);
    QPalette customPalette = customWidget.palette();
    customPalette.setColor(QPalette::Window, QColor(Qt::red));
    customWidget.setPalette(customPalette);
    customWidget.setAutoFillBackground(true);
    customWidget.setFixedSize(100, 100);
    popupWidget.setCustomWidget(&customWidget);

    popupBtn.setPopupSpacing(20);
    popupBtn.setBgColor(QColor(Qt::green), QColor(Qt::yellow));
    popupBtn.setPopupDirection(BasePopupButton::Direction::Right);
    popupBtn.setPopupWidget(&popupWidget);
    popupBtn.move(50, 200);
    // --------------------------------------------------------------

	QPalette windowPalette = window.palette();
	windowPalette.setColor(QPalette::Window, QColor(41, 44, 48));
	window.setPalette(windowPalette);
    window.show();

    return app.exec();
}
