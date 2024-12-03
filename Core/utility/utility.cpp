#include "utility.h"



quint16 Utility::checkXORSum16(const char *data, quint32 length) {
    quint16 result= 0x00;
    auto dt = reinterpret_cast<const quint8*>(data);
    for(quint32 i=0;i<length;i+=2) {
        quint16 temp = 0x00;
        if(i+1 < length)
            temp |= dt[i+1];
        temp |= dt[i] << 8;
        result = result ^ temp;
    }
    return result;
}
