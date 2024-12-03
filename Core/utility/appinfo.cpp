#include "appinfo.h"
#include <QApplication>
#include <QDir>

AppInfo *AppInfo::instance()
{
    static AppInfo a;
    return &a;
}

QString AppInfo::configPath()
{
    return _config;
}

QString AppInfo::logPath()
{
    return _log;
}

QString AppInfo::dataPath()
{
    return _data;
}

AppInfo::AppInfo(QObject *parent)
    : QObject{parent}
{
    _executable=QApplication::applicationDirPath();
    _config=_executable+"/config";
    _log=_executable+"/log";
    _data=_executable+"/data";

    QDir factory;
    if(!factory.exists(_config)){
        factory.mkdir(_config);
    }

    if(!factory.exists(_log)){
        factory.mkdir(_log);
    }

    if(!factory.exists(_data)){
        factory.mkdir(_data);
    }
}
