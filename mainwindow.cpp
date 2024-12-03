#include "mainwindow.h"
#include "ui_mainwindow.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // ui->stackedWidget->insertWidget(0,_init_wgt);
    // ui->stackedWidget->insertWidget(1,_choice_wgt);
    // ui->stackedWidget->insertWidget(2,_udp_test);
    // ui->stackedWidget->insertWidget(3,_chsall);


}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_udp_test_triggered()
{

}


void MainWindow::on_chsall_triggered()
{

}

