#include <iostream>
#include <memory>
#include <fstream>
#include <iostream>
#include <array>
#include <vector>
#include <cstdint>
#include <algorithm>
#include <string>

struct node
{
    uint8_t letter;
    int amount;
    std::unique_ptr<node> left;
    std::unique_ptr<node> right;
};

int printnodes(const std::unique_ptr<node>& n,std::string string,std::array<std::string,256>& codes){
    if(n->left==NULL && n->right==NULL){
        std::cout << n->letter << " came "<< n->amount<<" times int his file with code: "<< string<<"\n";
        codes[(int)n->letter] = string;
        
    }
    else {
        if(n->left!=NULL){
            printnodes(n->left,string+"0",codes);
        };
        if (n->right!=NULL){
            printnodes(n->right,string+"1",codes);
        };
    };
    return NULL;
};
int main() {
    std::ifstream inputf("testdata/ananas.txt",std::ios::binary);
    std::vector<uint8_t> vect = {};
    std::array<int,256> arr = {};

    if (!inputf) {
        std::cout << "Kan ananas.txt niet openen\n";
        return 1;
    }
    char c;

    while (inputf.get(c)) {
        vect.push_back(c);
    };

    for(int v : vect){
        arr[v]++;
    };
    std::vector<std::unique_ptr<node>> nodes = {};
    // making each node for each letter
    for(int i=0;i<256;i++){
        if(arr[i]!=0){
            auto n = std::make_unique<node>();
            n->letter = (uint8_t) i;
            n->amount = arr[i];
            nodes.push_back(std::move(n));
        };
        
    };
    std::sort(nodes.begin(), nodes.end(), [](const std::unique_ptr<node>& a, const std::unique_ptr<node>& b) {
        return a->amount < b->amount;
    });
    // making the tree
    while(nodes.size()>1){
        auto nr1 = std::move(nodes[0]);
        auto nr2 = std::move(nodes[1]);
        nodes.erase(nodes.begin());
        nodes.erase(nodes.begin());
        auto root = std::make_unique<node>();

        root-> amount = std::move(nr1->amount+nr2->amount);
        root-> left = std::move(nr1);
        root-> right = std::move(nr2);
        

        nodes.push_back(std::move(root));
        
        std::sort(nodes.begin(), nodes.end(), [](const std::unique_ptr<node>& a, const std::unique_ptr<node>& b) {
        return a->amount < b->amount;
        });

    };
    std::array<std::string,256> codes = {};
    printnodes(std::move(nodes[0]),"",codes);

    for(int k=0;k<256;k++){
        if(!codes[k].empty()){
            std::cout << codes[k]<< " is the code of "<< (char) k<<"\n";
        }
    }
    //replace letter with his code
    std::string filecode ="";
    for(int v : vect){
        filecode+=codes[v];
    };
    std::cout <<filecode<<"\n";

    //read the code to get the letters back
    node* current = nodes[0].get();
    std::string filestring = "";
    for(char c : filecode){
        
        if(c=='0'){
            current = current->left.get();
            if(current->left == NULL && current->right == NULL){
                filestring+=(uint8_t) current->letter;
                current = nodes[0].get();
            };
        }
        else if(c=='1'){
            current = current->right.get();
            if(current->left == NULL && current->right == NULL){
                filestring+=(uint8_t) current->letter;
                current = nodes[0].get();
            };

        };
        
        

    }
    std::cout << filestring<< "\n";

    // save the codes in bytes
    std::vector<uint8_t> bytes = {};
    int counter = 0;
    uint8_t swap = 0;

   for(char c : filecode){
        counter++;
        
        
        if(c=='0'){
            swap*=2;
        }
        else if(c=='1'){
            swap*=2;
            swap+=1;
            
        };
        if(counter==8){
            bytes.push_back(swap);
            swap = 0;
            counter = 0;
        };
        

    };
    
    if(counter>0){
        int rest = 8-counter;
        for(rest;rest>0;rest--){
            swap*=2;
        };
        bytes.push_back(swap);
    };
    
    

    for(int b : bytes){
        std::cout << (int) b <<" ";
    };

    std::ofstream out("output/huffman.huf",std::ios::binary);
    if(!out){
        std::cout << "error occurd while trying to make the file \n";
        return 1;
    };

    // letter tabel
    int letters = 0;
    for(int i=0;i<256;i++){
        if(arr[i]!=0){
            letters++;
        };
    };
    out.put((uint8_t) letters);

    for(int i=0;i<256;i++){
        if(arr[i]!=0){
            out.put((uint8_t) i);
            out.put((uint8_t) arr[i]);
        };
    };

    for( uint8_t by: bytes){
        out.put(by);
    };
    out.close();
    std::ifstream in("output/huffman.huf",std::ios::binary);

    if(!in){
        std::cout << "error occurd while trying to read the file \n";
        return 1;
    };

    // read the table back
    in.get(c);
    int amountletters = (uint8_t) c;
    std::cout << amountletters << " letters\n";

    std::array<int,256> readcounts = {};
    for(int i=0;i<amountletters;i++){
        in.get(c);
        uint8_t letter = (uint8_t) c;
        in.get(c);
        readcounts[letter] = (uint8_t) c;
        std::cout << letter << " " << readcounts[letter] << "\n";
    };

}
