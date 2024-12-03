#include "controlmanage.h"

#include <Core/utility/appinfo.h>

ControlManage::ControlManage(QObject *parent)
    : QObject{parent}
{
    _dba=new DBAsist(AppInfo::instance()->configPath()+"/config.db");

    auto dev=_dba->Devs();
    auto chs=_dba->CHInDev();

    for(auto it:dev){
        auto dev= QSharedPointer<DevSp>::create(it,chs[it.id]);
        _devs[it.id]=dev;
    }

    for(auto it=chs.begin();it!=chs.end();it++){
        for(auto ch:it.value()){
            if(ch.direction==0){
                _chRs.append(ch);
            }else{
                _chSs.append(ch);
            }
        }
    }
}

ControlManage *ControlManage::instance()
{
    static ControlManage c;
    return &c;
}

ControlManage::~ControlManage()
{
    if(_dba!=nullptr){
        delete _dba;
        _dba=nullptr;
    }
}

QVector<DevInfo> ControlManage::getDev() const
{
    return _dba->Devs();
}

QMap<int, QVector<ChInfo> > ControlManage::getChInDev() const
{
    return _dba->CHInDev();
}

QVector<ChInfo> ControlManage::getReadChs()
{
    return _chRs;
}

QVector<ChInfo> ControlManage::getSendChs()
{
    return _chSs;
}

void ControlManage::CMStart()
{



}

QSharedPointer<UDPRec> ControlManage::chInstance(ChInfo info)
{
    if(_devs.contains(info.devid)){
        return _devs[info.devid]->chInstan(info.id);
    }
    return nullptr;
}

void ControlManage::write(ChInfo &info, packageFormat &pg)
{
    if(_devs.contains(info.devid)){
        _devs[info.devid]->write(info,pg);
    }
}
