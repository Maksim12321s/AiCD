#include <iostream>
#include <assert.h>

int FindBorders(int target,int* arr, int size){
    if(arr[0] >= target) return 0;
    int border = 1;

    while((border <= size - 1) && arr[border] <= target){
        border *= 2;
    }
    return std::min(border,size - 1); 
}
int BinSearch(int* arr,int left, int right, int target){
    if(left > right) return -1;
    int middle = (left + right) / 2;
    if(arr[middle] < target){
        return BinSearch(arr,middle + 1, right, target);
    }
    int min = BinSearch(arr,left,middle - 1, target);
    if(min == -1) return middle;
    else return min;
    
}


int main(){

    int n = 0;
    int m = 0;
    std::cin >> n >> m;
    int* A = new int[n];
    for(int i = 0; i < n; ++i){
        std::cin >> A[i];
    } 
    int data = 0;
    for(int i = 0; i < m; ++i){
        std::cin >> data;
        int border = FindBorders(data,A,n);
        if(border == 0){
            std::cout << 0 << " ";
        }else{
            int k = BinSearch(A,border/2,border,data);
            if(k == -1){
                std::cout << n << ' ';
            }else{
                std::cout << k << ' ';
            }
            
        }
    }
    
    delete []A;
    return 0;
}