#include "dbctl.h"

#include <QDebug>
#include <QSqlQuery>
#include <QSqlError>
#include <QtSql/QSqlRecord>


#include "Core/log/logctl.h"

DBCTL::DBCTL(QObject *parent)
    : QObject{parent}
{}

DBCTL *DBCTL::instance()
{
    static DBCTL rt;
    return &rt;
}

DBCTL::~DBCTL()
{
    if(_db.isOpen()){
        _db.close();
    }
}

void DBCTL::init(QString path)
{
    if(path == _connectPath)
        return ;
    _connectPath = path;
    _db = QSqlDatabase::addDatabase("QSQLITE", "default");
    _query = new QSqlQuery(_db);
    _init=true;
}

bool DBCTL::useDB(const QString &sql, const QMap<QString, QVariant> &args, const std::function<void (QSqlQuery *, bool)> &fun)
{
    if(!_init){
        SLog("DBCTL>>plase call function <<init(QString path)>> first to initialize the DBCTL");
        return false;
    }
    QMutexLocker ll(&_mutex);
    if(!_db.isOpen()) {
        _db.setDatabaseName(_connectPath);
        if(!_db.open()) {
            SLog("DBCTL>>open db error");
            return false;
        }
    }
    bool result = false;
    auto query = this->query(&result, sql, args);
    if(fun==nullptr){
        SLog("DBCTL>>callback function is nullptr,did you mean not using the query result?");
    }else{
        fun(query, result);
    }

    // _db.close();
    return result;
}


QSqlQuery* DBCTL::query(bool *rt, const QString &sql, const QMap<QString, QVariant> &args)
{
    QString log;
    if(!args.isEmpty()) {
        if(!_query->prepare(sql)) {
            log.append("DBCTL>>").append(_query->lastError().text());
            SLog(log.toStdString());
            *rt = false;
            return {};
        }
        for(auto begin = args.begin(); begin != args.end(); begin++) {
            _query->bindValue(begin.key(), begin.value());
        }
        if(!_query->exec()) {
            log.append("DBCTL>>").append(_query->lastError().text());
            SLog(log.toStdString());
            *rt = false;
            return {};
        }
    } else  {
        if(!_query->exec(sql)) {
            log.append("DBCTL>>").append(_query->lastError().text());
            SLog(log.toStdString());
            *rt = false;
            return {};
        }
    }

    *rt = true;
    return _query;
}


