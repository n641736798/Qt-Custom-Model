#include "mainwindow.h"
#include <QHeaderView>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Qt 自定义Model/View Demo");
    resize(800, 600);

    m_view = new QTableView(this);
    setCentralWidget(m_view);

    m_model = new MyTableModel(this);
    m_delegate = new MyDelegate(this);

    m_view->setModel(m_model);
    m_view->setItemDelegate(m_delegate);
    m_view->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    // 添加测试数据
    m_model->addDevice({"电机#1", true, 45});
    m_model->addDevice({"传感器#2", false, 85});
    m_model->addDevice({"控制器#3", true, 62});
    m_model->addDevice({"泵#4", true, 58});
    m_model->addDevice({"加热器#5", false, 92});
}

MainWindow::~MainWindow()
{
}
