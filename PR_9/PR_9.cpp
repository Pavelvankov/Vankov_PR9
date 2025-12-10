#include <iostream>
#include <Windows.h>
#include <conio.h>
using namespace std;

int main(int argc, char* argv[])
{



	setlocale(0, "rus");
	HANDLE hCountThread;
	hCountThread = (HANDLE)atoi(argv[1]);
	bool susp = false;
	while (true) {
		cout << "1 - Пауза\n";
		cout << "2 - Выход\n";
		char otv = _getch();

		if (otv == '1') {
			if (susp == false) {
				SuspendThread(hCountThread);
				susp = true;
			}
			else {
				ResumeThread(hCountThread);
				susp = false;
			}
		}
		else if (otv == '2') {
			ExitProcess(0);
		}
		system("cls");
	}
}