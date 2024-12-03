#include "hexeditdialog.h"
#include "ui_hexeditdialog.h"

HexEditDialog::HexEditDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::HexEditDialog)
{
    ui->setupUi(this);
    ui->editor->setAddressArea(true);
    ui->editor->setAsciiArea(false);
    ui->editor->setAddressWidth(8);
    ui->editor->setOverwriteMode(false);
    ui->editor->setBytesPerLine(ui->sbx_line_count->value());
    // connect(ui->editor,&QHexEdit::currentSizeChanged,this,&HexEditDialog::on_edit_data_chanaged);
    // connect(ui->editor,&QHexEdit::dataChanged,this,&HexEditDialog::on_data_changed);
}

HexEditDialog::~HexEditDialog()
{
    delete ui;
}

void HexEditDialog::setEditable(bool edit)
{
    ui->editor->setReadOnly(!edit);
}

void HexEditDialog::setData(const QByteArray &data)
{
    ui->editor->setData(data);
}

QByteArray HexEditDialog::getData()
{
    return ui->editor->data();
}

void HexEditDialog::on_sbx_line_count_valueChanged(int)
{
    ui->editor->setBytesPerLine(ui->sbx_line_count->value());
}

void HexEditDialog::edit_data_chanaged(qint64 size)
{
    ui->lb_bytes->setText(QString::number(size));
}

void HexEditDialog::on_btn_clear_clicked()
{
    ui->editor->setData(QByteArray());
}

void HexEditDialog::data_changed()
{

}

