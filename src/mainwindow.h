#pragma once

#include <QWidget>

class MainWindow : public QWidget
{
	Q_OBJECT
public:
	explicit MainWindow(QWidget* parent = nullptr, Qt::WindowFlags f = Qt::WindowFlags());
	~MainWindow();

private:
	void initUI();
};