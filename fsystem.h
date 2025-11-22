#ifndef FSYSTEM_H
#define FSYSTEM_H

#include <vector>
#include <string>
#include <iostream>
#include <filesystem>
#include <fstream>

class FSystem
{
public:
    FSystem();
    std::vector<std::string> file_list;

    void SeeFiles(std::string path);
    void ReadFiles(std::vector<int> &arr, int n, std::string path);
    void SaveFile(std::vector<int> &arr, std::string path, long long time);
    void PrintFile(std::string path);
};

#endif // FSYSTEM_H
