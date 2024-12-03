#ifndef FORMCHRAW_H
#define FORMCHRAW_H

#include <QtWidgets/QWidget>

#include <Business/sort_simple/udprec.h>

namespace Ui {
class FormChRaw;
}

class FormChRaw : public QWidget
{
    Q_OBJECT

public:
    explicit FormChRaw(ChInfo info,QWidget *parent = nullptr);
    ~FormChRaw();

private:
    UDPRec* _ch=nullptr;
    Ui::FormChRaw *ui;
};

#endif // FORMCHRAW_H
