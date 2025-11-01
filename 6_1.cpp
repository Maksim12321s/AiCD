// Дано множество целых чисел из [0..10^9] размера n. 
// Используя алгоритм поиска k-ой порядковой статистики, требуется найти следующие параметры множества:
// 10%  перцентиль
// медиана
// 90%  перцентиль

// Требования: к дополнительной памяти: O(n). 
// Среднее время работы: O(n)
// Должна быть отдельно выделенная функция partition. 
// Рекурсия запрещена. 
// Решение должно поддерживать передачу функции сравнения снаружи.


// Функцию Partition следует реализовывать методом прохода двумя итераторами в одном направлении. Описание для случая прохода от начала массива к концу:
// Выбирается опорный элемент. Опорный элемент меняется с последним элементом массива.
// Во время работы Partition в начале массива содержатся элементы, не бОльшие опорного. Затем располагаются элементы, строго бОльшие опорного. В конце массива лежат нерассмотренные элементы. Последним элементом лежит опорный.
// Итератор (индекс) i указывает на начало группы элементов, строго бОльших опорного.
// Итератор j больше i, итератор j указывает на первый нерассмотренный элемент.
// Шаг алгоритма. Рассматривается элемент, на который указывает j. Если он больше опорного, то сдвигаем j.
// Если он не больше опорного, то меняем a[i] и a[j] местами, сдвигаем i и сдвигаем j.
// В конце работы алгоритма меняем опорный и элемент, на который указывает итератор i.


// 6_2. Реализуйте стратегию выбора опорного элемента “медиана трёх”. Функцию Partition реализуйте методом прохода двумя итераторами от конца массива к началу.

#include <iostream>

using namespace std;

template <typename T>
struct IsLessDefault{
    bool operator()(const T& obj1, const T& obj2){
        return obj1 < obj2;
    }
};
template <typename T, typename Isless = IsLessDefault<T>>
void median(T *arr,int left, int right,Isless islesscmp = Isless()){
    int mid = (left + right) / 2;
    if(islesscmp(arr[mid],arr[left])){
        swap(arr[left], arr[mid]);
    }
    if(islesscmp(arr[right],arr[left])){
        swap(arr[left], arr[right]);
    }
    if(islesscmp(arr[right],arr[mid])){
        swap(arr[mid], arr[right]);
    }
    swap(arr[left], arr[mid]);
}
template <typename T, typename Isless = IsLessDefault<T>>
int partition(T* arr, int left, int right, Isless islesscmp = Isless()){
    median(arr,left, right,islesscmp);
    int p = left;
    int i,j;
    i = j = right;
    for(int k = left + 1; k <= right;k++){
        if(islesscmp(arr[p],arr[i])){
            swap(arr[i],arr[j]);
            j--;
        }
        i--;
    }

    swap(arr[p],arr[j]);
    return j;

}

template <typename T,typename IsLess = IsLessDefault<T>>
int QuickSelect(T* arr, int n, int k, IsLess islesscmp = IsLess()){
    int left = 0;
    int right = n-1;
    int pivot = 0;
    while(left <= right){
        pivot = partition(arr, left, right, islesscmp);
        if(pivot == k){
            return arr[pivot];
        }else if(pivot > k){
            right = pivot - 1;
        }else{
            left = pivot + 1;
        }
    }
    //when k is correct this code never exec 
    return -1;
}


int main(){
    int n = 0;
    cin >> n;
    int * arr = new int[n];
    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }
    cout << QuickSelect(arr,n, (n) / 10) << endl;

    cout << QuickSelect(arr,n, (n) / 2) << endl;

    cout << QuickSelect(arr,n, (n) * 9 / 10) << endl;
    delete []arr;
    return 0;
}

