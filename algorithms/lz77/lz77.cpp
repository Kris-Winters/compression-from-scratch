#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <unordered_map>
#include <string>

int main(){
    std::ifstream in("testdata/ananas.txt",std::ios::binary);
    if (!in) {
            std::cout << "can not open ananas.txt\n";
            return 1;
        }

    char c;
    std::vector<uint8_t> input = {};
    while(in.get(c)){
        
        input.push_back(c);
    };
    std::cout << input.size()<<"\n";
    int b = -1;
    for(int i=0;i<input.size();i++){
        for(int k=0;k<i;k++){
            if(input[k]==input[i]){
                b=k;
            };
        };
        std::cout<< i << input[i];
        if(b==-1){
            std::cout << " new \n";
        }
        else{
            int length = 0;
            while(i+length<input.size() && input[b+length]==input[i+length]){
                length++;
            };
            i+=length-1;
            std::cout << " found at index "<< b<< " length "<< length<< "\n";
        };
        b=-1;
    

        
    };
};
