#include <stdio.h> 
#include <stdlib.h> 
#include <time.h> 
#include "sorts.h" // Подключаем заголовочный файл, где написаны названия функций

int main(){ 
    int N, i, variant, arrayType, minVal, maxVal;

    //1. пользователь вводит размер массива
    printf("Enter array size: ");
    if (scanf ("%d", &N ) !=1 || N<=0){
        printf("size must be a int type and >0\n");
        return 0;
    }

    //2. пользователь выбирает тип массива
    printf("Choose array type:\n");
    printf("  1 - ordered\n");
    printf("  2 - unordered (reverse ordered)\n");
    printf("  3 - randomly ordered\n");
    printf("Your choice: ");
    if (scanf ("%d", &arrayType ) !=1 || arrayType <1 || arrayType >3 ){
        printf("Need input corect value for array type!\n");
        return 0;
    }

    //3. пользователь вводит диапазон чисел
    printf("Enter number range (from and to): ");
    if ( scanf("%d %d", &minVal, &maxVal) !=2){
        printf("number range must be int type !\n");
        return 0;
    }
      if (minVal>maxVal){
        printf("minVal must be smaller than maxVal\n");
        return 0;
    }

    //4. пользователь выбирает метод сортировки
    printf("Choose sorting method:\n");
    printf("  1 - 1.2 Simple sorting algorithm\n");
    printf("  2 - 1.3 Exchange sort algorithm\n");
    printf("  3 - 1.4 Insertion sort algorithm\n");
    printf("  4 - 1.5 Selection sort algorithm\n");
    printf("Your choice: ");
    if (scanf ("%d", &variant ) !=1){
        printf("Need input corect value for method!\n");
        return 0;
    }

    //выделяю память под N элементов
    int *mas = (int*)malloc(N * sizeof(int));
    if (mas==NULL){//если память не выделилась 
        printf("Memory failed(too big array),try input smaller size!\n");//вывод ошибки
        return 1;
    }

    //заполняю массив в зависимости от выбранного типа
    srand(time(NULL));// инициализация генератора псевдослучайных чисел 
    switch (arrayType){
        case 1://упорядоченный: minVal, minVal+1, minVal+2, ...
            for (i = 0; i < N; i++) 
                mas[i] = minVal + i;
            break;
      case 2: { //неупорядоченный (обратный порядок): maxVal, maxVal-1, maxVal-2, ...
            
        // Считаю, сколько всего уникальных чисел помещается в заданный диапазон.
        // Например, если диапазон от 10 до 20, то всего чисел 11 (20 - 10 + 1).
        int range_size = maxVal - minVal + 1; 
            
        for (i = 0; i < N; i++) {
                // Беру максимальное значение и вычитаю инд
                // Оператор %  нужен для защиты от выхода за границы
                // если элементов в массиве больше, чем чисел в диапазоне, 
                // индекс зациклится и не станет отриц а числа пойдут по второму кругу
                mas[i] = maxVal - (i % range_size);
            }
            break;
        }
        case 3://рандомно упорядоченный: случайные числа из [minVal..maxVal]
            for (i = 0; i < N; i++) 
                mas[i] = minVal + rand() % (maxVal - minVal + 1);
            break;
        default:
            printf("Invalid array type - using random.\n");
            for (i = 0; i < N; i++) 
                mas[i] = minVal + rand() % (maxVal - minVal + 1);
    }

    printf("Source array:      ");
    for (i = 0; i < N; i++) 
        printf("%d ", mas[i]); 
    printf("\n");

    //5. вызываю выбранную сортировку
    switch (variant){
        case 1: sort_1_2_2(mas, N); break;
        case 2: sort_1_3_2(mas, N); break;
        case 3: sort_1_4(mas, N);   break;
        case 4: sort_1_5(mas, N);   break;
        default:
            printf("Invalid choice - sorting skipped.\n");
            free(mas);
            return 1;
    }

    printf("Sorted array:      ");
    for (i = 0; i < N; i++) 
        printf("%d ", mas[i]); 
    printf("\n");

    free(mas);//освобождаю память
    return 0; 
}