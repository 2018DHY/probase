#include "devsp.h"

#include "udprec.h"

DevSp::DevSp(DevInfo &dev, QVector<ChInfo>& chs, QObject *parent)
{
    _id=dev.id;
    initCh(dev,chs);
}

void DevSp::initCh(DevInfo &dev, QVector<ChInfo> &chs)
{
    _dev=dev;
    for(auto it:chs){
        switch (it.direction) {
        case 0://读通道
        {
            QHostAddress adr=QHostAddress(dev.localhost);
            if(!adr.isNull()){
                QSharedPointer<UDPRec> rd(new UDPRec(adr,it));
                _idToChR[dev.id]=rd;
            }
        }

            break;
        }

    }
}

QSharedPointer<UDPRec> DevSp::chInstan(qint32 chid)
{
    if(_idToChR.contains(chid)){
        return _idToChR[chid];
    }
    return nullptr;
}

void DevSp::write(ChInfo &info, packageFormat &pg)
{

    pg.seq=_sendCount;
    _sendCount++;
    pg.recip=QHostAddress(_dev.peerhost);
    pg.sendip=QHostAddress(_dev.localhost);
    qDebug()<<PackPF(pg).toHex(' ');
    _socs.writeDatagram(PackPF(pg),pg.recip,info.port);
}

QByteArray DevSp::PackPF(packageFormat pg)
{
    QByteArray rt;
    QByteArray ndjy;
    char ch4[4]={};
    qToBigEndian<quint32>(pg.seq,ch4);
    ndjy.append(ch4,4);
    char ch2[2]={};
    qToBigEndian<quint16>(pg.mark,ch2);
    ndjy.append(ch2,2);

    pg.lenth=pg.data.size();
    qToBigEndian<quint16>(pg.lenth,ch2);
    ndjy.append(ch2,2);

    qToBigEndian<quint32>(pg.recip.toIPv4Address(),ch4);
    ndjy.append(ch4,4);

    qToBigEndian<quint32>(pg.sendip.toIPv4Address(),ch4);
    ndjy.append(ch4,4);

    if(pg.data.size()<1010){
        auto pad=1010-pg.data.size();
        QByteArray pd(pad,0xaa);
        pg.data.append(pd);
    }
    ndjy.append(pg.data);

    pg.sum=Utility::checkXORSum16(ndjy.data(),ndjy.size());
    qToBigEndian<quint16>(pg.sum,ch2);
    rt.append(pg.head);
    rt.append(ndjy);
    rt.append(ch2,2);
    return rt;
}

