#include <windows.h>
#include <iostream>
#include <conio.h>

using namespace std;

volatile int n = 0;

DWORD WINAPI CounterThread(LPVOID lpParam) {
    while (true) {
        cout << "Count: " << n << endl;
        n++;
        Sleep(1000);
    }
    return 0;
}

int main() {
    setlocale(0, "rus");

    wchar_t lpszCounterTh[256] = L"C:\\Users\\st310-03\\Documents\\Vankov\\Vankov_PR9\\Vankov_PR9\\x64\\Debug\\PR_9.exe ";
    wchar_t lpsz[256] = L"";
    wchar_t lpszWord[] = L"C:\\Program Files\\Microsoft Office\\root\\Office16\\WINWORD.EXE";
    wchar_t lpszExcel[] = L"C:\\Program Files\\Microsoft Office\\root\\Office16\\EXCEL.EXE";
    wchar_t lpszPaint[] = L"C:\\WINDOWS\\system32\\mspaint.exe";
    wchar_t lpszNotepad[] = L"C:\\WINDOWS\\system32\\notepad.exe";

    STARTUPINFO si;
    ZeroMemory(&si, sizeof(STARTUPINFO));
    si.cb = sizeof(STARTUPINFO);

    HANDLE hCountThread;
    DWORD IDCountThread;
    hCountThread = CreateThread(NULL, 0, CounterThread, NULL, HANDLE_FLAG_INHERIT, &IDCountThread);
    SetHandleInformation(hCountThread, HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT);
    _itow_s((int)hCountThread, lpsz, 10);
    wcscat_s(lpszCounterTh, lpsz);

    PROCESS_INFORMATION piCount;
    CreateProcess(NULL, lpszCounterTh, NULL, NULL, TRUE, CREATE_NEW_CONSOLE, NULL, NULL, &si, &piCount);
    
    int wordCount = 0;
    int excelCount = 0;
    int noteCount = 0;
    int paintCount = 0;

    PROCESS_INFORMATION wordList[50];   
    PROCESS_INFORMATION excelList[50];  
    PROCESS_INFORMATION paintList[50];  
    PROCESS_INFORMATION noteList[50];   

    cout << "\n1 - открыть Word\n2 - открыть Excel\n3 - открыть Paint\n4 - открыть Notepad\n 5 - закрыть Word\n6 - закрыть Excel\n7 - закрыть Paint\n8 - закрыть Notepad\n9 - выход\n";

    while (true) {
        if (_kbhit()) {
            char key = _getch();

            switch (key) {
            case '1':
                if (wordCount < 50) {
                    CreateProcess(lpszWord, NULL, NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &si, &wordList[wordCount]);
                    wordCount++;
                    cout << "Word запущен" << endl;
                }
                break;

            case '2':
                if (excelCount < 50) {
                    CreateProcess(lpszExcel, NULL, NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &si, &excelList[excelCount]);
                    excelCount++;
                    cout << "Excel запущен" << endl;
                }
                break;

            case '3':
                if (paintCount < 50) {
                    CreateProcess(lpszPaint, NULL, NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &si, &paintList[paintCount]);
                    paintCount++;
                    cout << "Paint запущен" << endl;
                }
                break;

            case '4':
                if (noteCount < 50) {
                    CreateProcess(lpszNotepad, NULL, NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &si, &noteList[noteCount]);
                    noteCount++;
                    cout << "Notepad запущен" << endl;
                }
                break;

            case '5':
                if (wordCount > 0) {
                    wordCount--;
                    TerminateProcess(wordList[wordCount].hProcess, 0);
                    CloseHandle(wordList[wordCount].hProcess);
                    CloseHandle(wordList[wordCount].hThread);
                    cout << "Word закрыт" << endl;
                }
                break;

            case '6':
                if (excelCount > 0) {
                    excelCount--;
                    TerminateProcess(excelList[excelCount].hProcess, 0);
                    CloseHandle(excelList[excelCount].hProcess);
                    CloseHandle(excelList[excelCount].hThread);
                    cout << "Excel закрыт" << endl;
                }
                break;

            case '7':
                if (paintCount > 0) {
                    paintCount--;
                    TerminateProcess(paintList[paintCount].hProcess, 0);
                    CloseHandle(paintList[paintCount].hProcess);
                    CloseHandle(paintList[paintCount].hThread);
                    cout << "Paint закрыт" << endl;
                }
                break;

            case '8':
                if (noteCount > 0) {
                    noteCount--;
                    TerminateProcess(noteList[noteCount].hProcess, 0);
                    CloseHandle(noteList[noteCount].hProcess);
                    CloseHandle(noteList[noteCount].hThread);
                    cout << "Notepad закрыт" << endl;
                }
                break;

            case '9':
                CloseHandle(hCountThread);
                return 0;
            }

            Sleep(200);
        }
        Sleep(50);
    }

    return 0;
}
