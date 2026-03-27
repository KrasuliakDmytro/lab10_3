#define NOMINMAX
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>
#include <Windows.h>

using namespace std;

struct Transfer
{
    string payerAccount;
    string receiverAccount;
    double amount;
};

// Функції
string InputFileName();
void ShowMenu();
void CreateTransferList(const string& filename);
void ViewTransfers(const string& filename);
void AddTransfer(const string& filename);
double CalculateTotalForPayer(const string& filename, const string& payerAccount);

// Допоміжна функція для безпечного вводу числа
double InputDouble(const string& prompt);

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    string filename = InputFileName();
    int choice;

    do
    {
        ShowMenu();
        cout << "Виберіть дію: ";
        cin >> choice;

        // Перевірка вводу
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Помилка: введено не число. Спробуйте ще раз.\n";
            continue;
        }

        switch (choice)
        {
        case 1:
            CreateTransferList(filename);
            break;
        case 2:
            ViewTransfers(filename);
            break;
        case 3:
            AddTransfer(filename);
            break;
        case 4:
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // очистка буфера
            string payer;
            cout << "Введіть розрахунковий рахунок платника: ";
            getline(cin, payer);
            double total = CalculateTotalForPayer(filename, payer);
            if (total == 0)
                cout << "Платника з таким рахунком не знайдено.\n";
            else
                cout << "Сума, знята з рахунку платника " << payer << ": " << total << " грн\n";
            break;
        }
        case 0:
            cout << "Вихід з програми.\n";
            break;
        default:
            cout << "Невірний вибір. Спробуйте ще раз.\n";
        }

    } while (choice != 0);

    return 0;
}

// Введення імені файлу
string InputFileName()
{
    string filename;
    cout << "Введіть ім'я файлу для збереження переказів: ";
    getline(cin, filename);
    return filename;
}

// Вивід меню
void ShowMenu()
{
    cout << "\n--- Меню ---\n";
    cout << "1. Створити новий список переказів\n";
    cout << "2. Переглянути список переказів\n";
    cout << "3. Додати переказ\n";
    cout << "4. Показати суму для платника\n";
    cout << "0. Вихід\n";
}

// Створення нового файлу зі списком
void CreateTransferList(const string& filename)
{
    ofstream fout(filename);
    if (!fout)
    {
        cout << "Помилка при створенні файлу!\n";
        return;
    }

    int n;
    do
    {
        cout << "Введіть кількість переказів для нового списку: ";
        cin >> n;

        if (cin.fail() || n <= 0)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Помилка: введіть додатне число.\n";
        }
    } while (n <= 0);

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Очищаємо буфер після вводу n

    for (int i = 0; i < n; ++i)
    {
        string payer, receiver;
        double amount;

        cout << "\nПереказ №" << i + 1 << ":\n";

        // Вводимо платника
        do {
            cout << "Введіть розрахунковий рахунок платника: ";
            getline(cin, payer);
        } while (payer.empty());

        // Вводимо одержувача
        do {
            cout << "Введіть розрахунковий рахунок одержувача: ";
            getline(cin, receiver);
        } while (receiver.empty());

        // Вводимо суму
        amount = InputDouble("Введіть суму переказу: ");

        // Очищаємо буфер після вводу числа, щоб наступний getline працював правильно
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        fout << payer << " " << receiver << " " << amount << "\n";
    }

    fout.close();
    cout << "Новий список переказів створено у файлі " << filename << endl;
}

// Перегляд файлу у вигляді таблиці
void ViewTransfers(const string& filename)
{
    ifstream fin(filename);
    if (!fin)
    {
        cout << "Помилка відкриття файлу!\n";
        return;
    }

    string payer, receiver;
    double amount;

    cout << "\n----------------------------------------------------------\n";
    cout << "| № | Рахунок платника | Рахунок одержувача | Сума (грн) |\n";
    cout << "----------------------------------------------------------\n";

    int i = 1;
    while (fin >> payer >> receiver >> amount)
    {
        cout << "| " << setw(1) << i++
            << " | " << setw(16) << left << payer
            << " | " << setw(18) << receiver
            << " | " << setw(10) << right << fixed << setprecision(2) << amount
            << " |\n";
    }
    cout << "----------------------------------------------------------\n";

    fin.close();
}

// Додавання одного переказу у кінець файлу
void AddTransfer(const string& filename)
{
    ofstream fout(filename, ios::app);
    if (!fout)
    {
        cout << "Помилка відкриття файлу!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string payer, receiver;
    double amount;

    cout << "Введіть розрахунковий рахунок платника: ";
    getline(cin, payer);
    cout << "Введіть розрахунковий рахунок одержувача: ";
    getline(cin, receiver);
    amount = InputDouble("Введіть суму переказу: ");

    fout << payer << " " << receiver << " " << amount << "\n";

    fout.close();
    cout << "Переказ додано успішно.\n";
}

// Підрахунок загальної суми для певного платника
double CalculateTotalForPayer(const string& filename, const string& payerAccount)
{
    ifstream fin(filename);
    if (!fin)
    {
        cout << "Помилка відкриття файлу!\n";
        return 0;
    }

    string payer, receiver;
    double amount;
    double total = 0;

    while (fin >> payer >> receiver >> amount)
    {
        if (payer == payerAccount)
            total += amount;
    }

    fin.close();
    return total;
}

// Безпечний ввід числа
double InputDouble(const string& prompt)
{
    double value;
    while (true)
    {
        cout << prompt;
        cin >> value;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Помилка вводу. Спробуйте ще раз.\n";
        }
        else
        {
            return value;
        }
    }
}