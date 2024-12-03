#ifndef PROTOCOL_H
#define PROTOCOL_H
#include "Core/utility/utility.h"
#include <QByteArray>
#include <QString>
#include <QHostAddress>
#include <QtEndian>

static const char raw[]={'\xeb','\x90'};

struct packageFormat
{
    QByteArray head=QByteArray::fromRawData(raw,2);
    quint32 seq=0;          //包序号
    quint16 mark=0;         //1:定点算力测试包  2:浮点算力测试包  3:AI算力测试  4:文件传送测试
    quint16 lenth=0;        //数据域中有效数据长度
    QHostAddress recip={};  //接收端ip
    QHostAddress sendip={}; //发送端ip
    QByteArray data{};      //数据{有效数据+填充}  共1010字节
    quint16 sum=0;          //从第三字节开始到1026字节  包总长1030字节
};



#endif // PROTOCOL_H
