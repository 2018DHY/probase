#ifndef APPINFO_H
#define APPINFO_H

#include <QtCore/QObject>

class AppInfo : public QObject
{
    Q_OBJECT
public:
    static AppInfo* instance();
    QString configPath();
    QString logPath();
    QString dataPath();


signals:

private:
    explicit AppInfo(QObject *parent = nullptr);

private:
    /*常用Path(路径)*/
    QString _executable={};     //可执行文件所在目录绝对路径
    QString _config={};         //配置文件夹绝对路径
    QString _log{};         //日志文件夹绝对路径
    QString _data{};            //数据文件夹绝对路径
};

#endif // APPINFO_H
