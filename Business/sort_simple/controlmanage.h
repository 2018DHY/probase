#ifndef CONTROLMANAGE_H
#define CONTROLMANAGE_H

#include <QtCore/QObject>
#include <QSharedPointer>

#include "Business/sort_simple/devsp.h"
#include "protocol.h"
#include "dbasist.h"

#define CM ControlManage::instance()

class ControlManage : public QObject
{
    Q_OBJECT
public:
    static ControlManage* instance();
    ~ControlManage();
    QVector<DevInfo> getDev() const;
    QMap<int,QVector<ChInfo>> getChInDev() const;
    QVector<ChInfo> getReadChs();
    QVector<ChInfo> getSendChs();

    void CMStart();
    QSharedPointer<UDPRec> chInstance(ChInfo info);

    void write(ChInfo& info,packageFormat& pg);

signals:

private:
    explicit ControlManage(QObject *parent = nullptr);


private:
    DBAsist* _dba=nullptr;
    QVector<ChInfo> _chRs;//所有的读通道
    QVector<ChInfo> _chSs;//所有的发送通道
    QMap<int,QSharedPointer<DevSp>> _devs{};
};

#endif // CONTROLMANAGE_H
