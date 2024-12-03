#ifndef LOGCTL_H
#define LOGCTL_H

#include <QtCore/QObject>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <QSharedPointer>
#include <QTextEdit>

#define SLog(x) LogCTL::instance()->Slog(std::string(__FILE__)+":"+std::to_string(__LINE__)+std::string("=>")+(x)) //限制了x必须是std::string
#define ULog(x) LogCTL::instance()->Ulog(x)
#define WLog(x) LogCTL::instance()->Wlog(x)



class LogCTL : public QObject
{
    Q_OBJECT
public:
    static LogCTL* instance();
    void Slog(std::string str);
    void Ulog(std::string str);
    void Wlog(std::string str);
    QTextEdit* getLogWidget();

signals:

private:
    explicit LogCTL(QObject *parent = nullptr);

private:
    QTextEdit* _logshow=nullptr;
    std::shared_ptr<spdlog::logger> _systemlog=nullptr;
    std::shared_ptr<spdlog::logger> _userlog=nullptr;
    std::shared_ptr<spdlog::logger> _wgtlog=nullptr;
};

#endif // LOGCTL_H
