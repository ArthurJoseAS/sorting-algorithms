#include <iostream>
#include <array>
#include <fstream>
#include <chrono>
#include <random>
#include <sstream>
#include <ios>
#include "./lib/sorting.h"

using SortFuncType = void (*)(unsigned long* , unsigned long *, bool(*)(unsigned long a, unsigned long b));
bool compare(unsigned long a, unsigned long b){return a<b;}
//para os algoritmos quadraticos vamos usar de 2^8 até 2^15
//então incrementos de 1016
//essa função vai ser rodada a cada tamanho diferente de array
///calcula a média para determinado tamanho de array
///@return retorna um ostringstream com a media do das 5 rodagens

/*!
    @brief This Function shuffles the array in a given percentage.

    @param first Pointer to the first element of the array.
    @param last Pointer to the last element of the array.
    @param percentage Percentage of the array to be shuffled.
    @param gen Random generator for std::shuffle.
*/
void hshuffle(unsigned long* first, unsigned long* last, int percentage, std::mt19937 gen){
    unsigned long n = last - first;
    unsigned long* I = new unsigned long[n];
        for(unsigned long i=0; i<n; ++i){
            I[i] = i;
        }
        std::shuffle(I, I+n, gen);
        for(unsigned int i=0; i<(n*percentage)/100; i+=2){
            if(i == n-1){
                std::iter_swap((first + I[i]), first + I[0]);
            }
            else
            std::iter_swap ((first + I[i]), (first + I[i+1]));
        }
    delete[] I; 
}

/*!

    @param first Pointer to the first element of the array.
    @param last Pointer to the last element of the array.
    @param sortfunc Function to be tested
    @param ascending Boolean describing whether it's in ascending or descending order.

*/
std::ostringstream calcularmedia(unsigned long* first, unsigned long* last ,void (*sortfunc)(unsigned long*, 
unsigned long* , bool (*cmp)(unsigned long , unsigned long)), bool ascending=true)
{
    unsigned long n = last - first;
    double media=0;
    for(int i=0; i<5; ++i){
        unsigned long* u = new unsigned long[n];
        std::copy(first, last, u);

        auto start = std::chrono::high_resolution_clock::now();
        if(ascending){
            sortfunc(u, u+n, [](unsigned long a, unsigned long b){return a<b;});
        }
        else{
            sortfunc(u, u+n, [](unsigned long a, unsigned long b){return b<a;});
        }
    
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<long double, std::milli> diff = end - start;
        // td::chrono::duration<long double, std::milli>(diff).count();
        media += diff.count();
        delete[] u;
    }
    std::ostringstream oss; 
    oss << media/5;
    std::cout << media/5 << "ms" <<"\n";
    return oss;
}
// enum sort_type{
//     BUBBLE=0,
//     INSERTION,
//     SELECTION,
//     SHELL,
//     QUICK,
//     MERGE,
//     RADIX
// };

//medirtempo("25.txt", "TESTANDO 25%", /* vector de strings*/ sorts, /*gerador de seed*/gen,
//    /*referencia pro array*/arr, /*array com os fasts*/ valores_fast, /*array com os slows*/ valores_slow);
//    std::ofstream arquivo{"25.txt"};
/*!
    @brief This Function fills a file for each case of tests, with all the data collected.

    @param nomearquivo Name of the file to be filled.
    @param testando_oq String indicating what's being tested.
    @param sorts String vector for indicating which sorting algorithm is being tested.
    @param sortfuncs Vector containing the sorting functions to be tested.
    @param arr Array with max lenght.
    @param valores_fast Array of sample sizes. 
    @param valores_slow Array of sample sizes for slower algorithms.
    @param numerporcent Percentage of the array to be shuffled.
    @param ascending Boolean value representing if the order of the array is supposed to be ascending(1) or descending(0).
    @param gen Random generator.

*/
void medirtempoporcento(std::string nomearquivo, std::string testando_oq, std::vector<std::string> &sorts, 
    std::vector<SortFuncType> &sortfuncs ,unsigned long* arr, unsigned long* valores_fast, unsigned long* valores_slow,
     int numerporcent, bool ascending, std::mt19937 &gen){
    std::ofstream arquivo{nomearquivo};
    for(int i=0;i<7;i++){  
        //std::cout << ">>> TESTANDO 25% ordenador: " << sorts[i] << "\n";
        std::cout << testando_oq << sorts[i] << "\n";
        arquivo << sorts[i] << " = [\n";
        if(i<4){
            //caso dos quadraticos
            //calcular os 33 pontos
            for(int j=0;j<33;j++){ //mudar o j=28
                std::cout << "[" << j+1 << "/" << 33 << "]\n";
                unsigned long* arr_copy = new unsigned long [valores_slow[j]];
                unsigned long arr_copy_size = valores_slow[j];
                std::copy(arr, arr+arr_copy_size, arr_copy);
                // std::shuffle(arr_copy, arr_copy + (arr_copy_size*numerporcent)/100, gen);
                hshuffle(arr_copy, arr_copy + arr_copy_size, numerporcent, gen);
                if(j<32){
                    arquivo << calcularmedia(arr_copy, arr_copy+arr_copy_size, sortfuncs[i], ascending).str() << ", \n";                
                }
                else{
                    arquivo << calcularmedia(arr_copy, arr_copy+arr_copy_size, sortfuncs[i], ascending).str() << " \n";
                }
                delete[] arr_copy;
            }
        }
        else{
            //caso dos rapidos
            for(int j=0;j<33;j++){
                std::cout << "[" << j+1 << "/" << 33 << "]\n";
                unsigned long* arr_copy = new unsigned long[valores_fast[j]];
                unsigned long arr_copy_size = valores_fast[j];
                std::copy(arr, arr + arr_copy_size, arr_copy);
                hshuffle(arr_copy, arr_copy + arr_copy_size, numerporcent, gen);
                if(j<32){
                    arquivo << calcularmedia(arr_copy, arr_copy+arr_copy_size, sortfuncs[i], ascending).str() << ", \n";
                }
                else{
                    arquivo << calcularmedia(arr_copy, arr_copy+arr_copy_size, sortfuncs[i], ascending).str() << " \n";
                }
                delete[] arr_copy;
            }
        }
            arquivo << " ]\n";
    }
    arquivo.close();
}
int main(){
    std::random_device rd;  // a seed source for the random number engine
    std::mt19937 gen(rd()); // mersenne_twister_engine seeded with rd()
    //unsigned long size_fast=1048576;
    //unsigned long incremento_fast=32760;
    unsigned long valores_fast[33] = {256, 332, 431, 559, 725, 939, 1218, 1580, 2048, 2656, 3445, 4467, 5793, 7512, 9741, 12633, 16383, 21245, 27551, 35729, 46335, 60088, 77924, 
    101054, 131049, 169949, 220394, 285814, 370652, 480672, 623350, 808378, 1048576};
    //incremento 32760
    //unsigned long size_slow=131072;
    //unsigned long incremento_slow=100;
    unsigned long valores_slow[33]={256, 305, 363, 431, 512, 609, 725, 862, 1024, 1218, 1449, 1723, 2048, 2436, 2897, 3445, 4096, 4871, 5792, 6888, 8192, 9741, 11584, 13776, 16382, 19482, 23167, 27551, 32763, 38962, 46333, 55099, 65536};
    //incremento 1016
    unsigned long* arr = new unsigned long[1048576];
    //std::array<unsigned long, 1046510> arr; // segfault cause
    unsigned long k = 100000000;
    for(unsigned long i=0;i<1048576; i++){
        arr[i]=k+i;
    }

    std::vector<std::string> sorts;
    
    sorts.push_back("BUBBLE"); sorts.push_back("INSERTION"); sorts.push_back("SELECTION"); sorts.push_back("SHELL");
    sorts.push_back("QUICK"); sorts.push_back("MERGE"); sorts.push_back("RADIX");

    std::vector<SortFuncType> sortfuncs;
    
    sortfuncs.push_back(sa::bubble); sortfuncs.push_back(sa::insertion); sortfuncs.push_back(sa::selection); sortfuncs.push_back(sa::shell);
    sortfuncs.push_back(sa::quick); sortfuncs.push_back(sa::merge); sortfuncs.push_back(sa::radix); 
    // calcular todas os 7 sorts com array em determinada ordenação
    std::ofstream arquivo{"outputs/teste.txt"};
    arquivo << "sakdoms\n";
    arquivo.close();

    medirtempoporcento("outputs/75.txt", ">>>TESTANDO 75% ORDENADO: ", sorts, sortfuncs, arr, valores_fast, valores_slow, 25, 1, gen);
    medirtempoporcento("outputs/50.txt", ">>>TESTANDO 50% ORDENADO: ", sorts, sortfuncs, arr, valores_fast, valores_slow, 50, 1, gen);
    medirtempoporcento("outputs/25.txt", ">>>TESTANDO 25% ORDENADO: ", sorts, sortfuncs, arr, valores_fast, valores_slow, 75, 1, gen);
    medirtempoporcento("outputs/0.txt", ">>>TESTANDO 0% ORDENADO: ", sorts, sortfuncs, arr, valores_fast, valores_slow, 100, 1, gen);
    medirtempoporcento("outputs/ndecrescente.txt", ">>>TESTANDO ORDENADO EM ORDEM N DECRESCENTE: ", sorts, sortfuncs, arr, valores_fast, valores_slow, 0, 1, gen);
    medirtempoporcento("outputs/ncrescente.txt", ">>>TESTANDO ORDENADO EM ORDEM N CRESCENTE: ", sorts, sortfuncs, arr, valores_fast, valores_slow, 0, 0, gen);
    delete[] arr;
}
//[1, 2, 3, 4, 5, 6, 7, 8, 9, 10]
//[2, 1, 3]
//[3, 2, 1, 4]
//[]