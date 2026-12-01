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