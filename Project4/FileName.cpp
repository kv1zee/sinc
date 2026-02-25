#include <iostream>
#include <fstream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <string>
using namespace std;

mutex mtx;
condition_variable cv;
bool ready = false;
const string filename = "shared_file.txt";
void waitingThread()
{
    unique_lock<mutex> lock(mtx);
    cv.wait(lock, [] { return ready; });
    ifstream inFile(filename);
    if (!inFile.is_open()) {
        cerr << "Ошибка открытия для чтения\n";
        return;
    }

    string line;
    cout << "Чтение из файла:\n";
    while (getline(inFile, line)) {
        cout << line << endl;
    }

    inFile.close();
}

void signalingThread()
{
    {
        lock_guard<mutex> lock(mtx);

        ofstream outFile(filename);
        if (!outFile.is_open()) {
            cerr << "Ошибка открытия для записи\n";
            return;
        }
        for (int i = 1; i <= 5; ++i) {
            outFile << "Строка " << i << endl;
        }
        outFile.close();
        ready = true; 
    }
    cv.notify_one(); 
}

int main()
{
    thread t1(waitingThread);
    thread t2(signalingThread);
    t1.join();
    t2.join();
    return 0;
}