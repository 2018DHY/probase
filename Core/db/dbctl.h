#ifndef DBCTL_H
#define DBCTL_H

#include "qmutex.h"
#include <QObject>
#include <QtSql/QSqlDatabase>
#include <QSqlQuery>

/**
 * @brief The DBCTL class
 * 用于sqlite 的基础设施
 */
class DBCTL : public QObject
{
    Q_OBJECT
public:
    static DBCTL* instance();
    ~DBCTL();
    void init(QString path);
    bool useDB(const QString& sql, const QMap<QString, QVariant>& args, const std::function<void(QSqlQuery * query, bool)> & fun);


private:
    explicit DBCTL(QObject *parent = nullptr);
    QSqlQuery* query(bool * rt, const QString& sql, const QMap<QString, QVariant>& args);

signals:

private:
    bool _init=false;
    QMutex _mutex = {};
    QString _connectPath = {};
    QSqlDatabase _db;
    QSqlQuery* _query;

};

#endif // DBCTL_H
