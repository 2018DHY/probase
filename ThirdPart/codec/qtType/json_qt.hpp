// Helper definitions for Qt types to use with nlohmann/json deserializer
// Copyright (C) 2020 Dmitriy Purgin <dpurgin@gmail.com>
//
// Licensed under the MIT license. See LICENSE for details. 
//
// Permission is hereby  granted, free of charge, to any  person obtaining a copy
// of this software and associated  documentation files (the "Software"), to deal
// in the Software  without restriction, including without  limitation the rights
// to  use, copy,  modify, merge,  publish, distribute,  sublicense, and/or  sell
// copies  of  the Software,  and  to  permit persons  to  whom  the Software  is
// furnished to do so, subject to the following conditions:
// 
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
// 
// THE SOFTWARE  IS PROVIDED "AS  IS", WITHOUT WARRANTY  OF ANY KIND,  EXPRESS OR
// IMPLIED,  INCLUDING BUT  NOT  LIMITED TO  THE  WARRANTIES OF  MERCHANTABILITY,
// FITNESS FOR  A PARTICULAR PURPOSE AND  NONINFRINGEMENT. IN NO EVENT  SHALL THE
// AUTHORS  OR COPYRIGHT  HOLDERS  BE  LIABLE FOR  ANY  CLAIM,  DAMAGES OR  OTHER
// LIABILITY, WHETHER IN AN ACTION OF  CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE  OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#ifndef NLOHMANN_JSON_QT_HPP
#define NLOHMANN_JSON_QT_HPP

#include <json.hpp>

#include <QtCore/qdatetime.h>
#include <QtCore/qglobal.h>
#include <QtCore/qlist.h>
#include <QtCore/qstring.h>
#include <QtCore/qurl.h>
#include <QtCore/qvariant.h>
#include <QtCore/qmap.h>
#include <QtCore/qset.h>
#include <QtCore/qsharedpointer.h>
#include <string>

QT_BEGIN_NAMESPACE
template<typename T>
inline QByteArray pack(const T& item);
template<typename T>
inline T unPack(const QByteArray& data);

inline void from_json(const nlohmann::json &j, QString &string);
inline void to_json(nlohmann::json& j, const QString& str);

inline void from_json(const nlohmann::json &j, QDateTime &dateTime);
inline void to_json(nlohmann::json& j,const QDateTime& dateTime);

inline void from_json(const nlohmann::json &j, QUrl &url);
inline void to_json(nlohmann::json& j,const QUrl& url);

inline void from_json(const nlohmann::json &j, QVariant& variant);
inline void to_json(nlohmann::json& j,const QVariant& variant);

template<typename T>
inline void from_json(const nlohmann::json &j, QSharedPointer<T> &p);
template<typename T>
inline void to_json(nlohmann::json &j, const QSharedPointer<T> &p);

template<typename T>
inline void from_json(const nlohmann::json &j, QList<T> &list);
template<typename T>
inline void to_json(nlohmann::json &j, const QList<T> &list);

inline void from_json(const nlohmann::json& j,QVariantList& list);
inline void to_json(nlohmann::json& j, const QVariantList& list);

template<typename K,typename V>
inline void from_json(const nlohmann::json& j,QMap<K,V>& map);
template<typename K,typename V>
inline void to_json(nlohmann::json& j,const QMap<K,V>& map);



template<typename V>
inline void from_json(const nlohmann::json& j,QMap<QString,V>& map);
template<typename V>
inline void to_json(nlohmann::json& j,const QMap<QString,V>& map);

template<typename T>
inline void from_json(const nlohmann::json& j,QSet<T>& set);
template<typename T>
inline void to_json(nlohmann::json& j,const QSet<T>& set);

inline void from_json(const nlohmann::json& j,QByteArray& data);
inline void to_json(nlohmann::json& j,const QByteArray& data);

class output_bytearray_adapter : public nlohmann::detail::output_adapter_protocol<char>
{
public:
    explicit output_bytearray_adapter(QByteArray& buffer) noexcept
    {
        this->v = &buffer;
    }

    void write_character(char c)
    {
        v->push_back(c);
    }

    void write_characters(const char* s, std::size_t length)
    {
        v->append(s,length);
    }
private:
    QByteArray* v;
};

template<typename T>
inline QByteArray pack(const T& item) {
    QByteArray result;
    auto adapter = std::make_shared<output_bytearray_adapter>(result);
    nlohmann::json::to_msgpack(item,adapter);
    return result;
}

template<typename T>
inline T unPack(const QByteArray& data) {
    auto temp = nlohmann::json::from_msgpack(data);
    return temp;
}


inline void from_json(const nlohmann::json &j, QString &string){
    string = QString::fromStdString(j.get<std::string>());
}

inline void to_json(nlohmann::json& j, const QString& str) {
    j = str.toStdString();
}

inline void from_json(const nlohmann::json &j, QDateTime &dateTime){
    dateTime = QDateTime::fromString(j.get<QString>(), Qt::ISODateWithMs);
}

inline void to_json(nlohmann::json& j,const QDateTime& dateTime) {
    j = dateTime.toString(Qt::ISODateWithMs).toStdString();
}

inline void from_json(const nlohmann::json &j, QUrl &url)
{
    url.setUrl(j.get<QString>());
}

inline void to_json(nlohmann::json& j,const QUrl& url) {
    j = url.toString().toStdString();
}

inline void from_json(const nlohmann::json &j, QVariant& variant)
{
    if (j.is_null())
    {
        variant = QVariant::fromValue(nullptr);
    }
    else if (j.is_number_unsigned())
    {
        variant = QVariant::fromValue(j.get<quint64>());
    }
    else if (j.is_number_integer())
    {
        variant = QVariant::fromValue(j.get<qint64>());
    }
    else if (j.is_number_float())
    {
        variant = QVariant::fromValue(j.get<qreal>());
    }
    else if (j.is_string())
    {
        variant = QVariant::fromValue(j.get<QString>());
    }
    else if (j.is_boolean())
    {
        variant = QVariant::fromValue(j.get<bool>());
    }
}

inline void to_json(nlohmann::json& j, const QVariant& variant)
{
    auto type = static_cast<QMetaType::Type>(variant.type());

    if (type == QMetaType::QVariantList)
    {
        to_json(j, variant.value<QVariantList>());
    }
    else if (type == QMetaType::QVariantMap)
    {
        to_json(j, variant.value<QVariantMap>());
    }
    else if (type == QMetaType::QString)
    {
        j = variant.toString().toStdString();
    }
    else if (type == QMetaType::Double)
    {
        j = variant.toDouble();
    }
    else if (type == QMetaType::Bool)
    {
        j = variant.toBool();
    }
    else if (type == QMetaType::Int)
    {
        j = variant.toInt();
    }
    else if (type == QMetaType::UInt)
    {
        j = variant.toUInt();
    }
    else if(type == QMetaType::Long || type == QMetaType::LongLong) {
        j = variant.toLongLong();
    }
    else if(type == QMetaType::ULong || type == QMetaType::ULongLong) {
        j = variant.toULongLong();
    }
    else
    {
        j.clear();
    }
}

template<typename T>
inline void from_json(const nlohmann::json &j, QSharedPointer<T> &p) {
    p.reset(new T());
    from_json(j,*p);
}
template<typename T>
inline void to_json(nlohmann::json &j, const QSharedPointer<T> &p) {
    to_json(j,*p);
}

template<typename T>
inline void from_json(const nlohmann::json &j, QList<T> &list)
{
    if(!j.is_array()) return;
    for (const auto &item : j) {
        list.push_back(item.get<T>());
    }
}

template<typename T>
inline void to_json(nlohmann::json &j, const QList<T> &list) {
    j = nlohmann::json::array();
    for (const auto &item : list) {
        j.push_back(item);
    }
}

inline void to_json(nlohmann::json& j, const QVariantList& list)
{
    j = nlohmann::json::array();

    for (auto it = std::cbegin(list); it != std::cend(list); ++it)
    {
        nlohmann::json serialized;
        to_json(serialized, *it);
        j.push_back(serialized);
    }
}

inline void from_json(const nlohmann::json& j,QVariantList& list) {
    for (const auto &item : j) {
        switch(item.type()) {
        case nlohmann::json_abi_v3_11_2::detail::value_t::null:
            list.push_back(QVariant());
            break;
        case nlohmann::json_abi_v3_11_2::detail::value_t::object:
            list.push_back(item.get<QVariant>());
            break;
        case nlohmann::json_abi_v3_11_2::detail::value_t::array:
            list.push_back(item.get<QVariantList>());
            break;
        case nlohmann::json_abi_v3_11_2::detail::value_t::string:
            list.push_back(item.get<QString>());
            break;
        case nlohmann::json_abi_v3_11_2::detail::value_t::boolean:
            list.push_back(item.get<bool>());
            break;
        case nlohmann::json_abi_v3_11_2::detail::value_t::number_integer:
            list.push_back(item.get<int>());
            break;
        case nlohmann::json_abi_v3_11_2::detail::value_t::number_unsigned:
            list.push_back(item.get<unsigned int>());
            break;
        case nlohmann::json_abi_v3_11_2::detail::value_t::number_float:
            list.push_back(item.get<double>());
            break;
        case nlohmann::json_abi_v3_11_2::detail::value_t::binary:{
            std::vector<char> data = item;
            list.push_back(QByteArray(data.data(),data.size()));
        }
            break;
        case nlohmann::json_abi_v3_11_2::detail::value_t::discarded:
            break;
        default:
            break;
        }
    }
}

template<typename K,typename V>
inline void from_json(const nlohmann::json& j,QMap<K,V>& map) {
    for(auto& item: j) {
        if(!item.is_array() && item.size() < 2) continue;
        map.insert(item[0].get<K>(),item[1].get<V>());
    }
}

template<typename K,typename V>
inline void to_json(nlohmann::json& j,const QMap<K,V>& map) {
    j = nlohmann::json::array();
    for(auto iter = map.begin();iter!=map.end();iter++) {
        j.push_back({iter.key(),iter.value()});
    }
}

template<typename V>
inline void from_json(const nlohmann::json& j,QMap<QString,V>& map) {
    for(auto iter=j.begin();iter!=j.end();iter++) {
        map.insert(QString::fromStdString(iter.key()),
                   iter.value().get<V>());
    }
}

template<typename V>
inline void to_json(nlohmann::json& j,const QMap<QString,V>& map) {
    j = nlohmann::json::object();
    for (auto it = map.begin(); it != map.end(); ++it)
    {
        nlohmann::json serialized;
        to_json(serialized, it.value());
        j[it.key().toStdString()] = serialized;
    }
}

template<typename T>
inline void from_json(const nlohmann::json& j,QSet<T>& set) {
    for(const auto& item: j) {
        set.insert(item.get<T>());
    }
}

template<typename T>
inline void to_json(nlohmann::json& j,const QSet<T>& set) {
    j = nlohmann::json::array();
    for(const auto& item: set) {
        j.push_back(item);
    }
}

inline void from_json(const nlohmann::json& j,QByteArray& data) {
    std::vector<char> result = j;
    data.append(result.data(),result.size());
}
inline void to_json(nlohmann::json& j,const QByteArray& data) {
    std::vector<char> result(data.begin(),data.end());
    j = result;
}
QT_END_NAMESPACE

#endif
