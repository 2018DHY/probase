#ifndef UDPREC_H
#define UDPREC_H

#include "dbobject.h"

#include <QUdpSocket>
#include <QFile>

class UDPRec :public QObject
{
    Q_OBJECT
public:
    explicit UDPRec(QHostAddress adr,ChInfo info,QObject *parent = nullptr);
    ~UDPRec();

signals:
    void valid_data(quint32 type,QByteArray data);//将有效数据提取出来

private slots:
    void onRawDate();


private:
    QString _name={};
    QString _fpath={};
    QFile _record{};
    QUdpSocket* _soc=nullptr;
};

#endif // UDPREC_H
