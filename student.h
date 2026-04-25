#ifndef STUDENT_H
#define STUDENT_H

#include <QString>
#include <QStringList>

class Student
{
public:
    Student();
    Student(const QString& id, const QString& name, const QString& gender,
            int age, const QString& major, const QString& className);

    // Getters
    QString getId() const { return m_id; }
    QString getName() const { return m_name; }
    QString getGender() const { return m_gender; }
    int getAge() const { return m_age; }
    QString getMajor() const { return m_major; }
    QString getClassName() const { return m_className; }

    // Setters
    void setId(const QString& id) { m_id = id; }
    void setName(const QString& name) { m_name = name; }
    void setGender(const QString& gender) { m_gender = gender; }
    void setAge(int age) { m_age = age; }
    void setMajor(const QString& major) { m_major = major; }
    void setClassName(const QString& className) { m_className = className; }

    // Convert to/from CSV line
    QString toCsvLine() const;
    static Student fromCsvLine(const QString& line);

private:
    QString m_id;          // 学号
    QString m_name;        // 姓名
    QString m_gender;      // 性别
    int m_age;             // 年龄
    QString m_major;       // 专业
    QString m_className;   // 班级
};

#endif // STUDENT_H
