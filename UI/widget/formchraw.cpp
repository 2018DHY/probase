#include "formchraw.h"
#include "ui_formchraw.h"

FormChRaw::FormChRaw(ChInfo info, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FormChRaw)
{
    ui->setupUi(this);
}

FormChRaw::~FormChRaw()
{
    delete ui;
}
