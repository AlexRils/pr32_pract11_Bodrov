// Pract11_Bodrov_pr32.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <Windows.h>
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>


struct Robot {

    int id;

    int energy;

    int points;

    std::string state;

};


struct RobotData {

    Robot* robot;

    int* test;

};



void GoTestRobot(Robot* robot, int test) {

    if (test == 1) {

        if (robot->energy < 10) {
           
            std::cout << "Робот номер " << robot->id << " пропускает испытание из за нехватки энергии" << std::endl;
            return;
        }

        std::cout << "Робот номер " << robot->id << " Проходит препядствие" << std::endl;

        Sleep(3000);

        robot->energy -= 10;
        robot->points += 15;

        std::cout << std::endl;

    }
    else if (test == 2) {



        if (robot->energy < 20) {
            std::cout << "Робот номер " << robot->id << " пропускает испытание из за нехватки энергии" << std::endl;
            return;
        }

        std::cout << "Робот номер " << robot->id << " проходит спринт" << std::endl;


        Sleep(4000);

        robot->energy -= 20;
        robot->points += 30;

        std::cout << std::endl;

    } 
    else if (test == 3) {
        
        srand(time(NULL));

        std::cout << "Робот номер " << robot->id << " проходит подхарядку" << std::endl;

        int timerand = 1 + rand() % 5;

        Sleep(timerand * 1000);

        robot->energy += timerand * 10;

        if (robot->energy > 100) {

            robot->energy = 100;

        }


        std::cout << std::endl;

    }
    else if (test == 4) {

        if (robot->energy < 60) {
            std::cout << "Робот номер " << robot->id << " пропускает испытание из за нехватки энергии " << std::endl;
            return;
        }

        std::cout << "Робот номер " << robot->id << " Проходит марафон " << std::endl;

        Sleep(10000);

        robot->energy -= 60;
        robot->points += 55;

        std::cout << std::endl;

    }

    std::cout << "Робот номер " << robot->id << " Энергия: " << robot->energy << " Очки: " << robot->points << " Статус: " << robot->state << std::endl;


    std::cout << std::endl;

}


DWORD WINAPI RobotPotok(LPVOID Param) {

    RobotData* robotdata = (RobotData*)Param;

    Robot* robot = robotdata->robot;

    int* test = robotdata->test;

    for (int i = 0; i < 8; i++) {

        GoTestRobot(robot, test[i]);

        Sleep((1 + rand() % 3) * 1000);

    }

    robot->state = "Завершил испытания";

    std::cout << std::endl;

    return 0;

}



int main()
{
    setlocale(LC_ALL, "Russian");

    std::cout << "ЛЕГИОН РОБОТОВ" << std::endl;
    std::cout << "Выберите сколько роботов пойдут на проверку (3-10)" << std::endl;

    int colvo = 0;

    std::cin >> colvo;

    if (colvo > 10 || colvo < 3) {

        std::cout << "столько роботов ввести нельзя! " << std::endl;

        return 0;

    }
    else {

        Robot robot[10];

        int test[8];


        for (int i = 0; i < colvo; i++) {

            robot[i].id = i + 1;

            robot[i].energy = 60;

            robot[i].points = 0;

            robot[i].state = "Работает";

        }

        std::ifstream file("arena.dat", std::ios::binary);

        if (!file.is_open()) {

            std::cout << "не удалось открыть файл с тестами" << std::endl;

            return 0;

        }

        for (int i = 0; i < 8; i++) {

            file.read((char*)&test[i], sizeof(int));

        }

        file.close();


        RobotData data[10];

        HANDLE thread[10];

        for (int i = 0; i < colvo; i++) {

            data[i].robot = &robot[i];

            data[i].test = test;

            thread[i] = CreateThread(NULL, 0, RobotPotok, &data[i], 0, NULL);
            
        }

        int chek;

        int robotnum;

        while (true) {

            std::cout << "Управление:" << std::endl;
            std::cout << "1 Приостановить робота" << std::endl;
            std::cout << "2 Возобновить робота" << std::endl;
            std::cout << "3 Выход" << std::endl;

            std::cin >> chek;

            if (chek == 3) {
                break;
            }

            if (chek != 1 && chek !=2) {

                std::cout << "Такой команды нет" << std::endl;
                continue;
            }

            std::cout << "Введите номер робота = ";

            std::cin >> robotnum;

            if (robotnum < 1 || robotnum > colvo) {

                std::cout << "Такого робота нету" << std::endl;
                continue;
            }

            if (chek == 1) {

                SuspendThread(thread[robotnum - 1]);

                robot[robotnum - 1].state = "Робот приостановлен";

            }
            else if (chek == 2) {

                ResumeThread(thread[robotnum - 1]);

                robot[robotnum - 1].state = "Работает";

            }


        }



        for (int i = 0; i < colvo; i++) {

            WaitForSingleObject(thread[i], INFINITE);

            CloseHandle(thread[i]);

        }

        std::cout << "все роботы завершили тесты" << std::endl;

        std::cout << std::endl;

        std::cout << "Результаты:" << std::endl;

        for (int i = 0; i < colvo - 1; i++) {


            for (int j = 0; j < colvo - 1 - i; j++) {

                if (robot[j].points < robot[j + 1].points) {

                    Robot temp = robot[j];

                    robot[j] = robot[j + 1];

                    robot[j + 1] = temp;

                }

            }


        }

        for (int i = 0; i < colvo; i++) {

            std::cout<< "Место " << i+1 << " Робот номер " << robot[i].id
                << " Энергия: " << robot[i].energy << " Очки: " << robot[i].points <<
                " Статус: " << robot[i].state << std::endl;

        }

        int maxpint = robot[0].points;

        int winner = 0;

        for (int i = 0; i < colvo; i++) {

            if (robot[i].points == maxpint) {

                winner++;

            }

        }

        if (winner > 1) {

            std::cout << "Ничья, нескольок роботов набрали = " << maxpint << std::endl;

        }
        else {

            std::cout << "победил = " << robot[0].id << " его результат " << robot[0].points << std::endl;

        }








    }




}


