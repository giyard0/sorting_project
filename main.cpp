#include <stdio.h>    
#include <stdlib.h>    
#include <string.h>   
#include <time.h>      
#include <windows.h>   
#include "sorts.h"     


typedef enum TypeOderData
{
    ODERUP,   // по возрастанию (0)
    ODERDOWN, // по убыванию (1)
    RANDOM    // случайный (2)
} TypeOderData;


typedef struct DataSort
{
    char nameSort[100]; // название сортировки
    TypeOderData type;  // тип исходного массива
    int size;           // размер массива
    double time;        // время работы сортировки
} DataSort;

// Глобальная таблица на 100 строк и массив индексов 
DataSort InfoTab[100];
int oderIX[100] = {0};//массив индексов 
//заполнение массива нулями 

// перевожу enum в строку для печати
const char* getTypeName(TypeOderData type)
{
    switch (type) // смотрю, какое значение enum пришло
    {
        case ODERUP:   return "Ordered up";   // по возрастанию
        case ODERDOWN: return "Ordered down"; // по убыванию
        case RANDOM:   return "Random";       // случайный
        default:       return "Unknown";      // на всякий случай
    }
}
// tab указатель на таблицу InfoTab
// masIX массив индексов, который переставляем
// size количество строк в таблице
// field номер поля для сортировки (1..4)
// Косвенная сортировка таблицы по выбранному полю.
void SortInfoTab(DataSort *tab, int *masIX, int size, int field)
{
    int i, j; // счётчики циклов
    for (i = 0; i < size; i++) // внешний цикл прохода сортировки
    {
        for (j = 0; j < size - 1; j++) // внутренний цикл  сравнение соседних пар (как в шаблоне)
        {
            int menyat = 0; // флаг: нужно ли менять пару индексов

            switch (field) // выбираю поле, по которому сравниваю
            {
                case 1: // название строка, сравниваю через strcmp
                    if (strcmp(tab[masIX[j]].nameSort,//string compare вернет 1 , если первая >2 строки
                        //следовательно условие будет истинно 
                               tab[masIX[j + 1]].nameSort) > 0)
                        menyat = 1; // первая строка больше второй значит нужен обмен
                    break;

                case 2: // тип массива  enum сравнивается как число
                    if (tab[masIX[j]].type > tab[masIX[j + 1]].type)
                        menyat = 1;
                    break;

                case 3: // размер массива int
                    if (tab[masIX[j]].size > tab[masIX[j + 1]].size)
                        menyat = 1;
                    break;

                case 4: // время работы double
                    if (tab[masIX[j]].time > tab[masIX[j + 1]].time)
                        menyat = 1;
                    break;

                default: // некорректное поле ничего не меняю
                    break;
            }

            if (menyat) // если нужно меняю местами только индексы
            {
                int tmp = masIX[j];        // запоминаю один индекс
                masIX[j] = masIX[j + 1];   // сдвигаю второй на место первого
                masIX[j + 1] = tmp;        // ставлю сохранённый на место второго
            }
        }
    }
}

// Моя функция: печать таблицы через printf
// tab — таблица InfoTab
// ind — массив индексов (какой строкой печатать следующей)
// kol — количество строк для печати
void pechatTabl(DataSort *tab, int *ind, int kol)
{
    int i; // счётчик строк

    // Верхняя рамка и заголовок таблицы
    printf("\n+-------------------------------------------------------------------------+\n");
    printf("|  N  | %s | %s | %s | %s |\n",
           "Sorting algorithm", "Array type", "Size", "Time (sec)");
    printf("+-------------------------------------------------------------------------+\n");

    for (i = 0; i < kol; i++) // прохожу по всем строкам таблицы
    {
        // беру строку по индексу из массива ind (косвенная сортировка)
        const DataSort *stroka = &tab[ind[i]];

        // печатаю одну строку 
        printf("%d %s %s %d %f\n",
               i + 1,
               stroka->nameSort,
               getTypeName(stroka->type),
               stroka->size,
               stroka->time);
    }

    // Нижняя рамка
    printf("+-------------------------------------------------------------------------+\n");
}

// запуск сортировки и замер времени через QueryPerformanceCounter.
// QueryPerformanceCounter даёт тики с точностью ~100 нс 
// в отличие от GetTickCount64 (шаг ~15 мс), нулей на маленьких массивах не будет.
double zamerVremeni(int *mas, int N, int variant)
{
    LARGE_INTEGER freq, start, end;//тип для 64-битного значения тиков

    QueryPerformanceFrequency(&freq); // сколько тиков в секунду (обычно 10 000 000)
    QueryPerformanceCounter(&start);  // тики до сортировки

    switch (variant) // вызываю нужную сортировку по номеру
    {
        case 1: sort_1_2_2(mas, N); break;
        case 2: sort_1_3_2(mas, N); break;
        case 3: sort_1_4(mas, N);   break;
        case 4: sort_1_5(mas, N);   break;
    }

    QueryPerformanceCounter(&end); // тики после сортировки

    // (end - start) — сколько тиков прошло; делим на частоту → секунды
    //вещ деление привидением к типу double,freq.quadpart-частота тиков 
    //делим кол-во тиков на тиков в секунду
    //end показание счетчика после сортировки
    //start-показание счетчика до сортировки
    return (double)(end.QuadPart - start.QuadPart) / (double)freq.QuadPart;
}

//  заполняю таблицу 4 сортировки × 3 типа × 3 размера = 36 строк
int zapolnitTabl(void)
{
    const char* imenaSort[4] = { // названия сортировок для столбца nameSort
        "1.2 Simple sort",
        "1.3 Exchange sort",
        "1.4 Insertion sort",
        "1.5 Selection sort"
    };

    int razmery[] = {100, 500, 1000}; // размеры массивов
    int kolRazm = 3;                  // сколько размеров

    TypeOderData tipy[] = { ODERUP, ODERDOWN, RANDOM };// типы массивов которые перебир в тестах
    int kolTip = 3;// сколько (элементов в tipy) 

    int minVal = -500;// нижняя граница диапазона значений
    int maxVal = 500;// верхняя граница диапазона значений

    int nomer = 0;//счётчик заполненных строк
    int variant, t, s;//счётчики циклов
//внешний сортировки , средний типы , внеутренний размеры(он самиый быстрый)
    for (variant = 1; variant <= 4; variant++)// перебираю 4 сортировки
    {
        for (t = 0; t < kolTip; t++)// перебираю 3 типа массива
        {
            for (s = 0; s < kolRazm; s++)// перебираю 3 размера
            {
                int N = razmery[s];// текущий размер(100,500 или 1000)
                int *mas;// указатель на будущий массив
                double vremya;// время работы сортировки

                if (nomer >= 100) return nomer;// защита от выхода за границу таблицы если добавить больше 100 тестов

                //В шаблоне enum начинается с 0, а CreateDArray ждёт 1/2/3,
                //поэтому добавляю +1
                //выделяет память через malloc
                //заполн массив в соотв с типом
                //возв указатель на массив
                mas = CreateDArray(N, minVal, maxVal, (int)tipy[t] + 1);//tipy-тип заполнения
                if (mas == NULL)//если память не выделилась
                {
                    printf("Memory allocation failed for size %d\n", N);
                    continue;//пропускаю этот тест
                }

                vremya = zamerVremeni(mas, N, variant);// замеряю время
//InfoTab[nomer].nameSort поле текущ строки
//imenaSort[variant - 1] назв сортировки, -1 т.к нум от 0 до 3 и инд не совпадают на единиц
//выполн на кажд итерации и запис результ очередн теста в строку таблицы
//strncpy копир посимвольн , через = нельзя,namesort массив а не переменн
                // Копирую название сортировки
                strncpy(InfoTab[nomer].nameSort,
                        imenaSort[variant - 1],
                        sizeof(InfoTab[nomer].nameSort) - 1);//копир строк var-1 в мас infotabnomer
                InfoTab[nomer].nameSort[sizeof(InfoTab[nomer].nameSort) - 1] = '\0';
//0 гаранитр что строка заверш внуктри границ масс и не будет чит за предел масс

                InfoTab[nomer].type = tipy[t];   // тип массива
                InfoTab[nomer].size = N;         // размер
                InfoTab[nomer].time = vremya;    // время

                free(mas); // освобождаю память после теста
                nomer++;   // перехожу к следующей строке
            }
        }
    }

    for (int i = 0; i < nomer; i++) // заполняю индексы по порядку 0..nomer-1
        oderIX[i] = i;

    return nomer; // возвращаю, сколько строк заполнено
}

int main(void)
{
    int kolZap = 0; // сколько строк уже есть в таблице
    int vybor = 0;  // выбор пункта меню

    srand((unsigned)time(NULL)); // инициализирую генератор случайных чисел

    printf(" Laboratory work: Sorting algorithms and info table \n");

    while (1) // бесконечный цикл меню
    {
        // печатаю меню
        printf("\nMenu:\n");
        printf("  1 - Run benchmarks and fill info table\n");
        printf("  2 - Show info table (original order)\n");
        printf("  3 - Sort info table by field and show\n");
        printf("  0 - Exit\n");
        printf("Your choice: ");

        // читаю выбор; если ввели не число  очищаю буфер и прошу заново
        if (scanf("%d", &vybor) != 1)
        {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) { } // выкидываю мусор
//усл истин пока прочит симв не явл перевод строки  и  симв не eof (конец ввода)
//пуст скобки чтобы прочит и выбросить тело цикла из буфера
            printf("Invalid input! Try again.\n");//после очистки буфера печат польз ошибку
            continue;
        }

        if (vybor == 0) // выход
        {
            printf("Goodbye!\n");
            break;
        }
        else if (vybor == 1) // заполнить таблицу
        {
            kolZap = zapolnitTabl();
            printf("Records added: %d\n", kolZap);
        }
        else if (vybor == 2) // показать таблицу как есть
        {
            if (kolZap == 0) // если ещё не заполняли
                printf("Table is empty. Run benchmarks first (menu item 1).\n");
            else
                pechatTabl(InfoTab, oderIX, kolZap); // печатаю
        }
        else if (vybor == 3) // отсортировать по полю и показать
        {
            int pole = 0; // номер поля для сортировки

            if (kolZap == 0) // таблица пустая значит сортировать нечего
            {
                printf("Table is empty. Run benchmarks first (menu item 1).\n");
                continue;
            }

            // спрашиваю поле
            printf("Choose sort field:\n");
            printf("  1 - Sort name\n");
            printf("  2 - Array type\n");
            printf("  3 - Array size\n");
            printf("  4 - Execution time\n");
            printf("Field: ");

            if (scanf("%d", &pole) != 1) // если не число
            {
                int c;
                while ((c = getchar()) != '\n' && c != EOF) { }
//усл истин пока прочит симв не явл перевод строки  и  симв не eof (конец ввода)
//пуст скобки чтобы прочит и выбросить тело цикла из буфера
                printf("Invalid input!\n");
                continue;
            }

            if (pole < 1 || pole > 4) // проверяю диапазон
            {
                printf("Incorrect field number!\n");
                continue;
            }

            SortInfoTab(InfoTab, oderIX, kolZap, pole); // сортирую индексы
            printf("Info table sorted by field %d:\n", pole);
            pechatTabl(InfoTab, oderIX, kolZap); // печатаю результат
        }
        else // неизвестный пункт меню
        {
            printf("Unknown menu item!\n");
        }
    }

    return 0; // успешное завершение
}

//ТЕСТЫ
//1)ПУСТАЯ ТАБЛИЦА 
//Your choice: 2
//Table is empty. Run benchmarks first (menu item 1).

// 2)ЗАПОЛНЕНИЕ ТАБЛ
// Your choice: 1
// Records added: 36

//3)ВЫВОД ТАБЛ В ИСХОДНОМ ПОРЯДКЕ
// Your choice: 2
//ВЫВОД ТАБЛИЦЫ

//4)ПО НАЗВАНИЮ СОРТИРОВКИ
//ВВОД 3 ЗАТЕМ 1
//ВЫВОД СТРОК ПО АЛФАВИТУ

//4.2 ПО ТИПУ МАССИВА 
//ВВОД 3 ЗАТЕМ 2
//ВЫВОД СТРОК ПО ТИПУ МАССИВА

//4.3 ПО РАЗМЕРУ
//ВВОД 3 ЗАТЕМ 3 
//ВЫВОД СТРОК ПО РАЗМЕРУ

//4.4 ПО ВРЕМЕНИ 
//ВВОД 3 ЗАТЕМ 4 
//ВЫВОД ВРЕМЕНИ ПО ВОЗРАСТАНИЮ

//5 ТЕСТ КОСВЕННОЙ СОРТИРОВКИ
//ВВОД СНАЧАЛА 3-4 ПО РАЗМЕРУ , ПОТОМ 3-3
//ВЫВОД ТАБЛИЦА КОРРЕКТНО ОТСОРТИР ПО РАЗМЕРУ , ДАННЫЕ НЕ УТЕРЯНЫ

//6 ТЕСТ НЕКОРРЕКТН ВВОДА 
// Your choice: ABC 
// Invalid input! Try again.

//ТЕСТ НЕКОРРЕКТ ВВОДА ЧИСЛА
// Your choice: 4 
// Unknown menu item!

//ТЕСТ НЕКОРРЕКТ ВВОДА ЧИСЛА ОТРИЦ
// Your choice: -1
// Unknown menu item!

//ТЕСТ НЕКОРРЕКТ ВВОДА ПОЛЯ СОРТИРОВКИ
//ВВОД 3 ЗАТЕМ ABC 
//Invalid input!

//7.2 ВНЕ ДИАПАЗОНА
//ВВОД 3 ПОТОМ 5
//Incorrect field number!

//ТЕСТ ВЫХОДА 0
// Your choice: 0
// Goodbye!

