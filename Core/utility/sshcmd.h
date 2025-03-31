#ifndef SSHCMD_H
#define SSHCMD_H

#include <QThread>
#include <QQueue>
#include <libssh2.h>

class SshCmd : public QThread
{
public:
    explicit SshCmd(QObject *parent = nullptr);
    void write(std::string cmd);
    static QByteArray _data;

    static QQueue<QString> _queue;
    static bool _running;

    static QQueue<QByteArray> _dtque;
    static LIBSSH2_CHANNEL * _mych;

    static bool _canRead;

protected:
    virtual void run() override;



};

#endif // SSHCMD_H
