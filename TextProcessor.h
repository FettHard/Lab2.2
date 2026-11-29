#ifndef TEXT_PROCESSOR_H // Защита заголовочного файла от повторного включения
#define TEXT_PROCESSOR_H // Определение макроса TEXT_PROCESSOR_H

#include <string>         // Подключение типа std::string
#include "AppException.h" // Подключение пользовательского класса исключений

class TextProcessor // Класс для выполнения Части 2 (файловые и строковые потоки)
{
private: // Секция закрытых полей и вспомогательных методов
    std::string fileName;   // Имя текстового файла для чтения
    std::string searchWord; // Заданное с клавиатуры слово для поиска в предложениях

    static unsigned char toLowerWin1251(unsigned char ch); // Вспомогательный метод перевода символа в нижний регистр (ANSI/CP1251)
    static std::string normalizeWord(const std::string& rawWord); // Метод очистки слова от знаков препинания и приведения к нижнему регистру
    static bool sentenceContainsWord(const std::string& sentence, const std::string& targetLower); // Проверка наличия слова в предложении через строковый поток

public: // Секция открытых методов класса
    TextProcessor(); // Конструктор без параметров
    TextProcessor(const std::string& file, const std::string& word); // Конструктор с параметрами
    TextProcessor(const TextProcessor& other); // Конструктор копирования
    ~TextProcessor(); // Деструктор

    TextProcessor& operator=(const TextProcessor& other); // Перегрузка оператора присваивания

    void setFileName(const std::string& file); // Сеттер имени файла
    void setSearchWord(const std::string& word); // Сеттер искомого слова

    std::string getFileName() const; // Геттер имени файла
    std::string getSearchWord() const; // Геттер искомого слова

    void findSentencesWithWord() const; // Основной метод: читает файл и выводит предложения с заданным словом
}; // Конец объявления класса TextProcessor

#endif // Завершение блока защиты заголовочного файла