#include "logctl.h"

#include "Core/utility/appinfo.h"

#include <spdlog/sinks/qt_sinks.h>
#include <QDateTime>
#include <QDir>
#include <iostream>

LogCTL *LogCTL::instance()
{
    static LogCTL a;
    return &a;
}

LogCTL::LogCTL(QObject *parent)
    : QObject{parent}
{
    try{
        auto logpath=AppInfo::instance()->logPath();
        QString tmstr=QDateTime::fromMSecsSinceEpoch(QDateTime::currentMSecsSinceEpoch()).toString("yyyy-MM-dd-hh-mm");
        auto tmlogdir=logpath+"/"+tmstr;
        auto tmlogsys=tmlogdir+"/system.log";
        auto tmloguser=tmlogdir+"/user.log";
        QDir dir;
        QFile file;
        if(!dir.exists(tmlogdir)){
            dir.mkdir(tmlogdir);
        }

        _systemlog=spdlog::basic_logger_mt("system", tmlogsys.toStdString());
        _userlog=spdlog::basic_logger_mt("user", tmloguser.toStdString());
    }catch(const spdlog::spdlog_ex &ex){
        std::cout << "Log init failed: " << ex.what() << std::endl;
    }
}

void LogCTL::Slog(std::string str)
{
#ifdef QT_DEBUG
    spdlog::info(str);
#endif
    _systemlog->info(str);
}

void LogCTL::Ulog(std::string str)
{
    _userlog->info(str);
}

void LogCTL::Wlog(std::string str)
{
    if(_logshow!=nullptr){
        _wgtlog->info(str);
    }else{
        _systemlog->info("使用WLog(x)前请使用LogCTL的getLogwidget()函数获取日志窗口");
    }
    _userlog->info(str);
}

QTextEdit *LogCTL::getLogWidget()
{
    if(_logshow==nullptr){
        _logshow=new QTextEdit();
        _wgtlog=spdlog::qt_color_logger_mt("qt_widget",_logshow,1024,true);
    }

    return _logshow;
}
