#ifndef STUDENT_H // Защита заголовочного файла от повторного включения
#define STUDENT_H // Определение макроса STUDENT_H

#include <iostream>       // Подключение потоков ввода-вывода (cin, cout)
#include <string>         // Подключение типа std::string
#include "AppException.h" // Подключение пользовательского класса исключений

class STUDENT // Объявление класса STUDENT согласно варианту 2
{
private: // Секция закрытых полей класса
    std::string fullName;    // Поле для хранения фамилии и инициалов студента
    std::string groupNumber; // Поле для хранения номера группы студента
    int* grades;             // Указатель на динамический массив оценок успеваемости
    int gradesCount;         // Количество элементов в динамическом массиве оценок

public: // Секция открытых методов класса
    STUDENT(); // Конструктор без параметров
    STUDENT(const std::string& name, const std::string& group, const int* marks, int count); // Конструктор с параметрами
    STUDENT(const STUDENT& other); // Конструктор копирования (глубокое копирование динамического массива)
    ~STUDENT(); // Деструктор (освобождает память динамического массива оценок)

    STUDENT& operator=(const STUDENT& other); // Перегрузка оператора присваивания для глубокого копирования

    void setFullName(const std::string& name); // Сеттер для установки фамилии и инициалов
    void setGroupNumber(const std::string& group); // Сеттер для установки номера группы
    void setGrades(const int* marks, int count); // Сеттер для установки массива оценок

    std::string getFullName() const; // Геттер для получения фамилии и инициалов
    std::string getGroupNumber() const; // Геттер для получения номера группы
    const int* getGrades() const; // Геттер для получения указателя на массив оценок (только чтение)
    int getGradesCount() const; // Геттер для получения количества оценок

    double getAverageGrade() const; // Метод вычисления среднего балла студента
    bool hasOnlyFourAndFive() const; // Метод проверки, что все оценки студента — только 4 и 5

    friend std::ostream& operator<<(std::ostream& out, const STUDENT& student); // Перегрузка операции вставки в поток <<
    friend std::istream& operator>>(std::istream& in, STUDENT& student); // Перегрузка операции извлечения из потока >>
}; // Конец объявления класса STUDENT

#endif // Завершение блока защиты заголовочного файла