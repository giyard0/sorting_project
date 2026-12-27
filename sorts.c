#include "sorts.h"
#include <stdlib.h>
#include <stddef.h>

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
//создание динамического массива 
int* CreateDArray(int sizeArray, int rangeA, int rangeB, int typeArray) {
    if (sizeArray <= 0 || rangeA > rangeB) {
        return NULL;
    }
//выделяем память под sizearray элем типа int 
//sizet-приведение к беззнак типу , чтоб при больш sizearray не ьылоо переполн при умнож
//malloc возв null если память не выделилас 
    int* arr = (int*)malloc((size_t)sizeArray * sizeof(int));
    if (arr == NULL) {
        return NULL;
    }
//сколько уник чисел в диапазоне 
    int rangeSize = rangeB - rangeA + 1;
//елси рендж очень большой , то он мб переполн и стать отриц , ставим 1 чтоб не делить га 0
//и не брать отриц модуль
    if (rangeSize <= 0) rangeSize = 1; // защита от переполнения
//i%rangesize нужен чтобы зацикл счетч когда элем в мас>чем  чисел в диап
//без % мы бы вышл за границ диап и получ числа которых быть не должно 
    switch (typeArray) {
        case 1: // упорядоченный по возрастанию
            for (int i = 0; i < sizeArray; i++) {
                arr[i] = rangeA + (i % rangeSize);
            }
            break;

        case 2: // упорядоченный по убыванию (обратный порядок)
            for (int i = 0; i < sizeArray; i++) {
                arr[i] = rangeB - (i % rangeSize);
            }
            break;

        case 3: // случайный
        default:
            for (int i = 0; i < sizeArray; i++) {
                arr[i] = rangeA + rand() % rangeSize;
            }
            break;
    }

    return arr;
}