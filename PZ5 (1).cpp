// ConsoleApplication1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
// Организация Microsoft (и/или её части, в т. ч. дочерние компании) приостановили по меньшей мере часть своей деятельности на территории РФ, РБ, ДНР, ЛНР, Южной Осетии, Абхазии и Приднестровья (последние пять государств не признаны США и РБ, последнее также Россией).
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <sstream>
#include <vector>
using namespace std;

class RealtorOffice
{
public:
    int size;
    int price;
    int weight;
    std::string color;
};

void search_by_size(vector<RealtorOffice>v, vector<RealtorOffice>& res, int minSize, int maxSize) {
    for (int i = 0; i < v.size(); i++)
        if (v[i].size >= minSize && v[i].size <= maxSize) res.push_back(v[i]);
}

void search_by_price(vector<RealtorOffice>v, vector<RealtorOffice>& res, int minPrice, int maxPrice) {
    for (int i = 0; i < v.size(); i++)
        if (v[i].price >= minPrice && v[i].price <= maxPrice) res.push_back(v[i]);
}

void search_by_weight(vector<RealtorOffice>v, vector<RealtorOffice>& res, int minWeight, int maxWeight) {
    for (int i = 0; i < v.size(); i++)
        if (v[i].weight >= minWeight && v[i].weight <= maxWeight) res.push_back(v[i]);
}

void search_by_color(vector<RealtorOffice>v, vector<RealtorOffice>& res, std::string color) {
    for (int i = 0; i < v.size(); i++)
        if (v[i].color == color) res.push_back(v[i]);
}

void print(RealtorOffice& obj)
{
    cout << "Size: " << obj.size << "\nPrice: " << obj.price << "\nWeight: " << obj.weight << "\nColor: " << obj.color << "\n\n" << endl;
}



int menu()
{
    cout << ":::Menu:::\n\n";
    int choice;
    cout << "0. Exit" << endl
        << "1. All goods" << endl
        << "2. Search by size" << endl
        << "3. Search by price" << endl
        << "4. Search by weight" << endl
        << "5. Search by color" << endl
        << "Your choice ->";
    std::cin >> choice;
    system("cls");
    return choice;
}

void output(vector<RealtorOffice>& v)
{
    ifstream file_obj;
    file_obj.open("Input.txt");

    RealtorOffice obj;
    for (string s; getline(file_obj, s);)
    {
        stringstream stream(s);
        stream >> obj.size;
        stream >> obj.price;
        stream >> obj.weight;
        stream >> obj.color;
        v.push_back(obj);
    }
}


int main()
{

    vector<RealtorOffice> v;
    vector<RealtorOffice> res;

    int choice, min, max;
    string color;
    bool y;
    output(v);
    do
    {
        choice = menu();
        switch (choice)
        {
        case 0: cout << "BYE!" << endl;
            break;
        case 1: //print(v);
            system("pause");
            system("cls");
            break;
        case 2:
            cout << endl << "Min size? ";
            std::cin >> min;
            cout << endl << "Max size? ";
            std::cin >> max;
            res.clear();
            search_by_size(v, res, min, max);
            if (res.size() == 0) cout << "Not found!";
            else {
                for (int i = 0; i < res.size(); i++) cout << endl <<
                    res[i].size << " " << res[i].price << " " <<
                    res[i].weight << " " << res[i].color;
            }
            cout << endl;
            system("pause");
            system("cls");
            cout << "Reset???";
            cin >> y;
            cout << endl;
            if (y == true)
            {
                v.clear();
                output(v);
            }
            else
            {
                v.clear();
                for (int i = 0; i < res.size(); i++)
                    v.push_back(res[i]);
            }
            system("cls");
            break;
        case 3:
            cout << endl << "Min price? ";
            std::cin >> min;
            cout << endl << "Max price? ";
            std::cin >> max;
            res.clear();
            search_by_price(v, res, min, max);
            if (res.size() == 0) cout << "Not found!";
            else {
                for (int i = 0; i < res.size(); i++) cout << endl <<
                    res[i].size << " " << res[i].price << " " <<
                    res[i].weight << " " << res[i].color;
            }
            cout << endl;
            system("pause");
            system("cls");
            cout << "Reset???";
            cin >> y;
            cout << endl;
            if (y == true)
            {
                v.clear();
                output(v);
            }
            else
            {
                v.clear();
                for (int i = 0; i < res.size(); i++)
                    v.push_back(res[i]);
            }
            system("cls");
            break;
        case 4:
            cout << endl << "Min weight? ";
            std::cin >> min;
            cout << endl << "Max weight? ";
            std::cin >> max;
            res.clear();
            search_by_weight(v, res, min, max);
            if (res.size() == 0) cout << "Not found!";
            else {
                for (int i = 0; i < res.size(); i++) cout << endl <<
                    res[i].size << " " << res[i].price << " " <<
                    res[i].weight << " " << res[i].color;
            }
            cout << endl;
            system("pause");
            system("cls");
            cout << "Reset???";
            cin >> y;
            cout << endl;
            if (y == true)
            {
                v.clear();
                output(v);
            }
            else
            {
                v.clear();
                for (int i = 0; i < res.size(); i++)
                    v.push_back(res[i]);
            }
            system("cls");
            break;
        case 5:
            cout << endl << "Color? ";
            std::cin >> color;
            res.clear();
            search_by_color(v, res, color);
            if (res.size() == 0) cout << "Not found!";
            else {
                for (int i = 0; i < res.size(); i++) cout << endl <<
                    res[i].size << " " << res[i].price << " " <<
                    res[i].weight << " " << res[i].color;
            }
            cout << endl;
            system("pause");
            system("cls");
            cout << "Reset???";
            cin >> y;
            cout << endl;
            if (y == true)
            {
                v.clear();
                output(v);
            }
            else
            {
                v.clear();
                for (int i = 0; i < res.size(); i++)
                    v.push_back(res[i]);
            }
            system("cls");
            break;
        }
    } while (choice != 0);

    std::cin.get();
    return 0;
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.