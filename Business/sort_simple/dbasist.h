#ifndef DBASIST_H
#define DBASIST_H


#include "dbobject.h"
#include "qsqlrecord.h"
#include <QtCore/QObject>
#include <QVector>
#include <Core/db/dbctl.h>
#include <Core/log/logctl.h>


class DBAsist
{
public:
    explicit DBAsist(QString path);
    QVector<DevInfo> Devs() const;
    QMap<int,QVector<ChInfo>> CHInDev() const;


private:
    DBCTL* _db=nullptr;
    QVector<DevInfo> _devlist={};
    QMap<int,QVector<ChInfo>> _chInDev={};


private:
    void creatTable(QString &path);//打开数据库文件,若没有相关表格则创建
    void obtainDev();
    void chSortByDev();


private:
    template<typename T>
    QVector<T> getTable(QString sql){
        QVector<T> rt;
        _db->useDB(sql,{},[&](QSqlQuery * qry,bool result){
            if(result){
                auto record=qry->record();
                QList<QString> col_name;
                for(auto i=0;i<record.count();i++){
                    col_name.append(record.fieldName(i));
                }
                while (qry->next()) {
                    try {
                        nlohmann::json obj = {};
                        for(auto& col: col_name) {
                            auto v = qry->value(col);
                            if(v.isNull() || !v.isValid()) {
                                continue;
                            }
                            obj[col.toStdString()] = v;
                        }
                        T rd = obj;//通过operater()进行隐式转换为T类型对象
                        rt.append(rd);
                    }catch(std::exception& e) {
                        SLog(e.what());
                    }
                }
            }
        });
        return rt;
    }


};

#endif // DBASIST_H
