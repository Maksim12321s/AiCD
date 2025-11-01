// 5_3. Закраска прямой 1.
// На числовой прямой окрасили N отрезков. Известны координаты левого и правого концов каждого отрезка (Li и Ri). Найти длину окрашенной части числовой прямой.


#include <iostream>
#include <assert.h>
struct Section{
    int X;
    int delta;
    Section(int l, int r):X(l),delta(r){};
    Section():Section(0,0){};
};
template <typename T>
class Queue{
    private:
        T* array;
        size_t arraySize;
        size_t queueSize;
        int head;
        int tail;
    public:
        Queue(const Queue&) = delete;
        Queue& operator=(const Queue&) = delete;
        Queue();
        ~Queue();
        T pop_front();
        T headq();
        void push_back(T data);
        bool IsEmpty() const;
};

template <typename T>
struct IsLessDefault{
bool operator()(const T& l, const T& r){
    return l < r;
}
};
struct IslessCmp{
bool operator()(const Section& a, const Section& b){
    if(a.X == b.X){
        return a.delta > b.delta;
    }
    return (a.X < b.X);
}
};
template <typename T, typename IsLessCMP = IsLessDefault<T>>
void MergeSort(int left, int right, T *arr,IsLessCMP isLess = IsLessCMP()){
    if(left < right){
        int middle = (left + right)/2;
        MergeSort(left,middle,arr, isLess);
        MergeSort(middle + 1, right, arr, isLess);
        merge(left,middle,right,arr,isLess);
    }
}
template <typename T,typename IsLessCMP = IsLessDefault<T>>
void merge(int left, int middle, int right, T *arr,IsLessCMP isLess = IsLessCMP()){
    int i = left;
    int j = middle + 1;
    Queue<T> queue1;
    Queue<T> queue2;
    while(i <= middle){
        queue1.push_back(arr[i]);
        i++;
    }
    while(j <= right){
        queue2.push_back(arr[j]);
        j++;
    }
    int ind = left;
    while(!queue1.IsEmpty() && !queue2.IsEmpty()){
        if(isLess(queue1.headq(), queue2.headq())){
            arr[ind++] = queue1.pop_front();
        }else{
            arr[ind++] = queue2.pop_front();
        }
    }
    while(!queue1.IsEmpty()){
        arr[ind++] = queue1.pop_front();
    }
    while(!queue2.IsEmpty()){
        arr[ind++] = queue2.pop_front();
    }   
}

int Solution(Section * arr, int n){
    int balance = 0;
    int maxLen = 0;
    int left = 0;
    int len = 0;
    for(int i = 0; i < n; i++){
        if(arr[i].delta == 1 && balance == 0){
            left = arr[i].X;
        }
        balance += arr[i].delta;
        if(balance == 0){
            len = arr[i].X - left;
            maxLen += len;
        }
        
    }
    return maxLen;
}
int main(){
    int n = 0;
    std::cin >> n;
    n*=2;
    int Maxlen = 0;
    Section *arr = new Section[n];
    int border = 0;
    for(int i = 0 ; i < n; i++){
        std::cin >> border;
        arr[i] = Section(border,(i%2 == 0?1:-1));
    }
    auto f = [](const Section& a, const Section& b){
        return  a.X < b.X;
    };
    IslessCmp isless;
    MergeSort(0,n-1,arr, isless);
    // for(int i = 0; i < n; i++){
    //     std::cout << arr[i].X  << ' ' << arr[i].delta << std::endl;
    // }
    std::cout << Solution(arr,n) << std::endl;
    delete []arr;
    return 0;
}

template <typename T>
Queue<T>::Queue(){
    queueSize = 0;
    arraySize = 2;
    array = new T[2];
    head = tail = 0;
}
template <typename T>
Queue<T>::~Queue(){
    delete []array;
}
template <typename T>
T Queue<T>::pop_front(){
    assert(queueSize > 0);
    int res = head;
    if(queueSize > 1){
        head = (head + 1) % arraySize;
    }
    --queueSize;
    return array[res];
}
template <typename T>
void Queue<T>::push_back(T data){
    if(queueSize == arraySize){
        T* newArray = new T[arraySize*2];
        int curr = head;
        int j = 0;
        while(curr != tail){
            newArray[j] = array[curr];
            ++j;
            curr = (curr + 1) % arraySize;
        }
        newArray[arraySize - 1] = array[tail];
        delete []array;
        array = newArray;
        head = 0;
        tail = arraySize - 1;
        arraySize *= 2;
    }
    if(queueSize == 0){
        array[tail] = data;
    }else{
        tail = (tail + 1) % arraySize;
        array[tail] = data;
    }
    ++queueSize;
    
}
template <typename T>
bool Queue<T>::IsEmpty() const{
    return queueSize == 0;
}
template <typename T>
T Queue<T>::headq() {
    return array[head];
}