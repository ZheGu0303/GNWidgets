#include "mainwindow.h"

MainWindow::MainWindow(QWidget* parent /* = nullptr */, Qt::WindowFlags f /* = Qt::WindowFlags() */)
	: QWidget(parent, f)
{
	setWindowFlags(windowFlags() | Qt::FramelessWindowHint);
	initUI();
}

MainWindow::~MainWindow()
{

}

void MainWindow::initUI()
{

}
