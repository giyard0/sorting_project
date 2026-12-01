#include <stdio.h> 
#include <stdlib.h> 
#include <time.h> 
#include "sorts.h"

#include <stdio.h> 
#include <stdlib.h> 
#include <time.h> 

// 1_2_2 
void sort_1_2_2(int mas[], int N){
    int i, masi;
    for (i = 0; i < N - 1; i++){
        if (mas[i] > mas[i + 1]){
            masi = mas[i];
            mas[i] = mas[i + 1];
            mas[i + 1] = masi;
            i =-1;
            
        } //-1 т.к после цикла к i прибавится 1 
    }
}

// 1_3_2 
void sort_1_3_2(int mas[], int N){
    int  i, mask,k;
    for (i=0;i < N-1; i++){
        for (k = i + 1 ; k != 0 ; k--){//след элем с индекс k=i+1 который не упорядоч,потом идем назад сравнивая с (k-1)
            if (mas[k]<mas[k-1]){//если элемент < предыдущего
                mask=mas[k];//меняются местами
                mas[k]=mas[k-1];
                mas[k-1]=mask;
            }
        }
    }
}

// 1_4 
void sort_1_4(int mas[], int N){
    int i, mask, j;
    for (i = 0; i < N - 1; i++){//иду по мас считаю что mas[0..i]уже упоряд,на кажд шаге доб mas[i+1]
        mask = mas[i + 1];//запоминаю элем ,чтобы не потерять т.к mas[i+1]перезапишу 
        for (j = i + 1; j > 0 && mas[j-1] > mask; j--){//с i+1 свдиг влево, j>0,чтобы не выйти за границ,
        //mas[j-1]>mask пока слев элем больше моего-его сдвинуть вправо
            mas[j] = mas[j-1];//сдвигаем вправо, освобождая место
        }
        mas[j] = mask; //ставим на освободившееся место
    }
}

// 1_5
void sort_1_5(int mas[], int N){
    int i, j, maxIndex, tmp;
    for (i = N - 1; i > 0; i--){//я иду с конца массива к началу; на каждом шаге область поиска  mas[0..i]
        maxIndex = 0;
        for (j = 1; j <= i; j++){
            if (mas[j] > mas[maxIndex])//если встретил элемент больше моего максиума
                maxIndex = j;//запоминаю его индекс теперь максимум это он
        }
        //нашёл максимум и  меняю его местами с последним элементом области (mas[i])
        tmp = mas[i];
        mas[i] = mas[maxIndex];
        mas[maxIndex] = tmp;
    }
}

int main(){ 
    int N, i, variant, arrayType, minVal, maxVal;

    //1. пользователь вводит размер массива
    printf("Enter array size: ");
    scanf("%d", &N);

    //2. пользователь выбирает тип массива
    printf("Choose array type:\n");
    printf("  1 - ordered\n");
    printf("  2 - unordered (reverse ordered)\n");
    printf("  3 - randomly ordered\n");
    printf("Your choice: ");
    scanf("%d", &arrayType);

    //3. пользователь вводит диапазон чисел
    printf("Enter number range (from and to): ");
    scanf("%d %d", &minVal, &maxVal);

    //4. пользователь выбирает метод сортировки
    printf("Choose sorting method:\n");
    printf("  1 - 1.2 Simple sorting algorithm\n");
    printf("  2 - 1.3 Exchange sort algorithm\n");
    printf("  3 - 1.4 Insertion sort algorithm\n");
    printf("  4 - 1.5 Selection sort algorithm\n");
    printf("Your choice: ");
    scanf("%d", &variant);

    //выделяю память под N элементов
    int *mas = (int*)malloc(N * sizeof(int));

    //заполняю массив в зависимости от выбранного типа
    srand(time(NULL));// инициализация генератора псевдослучайных чисел 
    switch (arrayType){
        case 1://упорядоченный: minVal, minVal+1, minVal+2, ...
            for (i = 0; i < N; i++) 
                mas[i] = minVal + i;
            break;
        case 2://неупорядоченный: maxVal, maxVal-1, maxVal-2, ...
            for (i = 0; i < N; i++) 
                mas[i] = maxVal - i;
            break;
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