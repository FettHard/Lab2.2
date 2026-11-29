#include "TextProcessor.h" // Подключение заголовочного файла класса TextProcessor
#include <iostream>        // Подключение потоков ввода-вывода
#include <fstream>         // Подключение файловых потоков (std::ifstream)
#include <sstream>         // Подключение строковых потоков (std::istringstream, std::ostringstream)

TextProcessor::TextProcessor() : fileName(""), searchWord("") // Реализация конструктора без параметров
{
    std::cout << "[TextProcessor] Вызван конструктор без параметров\n"; // Вывод информации о вызове конструктора
} // Конец конструктора без параметров

TextProcessor::TextProcessor(const std::string& file, const std::string& word) : fileName(""), searchWord("") // Реализация конструктора с параметрами
{
    setFileName(file);   // Установка имени файла с валидацией
    setSearchWord(word); // Установка искомого слова с валидацией
    std::cout << "[TextProcessor] Вызван конструктор с параметрами\n"; // Вывод информации о вызове конструктора
} // Конец конструктора с параметрами

TextProcessor::TextProcessor(const TextProcessor& other) : fileName(other.fileName), searchWord(other.searchWord) // Реализация конструктора копирования
{
    std::cout << "[TextProcessor] Вызван конструктор копирования\n"; // Вывод информации о вызове конструктора
} // Конец конструктора копирования

TextProcessor::~TextProcessor() // Реализация деструктора класса TextProcessor
{
    std::cout << "[TextProcessor] Вызван деструктор\n"; // Вывод информации о вызове деструктора
} // Конец деструктора

TextProcessor& TextProcessor::operator=(const TextProcessor& other) // Реализация оператора присваивания
{
    if (this != &other) // Проверка на отсутствие самоприсваивания
    {
        fileName = other.fileName;     // Копирование имени файла
        searchWord = other.searchWord; // Копирование искомого слова
    } // Конец проверки
    return *this; // Возврат ссылки на текущий объект
} // Конец оператора присваивания

void TextProcessor::setFileName(const std::string& file) // Реализация сеттера имени файла
{
    if (file.empty()) // Проверка, что имя файла не пустое
    {
        throw AppException("Ошибка: имя файла не может быть пустым!"); // Выброс исключения
    } // Конец проверки
    fileName = file; // Сохранение имени файла
} // Конец сеттера setFileName

void TextProcessor::setSearchWord(const std::string& word) // Реализация сеттера искомого слова
{
    if (word.empty()) // Проверка, что искомое слово не пустое
    {
        throw AppException("Ошибка: искомое слово не может быть пустым!"); // Выброс исключения
    } // Конец проверки
    searchWord = word; // Сохранение искомого слова
} // Конец сеттера setSearchWord

std::string TextProcessor::getFileName() const // Реализация геттера имени файла
{
    return fileName; // Возврат имени файла
} // Конец геттера getFileName

std::string TextProcessor::getSearchWord() const // Реализация геттера искомого слова
{
    return searchWord; // Возврат искомого слова
} // Конец геттера getSearchWord

unsigned char TextProcessor::toLowerWin1251(unsigned char ch) // Перевод символа в нижний регистр для латиницы и кириллицы Windows-1251
{
    if (ch >= 'A' && ch <= 'Z') // Если символ — заглавная латинская буква
    {
        return static_cast<unsigned char>(ch - 'A' + 'a'); // Перевод в строчную латинскую букву
    } // Конец проверки латиницы
    if (ch >= 192 && ch <= 223) // Если символ — заглавная русская буква 'А'..'Я' в кодировке Windows-1251
    {
        return static_cast<unsigned char>(ch + 32); // Сдвиг кода на +32 для получения строчной буквы 'а'..'я'
    } // Конец проверки кириллицы
    if (ch == 168) // Если символ — заглавная русская буква 'Ё' в Windows-1251
    {
        return 184; // Возврат кода строчной буквы 'ё'
    } // Конец проверки буквы Ё
    return ch; // Остальные символы возвращаются без изменений
} // Конец метода toLowerWin1251

std::string TextProcessor::normalizeWord(const std::string& rawWord) // Очистка слова от знаков препинания по краям и перевод в нижний регистр
{
    const std::string punct = ".,!?;:\"'()[]{}<>«»—-"; // Набор знаков пунктуации, которые могут примыкать к слову
    size_t start = 0; // Индекс начала чистого слова
    size_t end = rawWord.size(); // Индекс конца чистого слова

    while (start < end && punct.find(rawWord[start]) != std::string::npos) // Сдвиг левой границы, пока встречаются знаки препинания
    {
        ++start; // Пропуск ведущего знака препинания
    } // Конец очистки слева

    while (end > start && punct.find(rawWord[end - 1]) != std::string::npos) // Сдвиг правой границы, пока встречаются знаки препинания
    {
        --end; // Пропуск завершающего знака препинания
    } // Конец очистки справа

    std::string clean = rawWord.substr(start, end - start); // Выделение очищенной подстроки
    for (size_t i = 0; i < clean.size(); ++i) // Цикл приведения каждого символа к нижнему регистру
    {
        clean[i] = static_cast<char>(toLowerWin1251(static_cast<unsigned char>(clean[i]))); // Замена символа на строчный
    } // Конец цикла
    return clean; // Возврат нормализованного слова
} // Конец метода normalizeWord

bool TextProcessor::sentenceContainsWord(const std::string& sentence, const std::string& targetLower) // Проверка наличия слова в предложении
{
    std::istringstream wordStream(sentence); // Создание строкового потока ввода из текста одного предложения
    std::string token; // Переменная для поочередного извлечения слов из строкового потока

    while (wordStream >> token) // Извлечение очередного слова (разделенного пробелами) из строкового потока
    {
        if (normalizeWord(token) == targetLower) // Сравнение очищенного слова в нижнем регистре с искомым словом
        {
            return true; // Слово найдено в предложении
        } // Конец сравнения
    } // Конец чтения слов предложения

    return false; // Если дошли до конца предложения и слово не встретилось, возвращаем false
} // Конец метода sentenceContainsWord

void TextProcessor::findSentencesWithWord() const // Реализация основного метода поиска предложений с заданным словом
{
    if (fileName.empty()) // Проверка, задано ли имя файла
    {
        throw AppException("Ошибка: сначала необходимо указать имя файла!"); // Выброс исключения
    } // Конец проверки имени файла

    std::string targetLower = normalizeWord(searchWord); // Нормализация искомого слова
    if (targetLower.empty()) // Проверка, что после очистки от знаков препинания слово не стало пустым
    {
        throw AppException("Ошибка: искомое слово не содержит букв или цифр!"); // Выброс исключения
    } // Конец проверки слова

    std::ifstream inFile(fileName); // Открытие файлового потока для чтения текста
    if (!inFile.is_open()) // Проверка успешности открытия файла
    {
        throw AppException("Ошибка: не удалось открыть файл \"" + fileName + "\"!"); // Выброс исключения с именем файла
    } // Конец проверки открытия файла

    std::ostringstream fileBuffer; // Создание строкового потока вывода для считывания всего содержимого файла
    fileBuffer << inFile.rdbuf();  // Копирование буфера файлового потока в строковый поток
    inFile.close();                // Закрытие файлового потока

    std::string text = fileBuffer.str(); // Получение всего текста файла в виде одной строки
    if (text.empty()) // Проверка, не пуст ли файл
    {
        throw AppException("Ошибка: файл \"" + fileName + "\" пуст!"); // Выброс исключения
    } // Конец проверки пустого файла

    std::cout << "\nПредложения, содержащие слово \"" << searchWord << "\":\n"; // Вывод заголовка результатов

    std::string currentSentence; // Буфер для накопления символов текущего предложения
    int matchCount = 0;          // Счетчик найденных предложений

    for (size_t i = 0; i < text.size(); ++i) // Посимвольный проход по тексту для выделения предложений
    {
        char ch = text[i]; // Текущий символ текста

        if (ch == '\r' || ch == '\n') // Если встретился перенос строки внутри текста
        {
            if (!currentSentence.empty() && currentSentence.back() != ' ') // Чтобы слова с разных строк не склеивались
            {
                currentSentence += ' '; // Замена переноса строки на пробел
            } // Конец проверки пробела
            continue; // Переход к следующему символу
        } // Конец обработки переноса строки

        if (currentSentence.empty() && (ch == ' ' || ch == '\t')) // Пропуск ведущих пробелов и табуляций перед началом предложения
        {
            continue; // Переход к следующему символу
        } // Конец пропуска ведущих пробелов

        currentSentence += ch; // Добавление текущего символа к формируемому предложению

        if (ch == '.' || ch == '!' || ch == '?') // Проверка, является ли символ концом предложения
        {
            while (i + 1 < text.size() && (text[i + 1] == '.' || text[i + 1] == '!' || text[i + 1] == '?')) // Обработка многоточия (...) или знаков (?!)
            {
                currentSentence += text[++i]; // Добавление оставшихся завершающих знаков препинания к тому же предложению
            } // Конец цикла многоточия

            if (sentenceContainsWord(currentSentence, targetLower)) // Проверка предложения через строковый поток
            {
                ++matchCount; // Увеличение счетчика найденных предложений
                std::cout << matchCount << ") " << currentSentence << "\n"; // Вывод найденного предложения на экран
            } // Конец проверки совпадения

            currentSentence.clear(); // Очистка буфера для сбора следующего предложения
        } // Конец обработки конца предложения
    } // Конец цикла по всему тексту

    if (!currentSentence.empty()) // Если в конце файла остался текст без финальной точки
    {
        if (sentenceContainsWord(currentSentence, targetLower)) // Проверка последнего фрагмента на наличие искомого слова
        {
            ++matchCount; // Увеличение счетчика найденных предложений
            std::cout << matchCount << ") " << currentSentence << "\n"; // Вывод предложения
        } // Конец проверки совпадения
    } // Конец обработки остатка текста

    if (matchCount == 0) // Если ни одного подходящего предложения не найдено
    {
        std::cout << "Предложений, содержащих заданное слово, не найдено.\n"; // Вывод уведомления пользователю
    } // Конец проверки счетчика
} // Конец метода findSentencesWithWord