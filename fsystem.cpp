#include "fsystem.h"

FSystem::FSystem() {}

void FSystem::SeeFiles(std::string path){
    file_list.clear();

    if(std::filesystem::exists(path) && std::filesystem::is_directory(path)){
        int i = 1;
        for (const auto & entry : std::filesystem::directory_iterator(path)){
            if(entry.is_regular_file()){
                std::cout << "[" << i << "] " << entry.path().filename().string() << std::endl;
                file_list.push_back(entry.path().filename().string());
                i++;
            }
        }
    } else {
        std::filesystem::create_directory(path);
        std::cout << "Directory created." << std::endl;
    }
}

void FSystem::ReadFiles(std::vector<int> &arr, int n, std::string path){
    if(n > 0 && n <= file_list.size()){
        std::string filename = file_list[n-1];
        std::string full_path = path + "/" + filename;

        std::ifstream File(full_path);
        if(File.is_open()){
            int tmp = 0;
            while(File >> tmp){
                arr.push_back(tmp);
            }
            File.close();
            std::cout << "Read File: " << filename << std::endl;
        }
    }
}

void FSystem::SaveFile(std::vector<int> &arr, std::string path, long long time){
    std::ofstream File(path);

    if(File.is_open()){
        for(int number : arr){
            File << number << " ";
        }
        File << std::endl;
        File << time << std::endl;
        File.close();
        std::cout << "Saved Successfully!" << std::endl;
    }
}

void FSystem::PrintFile(std::string path){
    std::ifstream File(path);
    std::string line;
    if(File.is_open()){
        std::cout << "\n--- Content ---" << std::endl;
        if(std::getline(File, line)) std::cout << "Nums: " << line << std::endl;
        if(std::getline(File, line)) std::cout << "Time: " << line << " microseconds" << std::endl;
        std::cout << "---------------" << std::endl;
        File.close();
    }
}
