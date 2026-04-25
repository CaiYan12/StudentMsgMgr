#include "student.h"

Student::Student()
    : m_age(0)
{
}

Student::Student(const QString& id, const QString& name, const QString& gender,
                 int age, const QString& major, const QString& className)
    : m_id(id)
    , m_name(name)
    , m_gender(gender)
    , m_age(age)
    , m_major(major)
    , m_className(className)
{
}

QString Student::toCsvLine() const
{
    return QString("%1,%2,%3,%4,%5,%6")
        .arg(m_id)
        .arg(m_name)
        .arg(m_gender)
        .arg(m_age)
        .arg(m_major)
        .arg(m_className);
}

Student Student::fromCsvLine(const QString& line)
{
    QStringList parts = line.split(',');
    if (parts.size() < 6) {
        return Student();
    }

    Student s;
    s.setId(parts[0].trimmed());
    s.setName(parts[1].trimmed());
    s.setGender(parts[2].trimmed());
    s.setAge(parts[3].trimmed().toInt());
    s.setMajor(parts[4].trimmed());
    s.setClassName(parts[5].trimmed());

    return s;
}
