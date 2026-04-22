#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableView>
#include "mytablemodel.h"
#include "mydelegate.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    QTableView *m_view;
    MyTableModel *m_model;
    MyDelegate *m_delegate;
};

#endif // MAINWINDOW_H
