#include "mainwindow.h"

#include <QtWidgets/QApplication>

#include "Core/utility/appinfo.h"
#include "Core/log/logctl.h"
#include <iostream>
#include <libssh2.h>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    (void)AppInfo::instance();//初始化文件夹路径
    (void)LogCTL::instance();//初始化日志系统


    std::cout<<"hello"<<std::endl;
    MainWindow w;
    w.setWindowTitle("probase");
    w.show();
    return a.exec();
}
