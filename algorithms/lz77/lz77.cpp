#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <unordered_map>
#include <string>

int main(){
    std::ifstream in("testdata/abc.txt",std::ios::binary);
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
        int length = 0;
        int best = 0;
        for(int k=0;k<i;k++){
            length = 0;
            if(input[k]==input[i]){
                b=k;
                
                while(i+length<input.size() && input[b+length]==input[i+length]){
                    length++;
                };
                if(length>best){
                    best=length;
                };

                std::cout<< input[i];
                std::cout << " found at index "<< b<< " length "<< length<< "\n";
            }
            
        };
        
        
        if(best>0){
            i+=best-1;
        }
        b=-1;
    

        
        
    };
};
