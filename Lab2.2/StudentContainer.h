#ifndef STUDENT_CONTAINER_H // Защита заголовочного файла от повторного включения
#define STUDENT_CONTAINER_H // Определение макроса STUDENT_CONTAINER_H

#include "Student.h" // Подключение определения класса STUDENT

class StudentContainer // Объявление динамического контейнера для хранения произвольного числа студентов (без STL)
{
private: // Закрытые поля контейнера
    STUDENT** items; // Указатель на динамический массив указателей на объекты STUDENT
    int size;        // Текущее количество хранимых студентов

public: // Открытые методы контейнера
    StudentContainer(); // Конструктор без параметров
    explicit StudentContainer(const STUDENT& firstStudent); // Конструктор с параметром (создает контейнер с одним студентом)
    StudentContainer(const StudentContainer& other); // Конструктор копирования (глубокое копирование всех объектов)
    ~StudentContainer(); // Деструктор (удаляет все объекты STUDENT и массив указателей)

    StudentContainer& operator=(const StudentContainer& other); // Перегрузка оператора присваивания
    STUDENT& operator[](int index); // Перегрузка оператора индексации [] для доступа и изменения элемента
    const STUDENT& operator[](int index) const; // Константная перегрузка оператора индексации [] для чтения

    int getSize() const; // Геттер для получения текущего количества студентов в контейнере
    void setStudentAt(int index, const STUDENT& student); // Сеттер для полной замены объекта на указанной позиции

    void insertAt(const STUDENT& student, int position); // Добавление нового студента на любую позицию (от 0 до size)
    void removeAt(int index); // Удаление студента по заданному индексу
    void sortByAverageAscending(); // Сортировка записей по возрастанию среднего балла
    void printAll() const; // Вывод на экран всех записей о студентах
    void printGoodAndExcellent() const; // Вывод фамилий и групп студентов, имеющих оценки 4 и 5
}; // Конец объявления класса StudentContainer

#endif // Завершение блока защиты заголовочного файла