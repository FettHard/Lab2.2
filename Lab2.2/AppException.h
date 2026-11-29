#ifndef APP_EXCEPTION_H // Защита заголовочного файла от повторного включения (начало блока)
#define APP_EXCEPTION_H // Определение макроса APP_EXCEPTION_H

#include <exception> // Подключение базового класса стандартных исключений std::exception
#include <string>    // Подключение класса строк std::string
#include <iostream>  // Подключение стандартных потоков ввода-вывода

class AppException : public std::exception // Объявление класса исключений, наследуемого от std::exception
{
private: // Секция закрытых полей класса
    std::string message; // Поле для хранения текста с описанием ошибки

public: // Секция открытых методов класса
    AppException(); // Конструктор без параметров
    explicit AppException(const std::string& msg); // Конструктор с параметром (текст ошибки)
    AppException(const AppException& other); // Конструктор копирования
    ~AppException() noexcept override; // Деструктор (помечен noexcept согласно std::exception)

    void setMessage(const std::string& msg); // Сеттер для изменения текста исключения
    std::string getMessage() const; // Геттер для получения текста исключения

    const char* what() const noexcept override; // Переопределение стандартного метода возврата текста ошибки
}; // Конец объявления класса AppException

#endif // Завершение блока защиты заголовочного файла