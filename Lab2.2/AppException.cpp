#include "AppException.h" // Подключение заголовочного файла класса AppException

AppException::AppException() : message("Неизвестная ошибка") // Реализация конструктора без параметров со значением по умолчанию
{
    std::cout << "[AppException] Вызван конструктор без параметров\n"; // Вывод информации о вызове конструктора
} // Конец конструктора без параметров

AppException::AppException(const std::string& msg) : message(msg) // Реализация конструктора с параметром
{
    std::cout << "[AppException] Вызван конструктор с параметрами\n"; // Вывод информации о вызове конструктора
} // Конец конструктора с параметром

AppException::AppException(const AppException& other) : message(other.message) // Реализация конструктора копирования
{
    std::cout << "[AppException] Вызван конструктор копирования\n"; // Вывод информации о вызове конструктора
} // Конец конструктора копирования

AppException::~AppException() noexcept // Реализация деструктора класса исключения
{
    std::cout << "[AppException] Вызван деструктор\n"; // Вывод информации о вызове деструктора
} // Конец деструктора

void AppException::setMessage(const std::string& msg) // Реализация сеттера для текста ошибки
{
    message = msg; // Запись нового текста ошибки в поле message
} // Конец сеттера setMessage

std::string AppException::getMessage() const // Реализация геттера для текста ошибки
{
    return message; // Возврат строки с текстом ошибки
} // Конец геттера getMessage

const char* AppException::what() const noexcept // Реализация переопределенного метода what()
{
    return message.c_str(); // Возврат C-строки (указателя на массив символов) для блока catch
} // Конец метода what()