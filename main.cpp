#include <QCoreApplication>
#include <filesystem>
#include <iostream>
#include <ostream>
#include <fstream>
#include <vector>
#include "fsystem.h"
#include "algorithms.h"

#define TIMED_EXECUTION(code) \
{ \
        auto start = std::chrono::high_resolution_clock::now(); \
        code; \
        auto end = std::chrono::high_resolution_clock::now(); \
        time_taken = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count(); \
        std::cout << "Execution Time: " << time_taken << " microseconds" << std::endl; \
}

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    FSystem f;
    Algorithms alg;

    int opt = 0;
    int tmp = 0;
    std::vector<int> arr;
    long long time_taken = 0;

    std::string dir_arrays = "../../arrays";
    std::string dir_sorted = "../../sorted";

    do{
        std::cout << "\n-File Sorter- \n" << std::endl;
        std::cout << "-[1] Read Files" << std::endl;
        std::cout << "-[2] View Sorted Files" << std::endl;
        std::cout << "-[3] Exit" << std::endl;
        std::cout << "-Choose : " ;
        std::cin >> opt;

        if(opt == 1){
            arr.clear();
            std::cout << "\n-Available Files-\n" << std::endl;
            f.SeeFiles(dir_arrays);
            std::cout << "-Choose : " ;

            if(f.file_list.empty()) continue;

            std::cin >> tmp;
            f.ReadFiles(arr, tmp, dir_arrays);

            if(!arr.empty()){
                std::string full_name = f.file_list[tmp-1];
                std::string simple_name = std::filesystem::path(full_name).stem().string();

                std::cout << "\n-Type Of Sort- \n" << std::endl;
                std::cout << "-[1] Merge Sort" << std::endl;
                std::cout << "-[2] Insert Sort" << std::endl;
                std::cout << "-Choose : " ;
                std::cin >> tmp;

                if(tmp == 1){
                    TIMED_EXECUTION(arr = alg.MergeSort(arr));

                    if(!std::filesystem::exists(dir_sorted)) std::filesystem::create_directory(dir_sorted);
                    f.SaveFile(arr, dir_sorted + "/" + simple_name + "_merge.txt", time_taken);

                } else if(tmp == 2){
                    TIMED_EXECUTION(alg.InsertionSort(arr));

                    if(!std::filesystem::exists(dir_sorted)) std::filesystem::create_directory(dir_sorted);
                    f.SaveFile(arr, dir_sorted + "/" + simple_name + "_insert.txt", time_taken);
                }
            }

        } else if(opt == 2){
            std::cout << "\n-Sorted Files-\n" << std::endl;
            f.SeeFiles(dir_sorted);
            std::cout << "-Choose : " ;

            if(!f.file_list.empty()){
                std::cin >> tmp;
                if(tmp > 0 && tmp <= f.file_list.size()){
                    f.PrintFile(dir_sorted + "/" + f.file_list[tmp-1]);
                }
            }
        }

    } while(opt != 3);

    return 0;
}
