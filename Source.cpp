#include <iostream>   // Подключение библиотеки для ввода/вывода через консоль
#include <string>     // Подключение библиотеки для работы со строками
#include <fstream>    // Подключение библиотеки для работы с файлами
#include <Windows.h>  // Подключение библиотеки Windows для настройки кодировки консоли
#include <limits>     // Для очистки буфера ввода

using namespace std; // Использование стандартного пространства имён std

// Структура для хранения информации о студенте
struct Student
{
    string name;     // Имя студента
    string surname;  // Фамилия студента
    int group;       // Номер группы
    int age;         // Возраст студента
};

// Глобальные переменные
Student* students = nullptr;              // Указатель на динамический массив студентов
int studentCount = 0;                     // Количество студентов
const string FILE_OF_DATA = "MyFile.txt"; // Имя файла для хранения данных

// Функция для очистки буфера ввода
void clearInputBuffer()
{
    cin.clear();
    cin.ignore(256, '\n');
}

// Функция для проверки, содержит ли строка только буквы
bool containsOnlyLetters(const string& str)
{
    for (char c : str)
    {
        if (!isalpha(c) && c != ' ' && c != '-') // Разрешаем буквы, пробелы и дефисы
            return false;
    }
    return !str.empty();
}

// Функция для валидации возраста
bool isValidAge(int age)
{
    return age >= 16 && age <= 100; // Реалистичный диапазон возраста студента
}

// Функция для валидации имени/фамилии
bool isValidName(const string& name)
{
    return !name.empty() && containsOnlyLetters(name) && name.length() <= 50;
}

// Функция для безопасного ввода целого числа
int getValidatedInt(const string& prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        cin >> value;
        if (cin.fail())
        {
            cout << "Ошибка! Введите целое число.\n";
            clearInputBuffer();
        }
        else
        {
            clearInputBuffer();
            return value;
        }
    }
}

// Функция для безопасного ввода строки с валидацией
string getValidatedString(const string& prompt, bool isName = false)
{
    string value;
    while (true)
    {
        cout << prompt;
        getline(cin, value);

        if (value.empty())
        {
            cout << "Ошибка! Поле не может быть пустым.\n";
            continue;
        }

        if (isName && !isValidName(value))
        {
            cout << "Ошибка! Допускаются только буквы, пробелы и дефисы. Максимальная длина - 50 символов.\n";
            continue;
        }

        return value;
    }
}

// Функция для сохранения массива студентов в файл
void saveToFile()
{
    ofstream fout(FILE_OF_DATA);
    if (!fout)
    {
        cout << "Ошибка открытия файла для записи\n";
        return;
    }

    fout << studentCount << endl;
    for (int i = 0; i < studentCount; i++)
    {
        fout << students[i].name << " "
            << students[i].surname << " "
            << students[i].age << " "
            << students[i].group << endl;
    }
    fout.close();
}

// Функция для загрузки массива студентов из файла
void loadFile()
{
    ifstream fin(FILE_OF_DATA);
    if (!fin)
    {
        cout << "Файл не найден. Будет создан новый при сохранении.\n";
        return;
    }

    // Освобождаем существующую память, если есть
    if (students != nullptr)
    {
        delete[] students;
        students = nullptr;
    }

    fin >> studentCount;
    if (fin.fail() || studentCount < 0)
    {
        cout << "Ошибка чтения файла: некорректное количество студентов\n";
        studentCount = 0;
        fin.close();
        return;
    }

    if (studentCount > 0)
    {
        students = new Student[studentCount];
        for (int i = 0; i < studentCount; i++)
        {
            fin >> students[i].name >> students[i].surname >> students[i].age >> students[i].group;
            if (fin.fail())
            {
                cout << "Ошибка чтения данных студента " << i + 1 << "\n";
                delete[] students;
                students = nullptr;
                studentCount = 0;
                fin.close();
                return;
            }
        }
    }
    fin.close();
}

// Функция отображения текстового меню
void showMenu()
{
    cout << "\n ========= Меню =========\n";
    cout << "1. Показать всех студентов\n";
    cout << "2. Добавить студента\n";
    cout << "3. Изменить студента\n";
    cout << "4. Удалить студента\n";
    cout << "5. Поиск студентов\n";
    cout << "0. Выход\n";
    cout << "Выберите пункт: ";
}

// Функция отображения списка студентов
void showStudents()
{
    if (studentCount == 0)
    {
        cout << "Список студентов пуст.\n";
        return;
    }

    cout << "\n=== Список студентов ===\n";
    for (int i = 0; i < studentCount; i++)
    {
        cout << i + 1 << ". " << students[i].name << " "
            << students[i].surname << ", возраст: "
            << students[i].age
            << ", группа: " << students[i].group << endl;
    }
}

// Функция добавления нового студента
void addStudent()
{
    Student s;

    // Ввод и валидация данных

    s.name = getValidatedString("Введите имя: ", true);
    s.surname = getValidatedString("Введите фамилию: ", true);

    // Ввод возраста с валидацией
    while (true)
    {
        s.age = getValidatedInt("Введите возраст: ");
        if (isValidAge(s.age))
            break;
        cout << "Ошибка! Возраст должен быть от 16 до 100 лет.\n";
    }

    s.group = getValidatedInt("Введите номер группы: ");

    // Создание нового массива
    Student* temp = new Student[studentCount + 1];
    for (int i = 0; i < studentCount; i++)
        temp[i] = students[i];
    temp[studentCount] = s;

    // Освобождение старой памяти и обновление указателя
    if (students != nullptr)
        delete[] students;
    students = temp;
    studentCount++;

    cout << "Студент " << s.name << " " << s.surname << " успешно добавлен.\n";
    saveToFile();
}

//Функция поиска студентов
void searchStudents()
{
    bool isFound = false;
    string sudentSurname;
    if (studentCount == 0)
    {
        cout << "Список пуст.";
        return;
    }
    cout << "Введите фамилию студента для поиска: ";
    cin >> sudentSurname;
    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].surname == sudentSurname)
        {
            cout << i + 1 << ". " << students[i].name << ". " << students[i].surname << ". " << students[i].age << ". " << students[i].group << endl;
            isFound = true;
        }
    }
    if (!isFound)
    {
        cout << "Студент не найден." << endl;
    }
}

// Функция изменения данных студента
void changeStudent()
{
    if (studentCount == 0)
    {
        cout << "Нет студентов для изменения.\n";
        return;
    }

    showStudents();
    int index = getValidatedInt("Введите номер студента для изменения: ");

    if (index <= 0 || index > studentCount)
    {
        cout << "Неправильный номер. Допустимый диапазон: 1-" << studentCount << "\n";
        return;
    }

    index--;

    // Ввод и валидация новых данных
    cout << "Изменение студента: " << students[index].name << " " << students[index].surname << students[index].group << endl;

    students[index].name = getValidatedString("Введите новое имя: ", true);
    students[index].surname = getValidatedString("Введите новую фамилию: ", true);

    cout << "Введите новую группу: ";
    cin >> students[index].group;
    

    while (true)
    {
        students[index].age = getValidatedInt("Введите новый возраст: ");
        if (isValidAge(students[index].age))
            break;
        cout << "Ошибка! Возраст должен быть от 16 до 100 лет.\n";
    }

    cout << "Данные студента успешно обновлены.\n";
    saveToFile();
}

// Функция удаления студента
void deleteStudent()
{
    if (studentCount == 0)
    {
        cout << "Нет студентов для удаления.\n";
        return;
    }

    showStudents();
    int index = getValidatedInt("Введите номер студента для удаления: ");

    if (index <= 0 || index > studentCount)
    {
        cout << "Неправильный номер. Допустимый диапазон: 1-" << studentCount << "\n";
        return;
    }

    index--;

    string deletedName = students[index].name;
    string deletedSurname = students[index].surname;

    if (studentCount == 1)
    {
        // Если удаляем последнего студента
        delete[] students;
        students = nullptr;
        studentCount = 0;
    }
    else
    {
        // Создаем новый массив без удаляемого элемента
        Student* temp = new Student[studentCount - 1];
        for (int i = 0, j = 0; i < studentCount; i++)
        {
            if (i != index)
                temp[j++] = students[i];
        }

        delete[] students;
        students = temp;
        studentCount--;
    }

    cout << "Студент " << deletedName << " " << deletedSurname << " успешно удалён.\n";
    saveToFile();
}

// Главная функция программы
int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    loadFile();

    while (true)
    {
        showMenu();
        int choice = getValidatedInt("");

        switch (choice)
        {
        case 1:
            showStudents();
            break;
        case 2:
            addStudent();
            break;
        case 3:
            changeStudent();
            break;
        case 4:
            deleteStudent();
            break;
        case 5:
            searchStudents();
            break;
        case 0:
            if (students != nullptr)
                delete[] students;
            cout << "Программа завершена. До свидания!\n";
            return 0;
        default:
            cout << "Неверный выбор! Пожалуйста, выберите пункт от 0 до 5.\n";
        }
    }
}