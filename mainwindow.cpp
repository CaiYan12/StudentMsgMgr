#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QMessageBox>
#include <QFileDialog>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    initTable();

    // 设置窗口标题
    setWindowTitle("班级学生管理系统");

    // 设置默认文件路径
    m_currentFilePath = "students.csv";
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::initTable()
{
    // 设置表头
    ui->tableWidget->setColumnCount(6);
    QStringList headers;
    headers << "学号" << "姓名" << "性别" << "年龄" << "专业" << "班级";
    ui->tableWidget->setHorizontalHeaderLabels(headers);

    // 设置表格属性
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);

    // 设置列宽
    ui->tableWidget->setColumnWidth(0, 120);  // 学号
    ui->tableWidget->setColumnWidth(1, 100);  // 姓名
    ui->tableWidget->setColumnWidth(2, 60);   // 性别
    ui->tableWidget->setColumnWidth(3, 60);   // 年龄
    ui->tableWidget->setColumnWidth(4, 150);  // 专业
    ui->tableWidget->setColumnWidth(5, 120);  // 班级
}

void MainWindow::refreshTable(const QVector<Student>& students)
{
    ui->tableWidget->setRowCount(0);

    for (const Student& s : students) {
        int row = ui->tableWidget->rowCount();
        ui->tableWidget->insertRow(row);

        ui->tableWidget->setItem(row, 0, new QTableWidgetItem(s.getId()));
        ui->tableWidget->setItem(row, 1, new QTableWidgetItem(s.getName()));
        ui->tableWidget->setItem(row, 2, new QTableWidgetItem(s.getGender()));
        ui->tableWidget->setItem(row, 3, new QTableWidgetItem(QString::number(s.getAge())));
        ui->tableWidget->setItem(row, 4, new QTableWidgetItem(s.getMajor()));
        ui->tableWidget->setItem(row, 5, new QTableWidgetItem(s.getClassName()));
    }

    // 更新状态栏
    showMessage(QString("共 %1 名学生").arg(students.size()));
}

void MainWindow::clearInputs()
{
    ui->lineEditId->clear();
    ui->lineEditName->clear();
    ui->comboBoxGender->setCurrentIndex(0);
    ui->spinBoxAge->setValue(18);
    ui->lineEditMajor->clear();
    ui->lineEditClass->clear();
}

Student MainWindow::getStudentFromInputs()
{
    Student s;
    s.setId(ui->lineEditId->text().trimmed());
    s.setName(ui->lineEditName->text().trimmed());
    s.setGender(ui->comboBoxGender->currentText());
    s.setAge(ui->spinBoxAge->value());
    s.setMajor(ui->lineEditMajor->text().trimmed());
    s.setClassName(ui->lineEditClass->text().trimmed());
    return s;
}

void MainWindow::fillInputsFromStudent(const Student& s)
{
    ui->lineEditId->setText(s.getId());
    ui->lineEditName->setText(s.getName());
    ui->comboBoxGender->setCurrentText(s.getGender());
    ui->spinBoxAge->setValue(s.getAge());
    ui->lineEditMajor->setText(s.getMajor());
    ui->lineEditClass->setText(s.getClassName());
}

void MainWindow::showMessage(const QString& msg, bool isError)
{
    if (isError) {
        ui->statusbar->setStyleSheet("color: red;");
    } else {
        ui->statusbar->setStyleSheet("color: green;");
    }
    ui->statusbar->showMessage(msg, 5000);
}

void MainWindow::on_btnAdd_clicked()
{
    Student s = getStudentFromInputs();

    if (s.getId().isEmpty()) {
        showMessage("学号不能为空！", true);
        return;
    }
    if (s.getName().isEmpty()) {
        showMessage("姓名不能为空！", true);
        return;
    }

    if (m_manager.addStudent(s)) {
        showMessage("添加成功！");
        refreshTable(m_manager.getAllStudents());
        clearInputs();
    } else {
        showMessage("学号已存在，添加失败！", true);
    }
}

void MainWindow::on_btnDelete_clicked()
{
    QString id = ui->lineEditId->text().trimmed();

    if (id.isEmpty()) {
        showMessage("请先选择要删除的学生或输入学号！", true);
        return;
    }

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "确认删除",
                                   QString("确定要删除学号为 %1 的学生吗？").arg(id),
                                   QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        if (m_manager.removeStudent(id)) {
            showMessage("删除成功！");
            refreshTable(m_manager.getAllStudents());
            clearInputs();
        } else {
            showMessage("未找到该学号的学生！", true);
        }
    }
}

void MainWindow::on_btnUpdate_clicked()
{
    Student s = getStudentFromInputs();

    if (s.getId().isEmpty()) {
        showMessage("学号不能为空！", true);
        return;
    }

    if (m_manager.updateStudent(s)) {
        showMessage("修改成功！");
        refreshTable(m_manager.getAllStudents());
    } else {
        showMessage("未找到该学号的学生！", true);
    }
}

void MainWindow::on_btnSearch_clicked()
{
    QString searchText = ui->lineEditSearch->text().trimmed();

    if (searchText.isEmpty()) {
        showMessage("请输入查询内容！", true);
        return;
    }

    QVector<Student> results;

    // 根据选择的查询方式进行查询
    int searchType = ui->comboBoxSearchType->currentIndex();

    switch (searchType) {
    case 0:  // 按学号
        {
            Student s = m_manager.findStudent(searchText);
            if (!s.getId().isEmpty()) {
                results.append(s);
            }
        }
        break;
    case 1:  // 按姓名
        results = m_manager.findStudentsByName(searchText);
        break;
    case 2:  // 按班级
        results = m_manager.findStudentsByClass(searchText);
        break;
    }

    if (results.isEmpty()) {
        showMessage("未找到匹配的学生！", true);
    } else {
        refreshTable(results);
        showMessage(QString("找到 %1 名学生").arg(results.size()));
    }
}

void MainWindow::on_btnShowAll_clicked()
{
    refreshTable(m_manager.getAllStudents());
}

void MainWindow::on_btnSave_clicked()
{
    QString filePath = m_currentFilePath;

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "保存文件",
                                   QString("是否保存到默认路径？\n%1\n\n选择\"否\"可另存为其他位置").arg(filePath),
                                   QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);

    if (reply == QMessageBox::Cancel) {
        return;
    }

    if (reply == QMessageBox::No) {
        filePath = QFileDialog::getSaveFileName(this, "保存学生数据",
                                                 m_currentFilePath,
                                                 "CSV文件 (*.csv)");
        if (filePath.isEmpty()) {
            return;
        }
        m_currentFilePath = filePath;
    }

    if (m_manager.saveToFile(filePath)) {
        showMessage(QString("保存成功！路径：%1").arg(filePath));
    } else {
        showMessage("保存失败！请检查文件路径。", true);
    }
}

void MainWindow::on_btnLoad_clicked()
{
    QString filePath = QFileDialog::getOpenFileName(this, "打开学生数据",
                                                     "",
                                                     "CSV文件 (*.csv)");

    if (filePath.isEmpty()) {
        return;
    }

    if (m_manager.loadFromFile(filePath)) {
        m_currentFilePath = filePath;
        showMessage(QString("加载成功！共 %1 名学生").arg(m_manager.getCount()));
        refreshTable(m_manager.getAllStudents());
    } else {
        showMessage("加载失败！请检查文件格式。", true);
    }
}

void MainWindow::on_tableWidget_itemClicked(QTableWidgetItem *item)
{
    int row = item->row();

    Student s;
    s.setId(ui->tableWidget->item(row, 0)->text());
    s.setName(ui->tableWidget->item(row, 1)->text());
    s.setGender(ui->tableWidget->item(row, 2)->text());
    s.setAge(ui->tableWidget->item(row, 3)->text().toInt());
    s.setMajor(ui->tableWidget->item(row, 4)->text());
    s.setClassName(ui->tableWidget->item(row, 5)->text());

    fillInputsFromStudent(s);
}

void MainWindow::on_btnClear_clicked()
{
    clearInputs();
}
