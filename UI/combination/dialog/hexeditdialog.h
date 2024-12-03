#ifndef HEXEDITDIALOG_H
#define HEXEDITDIALOG_H

#include <QDialog>

namespace Ui {
class HexEditDialog;
}

class HexEditDialog : public QDialog
{
    Q_OBJECT

public:
    explicit HexEditDialog(QWidget *parent = nullptr);
    ~HexEditDialog();
public:
    void setEditable(bool edit);
    void setData(const QByteArray& data);
    QByteArray getData();
private slots:
    void on_sbx_line_count_valueChanged(int arg1);
    void on_btn_clear_clicked();
    void edit_data_chanaged(qint64 size);
    void data_changed();
private:
    Ui::HexEditDialog *ui;
};

#endif // HEXEDITDIALOG_H
