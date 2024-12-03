#include "dbasist.h"


#include "Core/db/dbctl.h"
#include <QMap>
#include <QVariant>

DBAsist::DBAsist(QString path)
{
    _db=DBCTL::instance();
    creatTable(path);
    obtainDev();
    chSortByDev();
}

QVector<DevInfo> DBAsist::Devs() const
{
    return _devlist;
}

QMap<int, QVector<ChInfo> > DBAsist::CHInDev() const
{
    return _chInDev;
}

void DBAsist::creatTable(QString &path)
{
    auto db=DBCTL::instance();
    db->init(path);
    QString str=R"(CREATE TABLE "devinfo" (
  "id" INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,
  "name" TEXT,
  "localhost" TEXT,
  "peerhost" TEXT,
  "info" TEXT
);)";
    db->useDB(str,{},{});

    str=R"(CREATE TABLE "chinfo" (
  "id" INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,
  "devid" INTEGER,
  "name" TEXT,
  "type" integer,
  "direction" integer,
  "port" integer,
  "info" TEXT
);)";

    db->useDB(str,{},{});
}

void DBAsist::obtainDev()
{
    QString sql="select * from devinfo";
    _devlist=getTable<DevInfo>(sql);
}

void DBAsist::chSortByDev()
{
    QString temp="select * from chinfo where devid = %1";
    for(auto it:_devlist){
        QString sql=temp.arg(QString::number(it.id));
        _chInDev[it.id]=getTable<ChInfo>(sql);
    }
}
