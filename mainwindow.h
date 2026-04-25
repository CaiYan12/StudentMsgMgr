#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "studentmanager.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // 添加学生
    void on_btnAdd_clicked();
    // 删除学生
    void on_btnDelete_clicked();
    // 修改学生
    void on_btnUpdate_clicked();
    // 查询学生
    void on_btnSearch_clicked();
    // 显示全部
    void on_btnShowAll_clicked();
    // 保存到文件
    void on_btnSave_clicked();
    // 从文件加载
    void on_btnLoad_clicked();
    // 表格点击事件
    void on_tableWidget_itemClicked(class QTableWidgetItem *item);
    // 清空输入框
    void on_btnClear_clicked();

private:
    Ui::MainWindow *ui;
    StudentManager m_manager;
    QString m_currentFilePath;

    // 初始化表格
    void initTable();
    // 刷新表格显示
    void refreshTable(const QVector<Student>& students);
    // 清空输入框
    void clearInputs();
    // 从输入框获取学生信息
    Student getStudentFromInputs();
    // 将学生信息填充到输入框
    void fillInputsFromStudent(const Student& s);
    // 显示状态消息
    void showMessage(const QString& msg, bool isError = false);
};

#endif // MAINWINDOW_H
