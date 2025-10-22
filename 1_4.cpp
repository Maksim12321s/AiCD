#include <iostream>

using namespace std;
unsigned int BitInvert(unsigned int n, unsigned int k){
    unsigned int invertor = 1 << k;
    unsigned int result = (n^invertor);
    return result;
} 
int main(){
    unsigned int n,k;
    std::cin >> n >> k;
    unsigned int result = BitInvert(n,k);
    std::cout << result << endl;
    return 0;
}