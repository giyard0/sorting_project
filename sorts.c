#include "sorts.h"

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