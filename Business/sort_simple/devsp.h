#ifndef DEVSP_H
#define DEVSP_H

#include <QtCore/QObject>
#include "protocol.h"
#include "dbobject.h"
#include "udprec.h"

#include <QUdpSocket>
#include <QSharedPointer>
/**
 * @brief The DevSp class
 * 简单设备
 */
class DevSp : public QObject
{
    Q_OBJECT
public:
    explicit DevSp(DevInfo &dev, QVector<ChInfo> &chs, QObject *parent = nullptr);
    void initCh(DevInfo &dev, QVector<ChInfo> &chs);
    QSharedPointer<UDPRec> chInstan(qint32 chid);
    void write(ChInfo& info,packageFormat& pg);
    QByteArray PackPF(packageFormat pg);

signals:
private:
    qint32 _id{};
    DevInfo _dev;
    quint32 _sendCount=0;
    QUdpSocket _socs{};//用于发送的udp对象
    QMap<qint32,QSharedPointer<UDPRec>> _idToChR{};


};

#endif // DEVSP_H
