#include <iostream>
#include <iomanip>
#include <string.h>
#include <chrono>
#include <ctime>
#include <cstdlib>

#include "sorts.h"

using namespace std;

// Перечисление для описания способа заполнения массива данными
enum TypeOderData
{
    ODERUP = 1,   // по возрастанию
    ODERDOWN = 2, // по убыванию
    RANDOM = 3    // случайный
};

// Структура, которая описывает один элемент информационной таблицы
struct DataSort
{
    char nameSort[100]; // Название сортировки / эксперимента
    TypeOderData type;  // Тип исходного массива
    int size;           // Размер массива
    double time;        // Время работы сортировки (сек)
};

// Информационная таблица и массив индексов для косвенной сортировки строк
DataSort InfoTab[100];
int oderIX[100] = {0};

// Вспомогательная функция получения текстового названия типа массива
const char* getTypeName(TypeOderData type)
{
    switch (type)
    {
        case ODERUP:   return "Ordered up";
        case ODERDOWN: return "Ordered down";
        case RANDOM:   return "Random";
        default:       return "Unknown";
    }
}

// Сортировка информационной таблицы по выбранному полю (косвенная через masIX)
void SortInfoTab(DataSort *tab, int *masIX, int size, int field)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size - 1 - i; j++)
        {
            bool needSwap = false;

            // Блок анализа поля структуры для сортировки
            switch (field)
            {
                case 1: // по названию (nameSort)
                    if (strcmp(tab[masIX[j]].nameSort, tab[masIX[j + 1]].nameSort) > 0)
                        needSwap = true;
                    break;

                case 2: // по типу массива (type)
                    if (tab[masIX[j]].type > tab[masIX[j + 1]].type)
                        needSwap = true;
                    break;

                case 3: // по размеру массива (size)
                    if (tab[masIX[j]].size > tab[masIX[j + 1]].size)
                        needSwap = true;
                    break;

                case 4: // по времени работы (time)
                    if (tab[masIX[j]].time > tab[masIX[j + 1]].time)
                        needSwap = true;
                    break;

                default:
                    break;
            }

            if (needSwap)
            {
                int tmp = masIX[j];
                masIX[j] = masIX[j + 1];
                masIX[j + 1] = tmp;
            }
        }
    }
}

// Печать информационной таблицы в консоль
void PrintInfoTable(DataSort *tab, int *masIX, int size)
{
    cout << "\n+-----+--------------------------+--------------+--------+----------------+\n";
    cout << "|  N  | " << left << setw(24) << "Sorting algorithm"
         << " | " << setw(12) << "Array type"
         << " | " << setw(6)  << "Size"
         << " | " << setw(14) << "Time (sec)"
         << " |\n";
    cout << "+-----+--------------------------+--------------+--------+----------------+\n";

    for (int i = 0; i < size; i++)
    {
        const DataSort &row = tab[masIX[i]];
        cout << "| " << right << setw(3) << (i + 1)
             << " | " << left  << setw(24) << row.nameSort
             << " | " << setw(12) << getTypeName(row.type)
             << " | " << right << setw(6)  << row.size
             << " | " << fixed << setprecision(6) << setw(14) << row.time
             << " |\n";
    }
    cout << "+-----+--------------------------+--------------+--------+----------------+\n";
}

// Запуск одной сортировки и замер времени
double measureSort(int *arr, int size, int variant)
{
    auto start = chrono::high_resolution_clock::now();

    switch (variant)
    {
        case 1: sort_1_2_2(arr, size); break;
        case 2: sort_1_3_2(arr, size); break;
        case 3: sort_1_4(arr, size);   break;
        case 4: sort_1_5(arr, size);   break;
    }

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed = end - start;
    return elapsed.count();
}

// Формирование информационной таблицы по серии тестов
int fillInfoTable()
{
    const char* sortNames[4] = {
        "1.2 Simple sort",
        "1.3 Exchange sort",
        "1.4 Insertion sort",
        "1.5 Selection sort"
    };

    // Набор размеров для исследования
    int sizes[] = {100, 500, 1000};
    int sizesCount = 3;

    // Типы массивов
    TypeOderData types[] = { ODERUP, ODERDOWN, RANDOM };
    int typesCount = 3;

    int minVal = -500;
    int maxVal = 500;

    int row = 0;

    for (int variant = 1; variant <= 4; variant++)
    {
        for (int t = 0; t < typesCount; t++)
        {
            for (int s = 0; s < sizesCount; s++)
            {
                int sz = sizes[s];
                if (row >= 100) break;

                int *arr = CreateDArray(sz, minVal, maxVal, (int)types[t]);
                if (arr == NULL)
                {
                    cout << "Memory allocation failed for size " << sz << "\n";
                    continue;
                }

                double time = measureSort(arr, sz, variant);

                strncpy(InfoTab[row].nameSort, sortNames[variant - 1], sizeof(InfoTab[row].nameSort) - 1);
                InfoTab[row].nameSort[sizeof(InfoTab[row].nameSort) - 1] = '\0';
                InfoTab[row].type = types[t];
                InfoTab[row].size = sz;
                InfoTab[row].time = time;

                free(arr);
                row++;
            }
        }
    }

    // Инициализируем индексы порядком 0..row-1
    for (int i = 0; i < row; i++)
        oderIX[i] = i;

    return row;
}

int main()
{
    srand((unsigned)time(NULL));

    int recordsCount = 0;
    int choice = 0;

    cout << "=== Laboratory work: Sorting algorithms & Info Table ===\n";

    while (true)
    {
        cout << "\nMenu:\n";
        cout << "  1 - Run benchmarks and fill info table\n";
        cout << "  2 - Show info table (original order)\n";
        cout << "  3 - Sort info table by field and show\n";
        cout << "  0 - Exit\n";
        cout << "Your choice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input! Try again.\n";
            continue;
        }

        if (choice == 0)
        {
            cout << "Goodbye!\n";
            break;
        }
        else if (choice == 1)
        {
            recordsCount = fillInfoTable();
            cout << "Done. Records added: " << recordsCount << "\n";
        }
        else if (choice == 2)
        {
            if (recordsCount == 0)
            {
                cout << "Table is empty. Run benchmarks first (menu item 1).\n";
            }
            else
            {
                PrintInfoTable(InfoTab, oderIX, recordsCount);
            }
        }
        else if (choice == 3)
        {
            if (recordsCount == 0)
            {
                cout << "Table is empty. Run benchmarks first (menu item 1).\n";
                continue;
            }

            int field = 0;
            cout << "Choose sort field:\n";
            cout << "  1 - Sort name\n";
            cout << "  2 - Array type\n";
            cout << "  3 - Array size\n";
            cout << "  4 - Execution time\n";
            cout << "Field: ";
            cin >> field;

            if (field < 1 || field > 4)
            {
                cout << "Incorrect field number!\n";
                continue;
            }

            SortInfoTab(InfoTab, oderIX, recordsCount, field);
            cout << "Info table sorted by field " << field << ":\n";
            PrintInfoTable(InfoTab, oderIX, recordsCount);
        }
        else
        {
            cout << "Unknown menu item!\n";
        }
    }

    return 0;
}