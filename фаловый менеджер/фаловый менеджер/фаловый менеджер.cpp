#include <iostream>
#include <windows.h>
#include <string>

using namespace std;


HANDLE hThread;
DWORD IDThread;
DWORD dwRet;
int FileCount = 0;
string argForAsync = "";


void CALLBACK asyc(ULONG_PTR P)
{
    string* pStr = (string*)P;
    string searchPath = *pStr;

    if (searchPath.back() != '\\')
    {
        searchPath.push_back('\\');
    }
    searchPath.push_back('*');

    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA(searchPath.c_str(), &fd);


    string name;
    while (FindNextFileA(h, &fd))
    {
        name = fd.cFileName;
        if (name != "." && name != "..")
        {
            FileCount++;
        }
    }

    FindClose(h);
}


DWORD WINAPI Thread(LPVOID str) 
{
    cout << "Начало выполнения потока" << endl;
    SleepEx(INFINITE, TRUE);
    return 0;
}



int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    string comand = "";
    

    char mainDir[4] = "C:\\";
    SetCurrentDirectoryA(mainDir);

    while (true) 
    {
        char currDir[MAX_PATH];

        GetCurrentDirectoryA(MAX_PATH, currDir);

        cout << currDir << ": ";
        getline(cin, comand);

        int startind = 0;
        int endind = comand.length() - 1;

        while (startind < comand.length() && comand[startind] == ' ')
        {
            startind++;
        }

        while (endind >= 0 && comand[endind] == ' ')
        {
            endind--;
        }

        if (startind <= endind)
        {
            comand = comand.substr(startind, endind - startind + 1);
        }
        int k = comand.find('"');
        string cmd;
        string arg1;
        string arg2;
        if (k != string::npos) 
        {
            int a = comand.find(' ');

            if (a != string::npos)
            {
                cmd = comand.substr(0, a);
                int k1 = comand.find('"', k + 1);

                
                if (k1 == string::npos) 
                {
                    cout << "Ошибка: нет закрывающей ковычки" << endl;
                    continue;
                }
                else 
                {
                    arg1 = comand.substr(k+1, k1 - k - 1);

                    if (comand.length() > k1 + 1) 
                    {
                        int kk = comand.find('"', k1 + 1);

                        if (kk != string::npos) 
                        {
                            int kk2 = comand.find('"', kk + 1);
                            if (kk2 == string::npos)
                            {
                                cout << "Ошибка: нет закрывающей ковычки" << endl;
                                continue;
                            }
                            else 
                            {
                                arg2 = comand.substr(kk + 1, kk2 - kk - 1);
                            }
                        }
                        else 
                        {
                            arg2 = comand.substr(k1 + 2);
                        }
                    }
                }
            }
        }
        else 
        {
            int a = comand.find(' ');
            int a1 = comand.find(' ', a + 1);

            if (a != string::npos) 
            {
                cmd = comand.substr(0, a);
                if (a1 != string::npos) 
                {
                    arg1 = comand.substr(a + 1, a1 - a - 1);
                    arg2 = comand.substr(a1 + 1);
                }
                else 
                {
                    arg1 = comand.substr(a+1);
                }
            }
            else 
            {
                cmd = comand;
                arg1 = "";
                arg2 = "";
            }
        }

        if (cmd == "help")
        {
            cout << endl;
            cout << "help - посмотреть все команды" << endl;
            cout << "cd <Имя каталога> - перейти в другой каталог" << endl;
            cout << "ls - список фалов в текущем каталоге" << endl;
            cout << "create <Имя файла> - создать файл" << endl;
            cout << "remove <Имя файла> - удалить файл" << endl;
            cout << "mkdir <Имя директории> - создать директорию" << endl;
            cout << "remdir <Имя дириктории> - удалить директорию" << endl;
            cout << "open <Имя исполняемого файла> - открыть исполняемый файл" << endl;
            cout << "copy <Копируемый файл> <Куда копируется> - скопировать файл" << endl;
            cout << "move <Перемещаемый файл> <Куда переносится> - переместить файл" << endl;
            cout << "FileCountStart <Имя директории> - начать считывание количества файлов в указанной директории" << endl;
            cout << "GetFileCountResult - получить результат счетчика из FileCountStart" << endl;
            cout << endl;
        }
        else if (cmd == "cd")
        {
            if (arg1 == "") 
            {
                SetCurrentDirectoryA(mainDir);
            }
            else 
            {
                SetCurrentDirectoryA(arg1.c_str());
            }

            cout << endl;
        }
        else if (cmd == "ls")
        {
            cout << endl;
            string searchPath = currDir;
            
            if (searchPath.back() != '\\')
            {
                searchPath.push_back('\\');
            }
            searchPath.push_back('*');

            WIN32_FIND_DATAA fd;
            HANDLE h = FindFirstFileA(searchPath.c_str(), &fd);

            string name = fd.cFileName;
            if (name != "." && name != "..")
            {
                cout << name << "\n";
            }

            while (FindNextFileA(h, &fd))
            {
                name = fd.cFileName;
                if (name != "." && name != "..") 
                {
                    cout << name << "\n";
                }
            }

            FindClose(h);

            cout << endl;
        }
        else if (cmd == "create")
        {
           HANDLE h = CreateFileA(arg1.c_str(), GENERIC_READ | GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);

           if (h == INVALID_HANDLE_VALUE) 
           {
               DWORD err = GetLastError();
               cout << "Ошибка создания файла" << endl;
               cout << "Код Ошибки: " << err << endl;
           }
           else 
           {
               CloseHandle(h);
           }
        }
        else if (cmd == "remove") 
        {
            
            if (!DeleteFileA(arg1.c_str()))
            {
                DWORD err = GetLastError();
                cout << "Ошибка удаления файла" << endl;
                cout << "Код ошибки: " << err << endl;
            }

           //cout << "cmd: " << cmd << endl << "arg1: " << arg1 << endl << "arg2: " << arg2 << endl;
        }
        else if (cmd == "mkdir") 
        {
            if (!CreateDirectoryA(arg1.c_str(), NULL)) 
            {
                DWORD err = GetLastError();
                cout << "Ошибка создания каталога" << endl;
                cout << "Код ошибки: " << err << endl;
            }
        }
        else if (cmd == "remdir")
        {
            if (!RemoveDirectoryA(arg1.c_str())) 
            {
                DWORD err = GetLastError();
                cout << "Ошибка удаления каталога" << endl;
                cout << "Код ошибки: " << err << endl;
            }
        }
        else if (cmd == "open") 
        {
            STARTUPINFOA si;
            PROCESS_INFORMATION pi;
            ZeroMemory(&si, sizeof(si));
            ZeroMemory(&pi, sizeof(pi));
            
            si.cb = sizeof(si);

            if (CreateProcessA(arg1.c_str(), NULL, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi))
            {
                CloseHandle(pi.hProcess);
                CloseHandle(pi.hThread);
            }
            else 
            {
                DWORD err = GetLastError();
                cout << "Ошибка запуска файла" << endl;
                cout << "Код ошибки: " << err << endl;
            }

        }
        else if (cmd == "copy") 
        {
            if (!CopyFileA(arg1.c_str(), arg2.c_str(), true)) 
            {
                DWORD err = GetLastError();
                cout << "Ошибка копирования файла" << endl;
                cout << "Код ошибки: " << err << endl;
            }
        }
        else if (cmd == "move")
        {
            if (!MoveFileA(arg1.c_str(), arg2.c_str()))
            {
                DWORD err = GetLastError();
                cout << "Ошибка перемещения файла" << endl;
                cout << "Код ошибки: " << err << endl;
            }
        }
        else if (cmd == "FileCountStart") 
        {
            FileCount = 0;
            hThread = CreateThread(NULL, 0, Thread, 0, 0, &IDThread);
            Sleep(20);
            argForAsync = arg1;
            dwRet = QueueUserAPC(asyc, hThread, (ULONG_PTR)&argForAsync);
        }
        else if (cmd == "GetFileCountResult") 
        {
            cout << "Количество файлов в каталоге " << argForAsync << ": " << FileCount << endl;
            CloseHandle(hThread);
        }
        else if (comand == "0") 
        {
            exit(0);
        }
    }

}

