#include "udprec.h"
#include <Core/utility/appinfo.h>
#include <Core/utility/utility.h>
#include <Core/log/logctl.h>


#include <QDir>
#include <QDateTime>
#include <QtEndian>


UDPRec::UDPRec(QHostAddress adr, ChInfo info, QObject *parent)
{
    _name=info.name;
    _fpath=AppInfo::instance()->dataPath()+"/接收通道数据";

    QDir dir;
    if(!dir.exists(_fpath)){
        dir.mkpath(_fpath);
    }
    _fpath=_fpath+"/"+info.name;

    if(!dir.exists(_fpath)){
        dir.mkpath(_fpath);
    }
    QString tm=QDateTime::fromSecsSinceEpoch(QDateTime::currentSecsSinceEpoch()).toString("yyyy_MM_dd_hh_mm_ss");
    _fpath=_fpath+"/"+tm+".bin";

    _record.setFileName(_fpath);
    if(!_record.open(QIODevice::WriteOnly|QIODevice::Append)){
        QString log=info.name+"通道=>记录文件打开失败";
        SLog(log.toStdString());
    }


    _soc=new QUdpSocket();
    _soc->bind(adr,info.port);
    connect(_soc,&QAbstractSocket::readyRead,this,&UDPRec::onRawDate);


}

UDPRec::~UDPRec()
{
    if(_record.isOpen()){
        _record.close();
    }
}

void UDPRec::onRawDate()
{
    QByteArray pk=_soc->readAll();
    if(pk.size() <1030){
        QString log=_name+"=>:udp包不完整";
        SLog(log.toStdString());
        return;
    }
    _record.write(pk);

    auto idx=pk.indexOf(QByteArray::fromHex(QString("eb 90").toUtf8()));

    if(idx!=-1 && idx==0){
        quint16 pkf=qFromBigEndian<quint16>((pk.data()+6));
        quint16 len=qFromBigEndian<quint16>((pk.data()+8));
        quint16 sumxor=qFromBigEndian<quint16>((pk.data()+1028));
        quint16 check=Utility::checkXORSum16((pk.data()+2),1026);
        if(check==sumxor){
            emit valid_data(pkf,pk.mid(18,len));
        }else{
            QString log=_name+"=>:异或和校验不一致";
            SLog(log.toStdString());
            return ;
        }

    }else{
        SLog("udp包消息未对齐,同步字不在帧头");
    }
}
