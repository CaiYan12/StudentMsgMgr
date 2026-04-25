#ifndef STUDENTMANAGER_H
#define STUDENTMANAGER_H

#include <QVector>
#include <QString>
#include "student.h"

class StudentManager
{
public:
    StudentManager();

    // CRUD operations
    bool addStudent(const Student& student);
    bool removeStudent(const QString& id);
    bool updateStudent(const Student& student);
    Student findStudent(const QString& id) const;
    QVector<Student> findStudentsByName(const QString& name) const;
    QVector<Student> findStudentsByClass(const QString& className) const;

    // Get all students
    QVector<Student> getAllStudents() const { return m_students; }
    int getCount() const { return m_students.size(); }

    // File operations
    bool saveToFile(const QString& filePath);
    bool loadFromFile(const QString& filePath);

    // Clear all
    void clearAll() { m_students.clear(); }

    // Check if ID exists
    bool idExists(const QString& id) const;

private:
    QVector<Student> m_students;
};

#endif // STUDENTMANAGER_H
