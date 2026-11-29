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

int makecodes(const std::unique_ptr<node>& n,std::string string,std::array<std::string,256>& codes){
    if(n->left==NULL && n->right==NULL){
        codes[(int)n->letter] = string;
        
    }
    else {
        if(n->left!=NULL){
            makecodes(n->left,string+"0",codes);
        };
        if (n->right!=NULL){
            makecodes(n->right,string+"1",codes);
        };
    };
    return NULL;
};

// builds the tree
std::unique_ptr<node> maketree(const std::array<int,256>& counts){
    std::vector<std::unique_ptr<node>> nodes = {};
    // making each node for each letter
    for(int i=0;i<256;i++){
        if(counts[i]!=0){
            auto n = std::make_unique<node>();
            n->letter = (uint8_t) i;
            n->amount = counts[i];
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
    return std::move(nodes[0]);
};

//read the code to get the letters back
std::string decode(const std::unique_ptr<node>& tree, const std::string& filecode,int size){
    node* current = tree.get();
    std::string filestring = "";
    for(char c : filecode){

        if(filestring.size()<size){
            if(c=='0'){
            current = current->left.get();
            if(current->left == NULL && current->right == NULL){
                filestring+=(uint8_t) current->letter;
                current = tree.get();
            };
            }
            else if(c=='1'){
                current = current->right.get();
                if(current->left == NULL && current->right == NULL){
                    filestring+=(uint8_t) current->letter;
                    current = tree.get();
                };

            };
        };
        



    }
    return filestring;
};

int main() {
    std::ifstream inputf("testdata/alice29.txt",std::ios::binary);
    std::vector<uint8_t> input = {};
    std::array<int,256> counts = {};

    if (!inputf) {
        std::cout << "Kan ananas.txt niet openen\n";
        return 1;
    }
    char c;

    while (inputf.get(c)) {
        input.push_back(c);
    };

    for(int v : input){
        counts[v]++;
    };

    std::unique_ptr<node> tree = maketree(counts);

    std::array<std::string,256> codes = {};
    makecodes(tree,"",codes);

    //replace letter with his code
    std::string filecode ="";
    for(int v : input){
        filecode+=codes[v];
    };

    std::string filestring = decode(tree, filecode,6);

    // save the codes in bytes
    std::vector<uint8_t> bytes = {};
    int counter = 0;
    uint8_t currentbyte = 0;

   for(char c : filecode){
        counter++;
        
        
        if(c=='0'){
            currentbyte*=2;
        }
        else if(c=='1'){
            currentbyte*=2;
            currentbyte+=1;
            
        };
        if(counter==8){
            bytes.push_back(currentbyte);
            currentbyte = 0;
            counter = 0;
        };
        

    };
    
    if(counter>0){
        int rest = 8-counter;
        for(rest;rest>0;rest--){
            currentbyte*=2;
        };
        bytes.push_back(currentbyte);
    };
    
    

    std::ofstream out("output/huffman.huf",std::ios::binary);
    if(!out){
        std::cout << "error occurd while trying to make the file \n";
        return 1;
    };

    // letter tabel
    int lettercount = 0;
    for(int i=0;i<256;i++){
        if(counts[i]!=0){
            lettercount++;
        };
    };
    int y = lettercount;
    for(int k=0;k<2;k++){
        uint8_t piece = (uint8_t)(y%256);
        out.put(piece);
        y=y/256;
    };

    for(int i=0;i<256;i++){
        if(counts[i]!=0){
            
            out.put((uint8_t) i);
            int x = counts[i];
            for(int k=0;k<4;k++){
                uint8_t piece = (uint8_t)(x%256);
                out.put(piece);
                x=x/256;
            };
            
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
    int amountletters = 0;
    int indexletters = 1;
    for(int k =0;k<2;k++){

        in.get(c);

        amountletters += (uint8_t) c *indexletters;

        indexletters*=256;
    };

    std::array<int,256> readcounts = {};
    for(int i=0;i<amountletters;i++){
        in.get(c);
        uint8_t letter = (uint8_t) c;
        int x = 0;
        int index = 1;
        for(int k =0;k<4;k++){
            
            in.get(c);
            
            x += (uint8_t) c *index;
            
            index*=256;
            
        };
        
        readcounts[letter] = x;
    };

    // build tree again
    std::unique_ptr<node> readtree = maketree(readcounts);
    std::string filebytes = "";

    // read the rest of the file
    std::vector<uint8_t> readbytes = {};
    while (in.get(c)) {
        readbytes.push_back(c);
    };

    for(uint8_t i:readbytes){
        for(int k=0;k<8;k++){
            if(i>=128){
                filebytes+="1";
                i*=2;
            }
            else{
                filebytes+="0";
                i*=2;
            };
        };
    };

    int size = 0;
    for(int i=0;i<256;i++){
        if(readcounts[i]!=0){
            size+=readcounts[i];
        };
    };
    std::ofstream out2("output/decodedhuff.txt",std::ios::binary);
    if(!out2){
        std::cout << "error occurd while trying to make the file \n";
        return 1;
    };
    for(uint8_t letter : decode(readtree,filebytes,size)){
        out2.put(letter);
    };
}
