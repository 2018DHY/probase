#ifndef DBOBJECT_H
#define DBOBJECT_H
#include <QtCore>
#include <QObject>
#include <QVariant>
#include <json_qt.hpp>

struct DevInfo
{
    qint32 id={};
    QString name{};
    QString localhost{};
    QString peerhost{};
    QString info{};
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(DevInfo,id,name,localhost,peerhost,info)
};


struct ChInfo{
    qint32 id{};
    qint32 devid{};
    QString name{};
    qint32 type{};
    qint32 direction{};
    qint32 port{};
    QString info{};
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(ChInfo,id,devid,name,type,direction,port,info)
};
























#endif // DBOBJECT_H
