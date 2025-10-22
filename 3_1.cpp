#include <iostream>
#include <assert.h>

class Queue{
private:
    int* array;
    size_t arraySize;
    size_t queueSize;
    int head;
    int tail;
public:
    Queue();
    ~Queue();
    int pop_front();
    void push_back(int data);
    bool IsEmpty() const;
};

int main(){
    Queue queue;
    int n = 0;
    std::cin >> n;
    bool result = true;
    for(int i = 0; i < n; ++i){
        int command = 0;
        int data = 0;
        std::cin >> command >> data;
        switch(command){
            case 2:
                if(queue.IsEmpty()){
                    result = result && (data == -1);
                }else{
                    result = result && (data == queue.pop_front());
                }
                break;
            case 3:
                queue.push_back(data);
                break;
            default:
                assert(false);
        }

    }
    std::cout << (result?"YES":"NO") << std::endl;
    return 0;
}


Queue::Queue(){
    queueSize = 0;
    arraySize = 2;
    array = new int[2];
    head = tail = 0;
}

Queue::~Queue(){
    delete []array;
}

int Queue::pop_front(){
    assert(queueSize > 0);
    int res = head;
    if(queueSize > 1){
        head = (head + 1) % arraySize;
    }
    --queueSize;
    return array[res];
}
void Queue::push_back(int data){
    if(queueSize == arraySize){
        int* newArray = new int[arraySize*2];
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
bool Queue::IsEmpty() const{
    return queueSize == 0;
}