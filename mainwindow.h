#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "readserial.h"
#include <QMainWindow>
#include <stdio.h>
#include <iostream>
#include <QThread>
#include <QQueue>
#include "threadsafequeue.h"


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private slots:
    void on_start_button_clicked();
    void on_stop_button_clicked();
    void getSample();
private:
    Ui::MainWindow *ui;
    ThreadSafeQueue* threadSafeQueue;
};
#endif // MAINWINDOW_H
