#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <unordered_map>
#include <string>

int main(){
    
    std::ifstream in("testdata/alice29.txt",std::ios::binary);
    if (!in) {
            std::cout << "can not open the input file\n";
            return 1;
        }

    char c;
    std::vector<uint8_t> input = {};
    while(in.get(c)){
        
        input.push_back(c);
    };

    std::ofstream out("output/lz77.lz7",std::ios::binary);
    if(!out){
        std::cout << "error occurd while trying to make the file \n";
        return 1;
    };

    for(int i=0;i<input.size();i++){
        int length = 0;
        int best = 0;
        int b=0;
        for(int k=i-1;k>=0 && i-k<=255;k--){
            length = 0;
            if(input[k]==input[i]){
                
                
                while(i+length<input.size() && input[k+length]==input[i+length]&&length<255){
                    length++;
                };
                if(length>best){
                    b=k;
                    best=length;
                };      
            }    
        };
        if(best>0){
            out.put(1);
            out.put(i-b);
            out.put(best);

        }
        else{
            out.put(0);
            out.put(input[i]);
        }
        if(best>0){
            i+=best-1;
        } 
    };
    out.close();
    std::ifstream reader("output/lz77.lz7",std::ios::binary);
    if(!reader){
        std::cout << "error occurd while trying to read the file \n";
        return 1;
    };

    std::vector<uint8_t> decoded = {};

    while(reader.get(c)){
        int flag = (uint8_t) c;

        if(flag == 0){
            reader.get(c);
            decoded.push_back(c);
        }
        else{
            reader.get(c);
            int distance = (uint8_t) c;
            reader.get(c);
            int length = (uint8_t) c;

            for(int k=0;k<length;k++){
                uint8_t letter = decoded[decoded.size()-distance];
                decoded.push_back(letter);
            };
        };
    };

    reader.close();
    std::ofstream rewrite("output/decodedlz77.txt",std::ios::binary);
    if(!rewrite){
        std::cout << "error occurd while trying to make the file \n";
        return 1;
    };

    for(uint8_t i : decoded){
        rewrite.put(i);
    };

    
};
