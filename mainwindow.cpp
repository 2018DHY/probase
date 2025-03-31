#include "mainwindow.h"
#include "ui_mainwindow.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    _ssh._running=true;
    _ssh.start();
}

MainWindow::~MainWindow()
{
    delete ui;
}



