// 4.1 Слияние массивов.
// Напишите программу, которая использует кучу для слияния K отсортированных массивов суммарной длиной N.
// Требования: время работы O(N * logK). Ограничение на размер кучи O(K)..
// Формат входных данных: Сначала вводится количество массивов K. Затем по очереди размер каждого массива и элементы массива. Каждый массив упорядочен по возрастанию.
// Формат выходных данных: Итоговый отсортированный массив.



#include <iostream>
#include <assert.h>
#include <climits>
template <typename T>
class Array{
    size_t ArraySize;
    size_t size;
    T* arr;
    void Expand();
public:
    Array(const Array<T>&);
    Array<T>& operator=(const Array<T>&);
    Array();
    void pushback(const T& obj);
    int Size() const;
    T pop();
    T& operator[](int i);
    bool IsEmpty() const;
    int iterator;
    ~Array();
};

template <typename T>
class Heap{
    Array<T>* array;
    void siftUp(int index);
    void siftDown(int index);
    
public:
    Heap();
    void Insert(T element);
    T ExtractMin();
    void buildHeap();
};

void Solution(int* arr,int n, Array<Array<int>> Arrayarr){
    Heap<int> heap;
    for(int i = 0; i < Arrayarr.Size(); i++){
        heap.Insert((Arrayarr[i])[Arrayarr[i].iterator]);
        Arrayarr[i].iterator++;
    }
    heap.buildHeap();
    arr[0] = heap.ExtractMin();
    int i = 1;
    while(i < n){
        int min = INT_MAX;
        Array<int>* minArr = &Arrayarr[0];
        for(int j = 0; j < Arrayarr.Size(); j++){
            if(Arrayarr[j].iterator < Arrayarr[j].Size()){
                int data = Arrayarr[j][Arrayarr[j].iterator];
                if(min > data){
                    min = data;
                    minArr = &Arrayarr[j];
                }
            }
        }
        heap.Insert(min);
        minArr->iterator++;
        arr[i++] = heap.ExtractMin();
    }
}
int main(){
    int k = 0;
    std::cin >> k;
    Array<Array<int>> arr;
    int n = 0;
    int FinalArraySize = 0;
    int data = 0;
    for(int i = 0; i < k; i++){
        Array<int> array;
        std::cin >> n;
        FinalArraySize+= n;
        for(int i = 0; i < n; i++){
            std::cin >> data;
            array.pushback(data);
        }
        arr.pushback(array);
    }
    int * Finalarray = new int[FinalArraySize];
    Solution(Finalarray, FinalArraySize,arr);
    for(int i = 0; i < FinalArraySize; i++){
        std::cout << Finalarray[i] << ' ';
    }
    return 0;
}

template <typename T>
Array<T>& Array<T>::operator=(const Array<T>& other){
    if(this != &other){
        delete arr;
        ArraySize = other.ArraySize;
        size = other.size;
        arr = new T[ArraySize];
        for(size_t i = 0; i < size; i++){
            arr[i] = other.arr[i];
        }
    }
    return *this;
}
//Array
template <typename T>
bool Array<T>::IsEmpty() const{
    return size == 0;
}
template <typename T>
T Array<T>::pop(){
    if(size <= 0) return 0;
    size--;
    return arr[size];
}
template <typename T>
int Array<T>::Size() const{
    return size;
}
template <typename T>
T& Array<T>::operator[](int i){
    if(i >= 0 && i < size){
        return arr[i];
    }
    return arr[i];
}
template <typename T>
Array<T>::Array(){
    arr = new T[2];
    ArraySize = 2;
    size = 0;
    iterator = 0;
}

template <typename T>
Array<T>::~Array(){
    delete []arr;
}
template <typename T>
void Array<T>::pushback(const T& obj){
    if(size == 0){
        arr[size++] = obj;
    }else{
        if (size == ArraySize){
            Expand();
        }
        arr[size++] = obj;
    }
}
template <typename T>
void Array<T>::Expand(){
    T* newArr = new T[ArraySize*2];
    for(int i = 0; i < size; i++){
        newArr[i] = arr[i];
    }
    delete []arr;
    arr = newArr;
    ArraySize*=2;
}

template <typename T>
Array<T>::Array(const Array<T>& other){
    assert(other.arr != nullptr);
    ArraySize = other.ArraySize;
    size = other.size;
    arr = new T[ArraySize];
    for(size_t i = 0; i < size; i++){
        arr[i] = other.arr[i];
    }
}

//Heap
template <typename T>
Heap<T>::Heap(){
    array = new Array<T>;
}
template <typename T>
void Heap<T>::buildHeap(){
    for(int i = array->Size() / 2 -1;i>= 0; --i){
        siftDown(i);
    }
}
template <typename T>
void Heap<T>::Insert(T element){
    array->pushback(element);
    siftUp(array->Size()-1);
}
template <typename T>
void Heap<T>::siftUp(int index){
    while(index > 0){
        int parent = (index - 1)/2;
        if((*array)[index] >= (*array)[parent]) return;
        std::swap((*array)[index],(*array)[parent]);
        index = parent;
    }
}

template <typename T>
void Heap<T>::siftDown(int index){
    int left = 2*index + 1;
    int right = 2*index + 2;
    int largest = index;

    if(left < array->Size() && (*array)[left] < (*array)[largest]){
        largest = left;
    }
    if(right < array->Size() && (*array)[right] < (*array)[largest]){
        largest = right;
    }
    if(largest != index){
        std::swap((*array)[index],(*array)[largest]);
        siftDown(largest);
    }
}
template <typename T>
T Heap<T>::ExtractMin(){
    T result = (*array)[0];
    (*array)[0] = array->pop();
    if(!array->IsEmpty()){
        siftDown(0);
    }
    return result;
}
