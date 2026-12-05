#include "microwave.h"
#include <iostream>
#include <string>

using namespace std;

string YesNo(bool Ok){
     return Ok ? "Done" : "Refused";
}

void PrintResult(bool Ok)
{
    if (Ok) cout << ">> Done\n";
    else cout << ">> Refused: conditions are not met\n";
}

bool ReadInt(int& Value)
{
    if (cin >> Value) return true;
    cin.clear();
    cin.ignore(10000, '\n');
    cout << ">> Invalid input\n";
    return false;
}

int main()
{
    cout << "=========== Частина 1. Демонстрація операторів ===========\n\n";

    MicrowaveOven TestOven;
    cout << "Піч створена конструктором за замовчуванням:\n";
    TestOven.PrintState();

    cout << "\nOven = true;   (вмикання живлення)\n";
    TestOven = true;
    TestOven.PrintState();

    cout << "\nOven <<= 320;  -> " << YesNo(TestOven <<= 320) << "\n";
    cout << "Oven <<= 500;  -> " << YesNo(TestOven <<= 500) << "  (500 Вт немає у ряді 160/320/640/800)\n";
    cout << "Oven ^= 120;   -> " << YesNo(TestOven ^= 120) << "\n";
    cout << "Oven ^= 5;     -> " << YesNo(TestOven ^= 5) << "  (менше 10 с)\n";
    cout << "Oven ^= 4000;  -> " << YesNo(TestOven ^= 4000) << "  (більше 60 хв)\n";
    TestOven.PrintState();

    cout << "\nЗапуск розігріву (метод StartHeating):\n";
    cout << "StartHeating() -> " << YesNo(TestOven.StartHeating()) << "\n";
    TestOven.PrintState();

    cout << "\nСпроба змінити потужність під час роботи випромінювача:\n";
    cout << "Oven <<= 160;  -> " << YesNo(TestOven <<= 160) << "\n";

    cout << "\nОстанній крок: вимикання живлення оператором Oven = false;\n";
    TestOven = false;
    TestOven.PrintState();

    cout << "\nПеревірка вимкненої печі (оператори не діють):\n";
    cout << "Oven <<= 640;  -> " << YesNo(TestOven <<= 640) << "\n";
    cout << "Oven ^= 60;    -> " << YesNo(TestOven ^= 60) << "\n\n";

    MicrowaveOven A;
    cout << "A за замовчуванням:" << endl;
    A.PrintState();

    MicrowaveOven B(MODE_GRILL, 320, 120);
    cout << "B: ініціалізації (GRILL, 320 W, 120 s)"<< endl;
    B.PrintState();

    MicrowaveOven C(MODE_MICROWAVE, 500, 5);
    cout << "C: ініціалізація з поганими даними (500 W, 5 s)" << endl;
    C.PrintState();

    MicrowaveOven D = B;
    cout << "D: копія B" << endl;
    D.PrintState();

    D.SetTimer(600);
    cout << "Після D.SetTimer (600): B.Timer = " << B.GetTimer() << ", D.Timer = " << D.GetTimer() << endl;

    MicrowaveOven Oven;

    char key;
    do
    {
        Oven.PrintState();
        cout << "\n[1] Power on          [0] Power off\n";
        cout << "[2] Select mode       [3] Set microwave power\n";
        cout << "[4] Set timer         [5] Start heating\n";
        cout << "[6] Open door         [7] Close door\n";
        cout << "[8] Finish heating    [e] Exit\n";
        cout << "> ";
        cin >> key;

        switch (key)
        {
            case '1':
                Oven.TurnOn();
                break;
            case '0':
                Oven.TurnOff();
                break;
            case '2':
            {
                int m;
                cout << "Mode (0 - microwave, 1 - grill): ";
                if (ReadInt(m)) PrintResult(Oven.SelectMode(m));
                break;
            }
            case '3':
            {
                int w;
                cout << "Power (160, 320, 640, 800): ";
                if (ReadInt(w)) PrintResult(Oven.SetMicroPower(w));
                break;
            }
            case '4':
            {
                int s;
                cout << "Timer in seconds (10 - 3600): ";
                if (ReadInt(s)) PrintResult(Oven.SetTimer(s));
                break;
            }
            case '5':
                YesNo(Oven.StartHeating());
                break;
            case '6':
                Oven.OpenDoor();
                break;
            case '7':
                Oven.CloseDoor();
                break;
            case '8':
            {
                int s;
                cout << "Seconds worked: ";
                if (ReadInt(s)) cout << ">> Energy used: " << Oven.FinishHeating() << " kWh\n";
                break;
            }
            case 'e':
                break;
            default:
                cout << ">> Unknown command\n";
        }
    } while (key != 'e');

    return 0;
}
