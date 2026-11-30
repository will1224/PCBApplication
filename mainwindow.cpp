#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

void MainWindow::on_start_button_clicked(){
    std::cout << "STARTING" <<std::endl;

    threadSafeQueue = new ThreadSafeQueue();

    // Thread
    ReadSerial* readSerial = new ReadSerial(*threadSafeQueue);
    QThread* readThread = new QThread;
    readSerial->moveToThread(readThread);

    connect(readSerial, &ReadSerial::sampleRecv, this, &MainWindow::getSample); //Send Data
    connect(readSerial, &ReadSerial::stop, readThread, &QThread::quit); //quit thread
    connect(readSerial, &ReadSerial::stop, readSerial, &QObject::deleteLater); //delete worker
    connect(readThread, &QThread::finished, readThread, &QObject::deleteLater);// delete thread
    connect(readThread, &QThread::started, readSerial, &ReadSerial::run);
    readThread->start();
}
void MainWindow::on_stop_button_clicked(){

}
void MainWindow::getSample(){
    QString s;
    threadSafeQueue->pop(s);
    std::cout << s.toStdString() <<std::endl;
}
MainWindow::~MainWindow()
{
    delete ui;
}
