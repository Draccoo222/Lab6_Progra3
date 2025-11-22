#include <QCoreApplication>
#include <fstream>
#include <iostream>
#include <chrono>
#include <QDir>

using std::vector;
using std::ifstream;
using std::ofstream;
using std::string;
using std::cout;
using std::endl;
using std::cin;

namespace fs = std::filesystem;

#define PRINTARRAY(name) \
for (int i = 0; i < name.size(); ++i) {std::cout << "[" << i << "]" << name[i] << std::endl;}

#define PATH "C:/Users/unwir/OneDrive/Documents/Lab6_Progra3"

vector<int> Merge(vector<int> left, vector<int> right);
vector<int> MergeSort(vector<int> a);
vector<int> insertionSort(vector<int> a);
vector<int> getNumbers(string name);
vector<string> listAvailableFiles(const std::string& subDirectory);

void readFile(string name);
void fileMSort(string name);
void fileISort(string name);

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    int opc;

    do{
        cout << "\n----------- Menu ----------- " << endl;
        cout << "1. Available Files In Arrays" << endl;
        cout << "2. Order File" << endl;
        cout << "3. Check Ordered File" << endl;
        cout << "4. Leave" << endl;
        cout << "----------------------------" << endl;
        cout << "Enter an option: ";
        cin >> opc;

        switch(opc){
        case 1:{
            vector<string> availableFiles = listAvailableFiles("/desordenados");

            if (availableFiles.empty()) {
                break;
            }

            cout << "\n--- Available files in /desordenados ---" << endl;
            for (size_t i = 0; i < availableFiles.size(); ++i) {
                cout << "[" << i + 1 << "]. " << availableFiles[i] << endl;
            }
            cout << "------------------------------------------" << endl;
            cout << "Select File to Read (0 to exit): ";

            int fileIndex;
            cin >> fileIndex;

            if (fileIndex > 0 && fileIndex <= availableFiles.size()) {
                string selectedFile = "/desordenados/" + availableFiles[fileIndex - 1];
                cout << "\n--- Reading: " << selectedFile << " ---" << endl;
                readFile(selectedFile);
            } else if (fileIndex != 0) {
                cout << "Invalid Option." << endl;
            }
            break;
        }
        case 2: {
            vector<string> availableFiles = listAvailableFiles("/desordenados");

            if (availableFiles.empty()) {
                break;
            }

            cout << "\n--- Available files to sort ---" << endl;
            for (size_t i = 0; i < availableFiles.size(); ++i) {
                cout << "[" << i + 1 << "]. " << availableFiles[i] << endl;
            }
            cout << "---------------------------------------" << endl;
            cout << "Select a number to sort (0 to exit): ";

            int fileIndex;
            cin >> fileIndex;

            if (fileIndex > 0 && fileIndex <= availableFiles.size()) {
                string fullFileName = availableFiles[fileIndex - 1];
                size_t lastDot = fullFileName.find_last_of('.');
                string baseName = fullFileName.substr(0, lastDot);

                cout << "Select Method (1: MergeSort, 2: InsertionSort): ";
                int sortOpc;
                cin >> sortOpc;

                if (sortOpc == 1) {
                    fileMSort(baseName);
                } else if (sortOpc == 2) {
                    fileISort(baseName);
                } else {
                    cout << "Invalid Method." << endl;
                }
            } else if (fileIndex != 0) {
                cout << "Invalid option." << endl;
            }
            break;
        }
        case 3: {
            vector<string> availableFiles = listAvailableFiles("/ordenados");

            if (availableFiles.empty()) {
                break;
            }

            cout << "\n--- Available Ordered Files ---" << endl;
            for (size_t i = 0; i < availableFiles.size(); ++i) {
                cout << "[" << i + 1 << "]. " << availableFiles[i] << endl;
            }
            cout << "-------------------------------" << endl;
            cout << "Select the file number to check (0 to exit): ";

            int fileIndex;
            cin >> fileIndex;

            if (fileIndex > 0 && fileIndex <= availableFiles.size()) {
                string selectedFile = "/ordenados/" + availableFiles[fileIndex - 1];
                cout << "\n--- Checking: " << selectedFile << " ---" << endl;
                readFile(selectedFile);
            } else if (fileIndex != 0) {
                cout << "Invalid option." << endl;
            }
            break;
        }
        case 4:
            cout << "End of program." << endl;
            break;
        default:
            cout << "Choose a valid option" << endl;
            break;

        }
    }while(opc != 4);

    return a.exec();
}

vector<string> listAvailableFiles(const string& subDirectory) {
    string fullPath =string(PATH) + subDirectory;
    vector<string> fileNames;
    try {
        for (const auto& entry : fs::directory_iterator(fullPath)) {
            if (entry.is_regular_file()) {
                fileNames.push_back(entry.path().filename().string());
            }
        }
    } catch (const fs::filesystem_error& e) {
        std::cerr << "\nERROR (filesystem): Cannot access directory " << fullPath << std::endl;
        std::cerr << "Details: " << e.what() << std::endl;
    }

    return fileNames;
}

void readFile(string name){
    ifstream file(PATH + name);
    if(file.is_open()){
        string line;
        cout << "[ ";
        while(std::getline(file, line)){
            cout << line << " ";
        }
        cout << "]" << endl;
        file.close();
    }else{
        std:: cerr << "ERROR when reading file" << endl;
    }
}

vector<int> getNumbers(string name){
    vector<int> nums;
    ifstream file(PATH + name);
    if(file.is_open()){
        string line;
        while(std::getline(file, line)){
            nums.push_back(std::stoi(line));
        }
        file.close();
    }else{
        std:: cerr << "ERROR when reading file" << endl;
    }
    return nums;
}


void fileMSort(string name){
    vector<int> numsA = getNumbers("/desordenados/"+name+".txt");
    auto t1 = std::chrono::steady_clock::now();
    vector<int> numsB = MergeSort(numsA);
    auto t2 = std::chrono::steady_clock::now();

    auto totalTime = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();
    string path = PATH;
    ofstream outFile(path + "/ordenados/" + name + "_mSort.txt");
    if(outFile.is_open()){
        for (int i = 0; i < numsB.size(); ++i) {
            if(i == numsB.size() - 1){
                outFile << numsB[i] << endl;
            }else{
                outFile << numsB[i] << " ";
            }
        }
        outFile << "Execution Time: " << totalTime << "Micro seconds";
        outFile.close();
        cout << "Numbers written succesfully" << endl;

    }else{
        std::cerr << "ERROR when creating file" << endl;
    }
}

void fileISort(string name){
    vector<int> numsA = getNumbers("/desordenados/"+name+".txt");
    auto t1 = std::chrono::steady_clock::now();
    vector<int> numsB = insertionSort(numsA);
    auto t2 = std::chrono::steady_clock::now();

    auto totalTime = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();
    string path = PATH;
    ofstream outFile(path + "/ordenados/" + name + "_ISort.txt");
    if(outFile.is_open()){
        for (int i = 0; i < numsB.size(); ++i) {
            if(i == numsB.size() - 1){
                outFile << numsB[i] << endl;
            }else{
                outFile << numsB[i] << " ";
            }
        }
        outFile << "Execution Time: " << totalTime << "μs";
        outFile.close();
        cout << "Numbers written succesfully" << endl;

    }else{
        std::cerr << "ERROR when creating file" << endl;
    }
}




vector<int> Merge(vector<int> left, vector<int> right){
    vector<int> result;
    while(!left.empty() && !right.empty()){
        if(left[0] <= right[0]){
            result.push_back(left[0]);
            left.erase(left.begin());
        }else{
            result.push_back(right[0]);
            right.erase(right.begin());
        }
    }
    if(left.size() > 0){
        result.insert(result.end(), left.begin(), left.end());
    }else if(right.size() > 0){
        result.insert(result.end(), right.begin(), right.end());
    }
    return result;
}

vector<int> insertionSort(vector<int> a){
    vector<int> b = a;
    for (int i = 0; i < b.size(); i++) {
        int j = i;
        while(j > 0 && b[j - 1] > b[j]){
            std::swap(b[j - 1], b[j]);
            j--;
        }
    }
    return b;
}



vector<int> MergeSort(vector<int> a){
    if(a.size() <= 1) {
        return a;
    }
    int mid = a.size()/2;
    vector<int> left(a.begin(), a.begin() + mid);
    left = MergeSort(left);

    vector<int> right(a.begin() + mid, a.end());
    right = MergeSort(right);

    return Merge(left, right);

}







