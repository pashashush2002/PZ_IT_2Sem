#include <iostream>
#include <stdlib.h>
#include <time.h>

using namespace std;

class massiv
{
private:
    int elements;
    int* mas;
public:
    massiv(int i) :elements(i) {
        mas = new int[elements];
        for (int p = 0; p < i; p++) mas[p] = rand() % 201 - 100;
    }
    massiv(const massiv& mas_past) :elements(mas_past.elements) {
        mas = new int[elements];
        for (int p = 0; p < elements; p++)
            mas[p] = mas_past.mas[p];
    }
    massiv(const massiv& mas_past, int data) :elements(mas_past.elements + 1) {
        mas = new int[elements];
        for (int p = 0; p < elements - 1; p++)
            mas[p] = mas_past.mas[p];
        mas[elements - 1] = data;
    }
    /*void add_new_element (massiv& mas_past, int data) {
        elements=mas_past.elements+1;
        mas[elements]=data;
    }*/
    void vyvod()
    {
        for (int i = 0; i < elements; i++)
        {
            cout << mas[i] << " ";
        }
        cout << endl;
    }
    void setmassiv(int num, int data)
    {
        if ((num >= elements) || (num < 0)) { cout << "Выход за границы массива!!!" << endl; return; }
        if ((data > 100) || (data < -100)) { cout << "Некорректное значение!!!" << endl; return; }
        mas[num] = data;
    }

    void getmassiv(int index)
    {
        if ((index >= elements) || (index < 0)) { cout << "Выход за границы массива!!!" << endl; return; }
        cout << mas[index] << endl;
    }
    int* operator +(const massiv& mas_1) {
        if (mas_1.elements != elements) { cout << "Неравные массивы!!!"; return nullptr; }
        for (int i = 0; i < elements; i++)
        {
            mas[i] = mas[i] + mas_1.mas[i];
        }
        //return mas;
    }
    int* operator -(const massiv& mas_1) {
        if (mas_1.elements != elements) { cout << "Неравные массивы!!!"; return nullptr; }
        for (int i = 0; i < elements; i++)
        {
            mas[i] = mas[i] - mas_1.mas[i];
        }
        //return mas;
    }
    ~massiv() { delete[] mas; }
};

int main()
{
    srand(time(0));
    setlocale(LC_ALL, "rus");
    int input, num, data;
    cout << "Input input!" << endl;
    cin >> input;
    massiv obj1(input);
    obj1.vyvod();
    cout << "Сеттер:" << endl;
    cin >> num >> data;
    obj1.setmassiv(num, data);
    cout << "Геттер:" << endl;
    cin >> num;
    obj1.getmassiv(num);
    cout << "Копирование" << endl;
    massiv obj2(obj1);
    obj2.vyvod();
    cout << "Новый элемент: " << endl;
    cin >> data;
    if ((data > 100) || (data < -100))
        cout << "Некорректное значение!!!" << endl;
    else {
        massiv obj3(obj2, data);
        obj3.vyvod();
    }
    obj1 + obj2;
    obj1.vyvod();
    obj1 - obj2;
    obj1.vyvod();
    return 0;
}
