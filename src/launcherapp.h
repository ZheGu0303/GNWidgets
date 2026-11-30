#pragma once

#include <QApplication>

class LauncherApp : public QApplication
{
    Q_OBJECT
public:
    LauncherApp(int& argc, char** argv);
    ~LauncherApp();
};

