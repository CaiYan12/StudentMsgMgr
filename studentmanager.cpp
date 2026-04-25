#include "studentmanager.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>

StudentManager::StudentManager()
{
}

bool StudentManager::addStudent(const Student& student)
{
    if (idExists(student.getId())) {
        return false;  // ID already exists
    }
    m_students.append(student);
    return true;
}

bool StudentManager::removeStudent(const QString& id)
{
    for (int i = 0; i < m_students.size(); ++i) {
        if (m_students[i].getId() == id) {
            m_students.remove(i);
            return true;
        }
    }
    return false;
}

bool StudentManager::updateStudent(const Student& student)
{
    for (int i = 0; i < m_students.size(); ++i) {
        if (m_students[i].getId() == student.getId()) {
            m_students[i] = student;
            return true;
        }
    }
    return false;
}

Student StudentManager::findStudent(const QString& id) const
{
    for (const Student& s : m_students) {
        if (s.getId() == id) {
            return s;
        }
    }
    return Student();  // Return empty student if not found
}

QVector<Student> StudentManager::findStudentsByName(const QString& name) const
{
    QVector<Student> result;
    for (const Student& s : m_students) {
        if (s.getName().contains(name, Qt::CaseInsensitive)) {
            result.append(s);
        }
    }
    return result;
}

QVector<Student> StudentManager::findStudentsByClass(const QString& className) const
{
    QVector<Student> result;
    for (const Student& s : m_students) {
        if (s.getClassName().contains(className, Qt::CaseInsensitive)) {
            result.append(s);
        }
    }
    return result;
}

bool StudentManager::saveToFile(const QString& filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "Cannot open file for writing:" << filePath;
        return false;
    }

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);

    // Write BOM for Excel compatibility
    out << "\xEF\xBB\xBF";

    // Write header
    out << "学号,姓名,性别,年龄,专业,班级\n";

    // Write data
    for (const Student& s : m_students) {
        out << s.toCsvLine() << "\n";
    }

    file.close();
    return true;
}

bool StudentManager::loadFromFile(const QString& filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Cannot open file for reading:" << filePath;
        return false;
    }

    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8);

    m_students.clear();

    // Skip BOM if present
    QString firstLine = in.readLine();
    if (firstLine.startsWith("\xEF\xBB\xBF")) {
        firstLine = firstLine.mid(1);  // Remove BOM character
    }

    // Check if first line is header
    if (firstLine.contains("学号") || firstLine.contains("ID") || firstLine.contains("id")) {
        // It's a header line, skip it
    } else {
        // It's data, parse it
        Student s = Student::fromCsvLine(firstLine);
        if (!s.getId().isEmpty()) {
            m_students.append(s);
        }
    }

    // Read remaining lines
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (!line.isEmpty()) {
            Student s = Student::fromCsvLine(line);
            if (!s.getId().isEmpty()) {
                m_students.append(s);
            }
        }
    }

    file.close();
    return true;
}

bool StudentManager::idExists(const QString& id) const
{
    for (const Student& s : m_students) {
        if (s.getId() == id) {
            return true;
        }
    }
    return false;
}
