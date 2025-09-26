#include <iostream>
#include <stdlib.h>
#include <time.h>
#include <exception>
#include <stdexcept>

using namespace std;

class massiv
{
	private:
    int elements;
    int *mas;
    public:
    massiv(int i):elements(i) {
		mas = new int[elements];
		for (int p=0; p<i; p++) mas[p]=rand() % 201 - 100;}
    massiv(const massiv& mas_past):elements(mas_past.elements)  {
		mas = new int[elements];
		for (int p=0; p<elements; p++) 
			mas[p]=mas_past.mas[p];
	}
	massiv (const massiv& mas_past, int data):elements(mas_past.elements+1)  {
		if ((data>100) || (data <-100))
		{
			elements = 0;
			mas = NULL;
			throw std::invalid_argument("massiv_new_element_invalid_data");
		}
		mas = new int[elements];	
		for (int p=0; p<elements-1; p++) 
			mas[p]=mas_past.mas[p];
		mas[elements-1]=data;
	}
    void vyvod()
    {
        for (int i=0; i<elements; i++)
        {
            cout << mas[i] << " ";
        }
        cout << endl;
    }
    void setmassiv(int num, int data)
    {
        if ((num>=elements) || (num<0)) throw std::out_of_range("out_of_range_setmassiv");
        if ((data>100) || (data <-100)) throw std::invalid_argument("invalid_argument_setmassiv");
        mas[num]=data;
    }

    void getmassiv(int index)
    { 	
    	if ((index>=elements) || (index<0)) throw std::out_of_range("out_of_range_getmassiv");
        cout << mas[index] << endl;
    }
    void operator +(const massiv& mas_2) {
    	if (elements!=mas_2.elements) {cout << "Неравные массивы!!!"; return;}
    	for (int i=0; i<elements; i++)
    	{
    		mas[i]+=mas_2.mas[i];
		}
	}
	void operator -(const massiv& mas_2) {
    	if (elements!=mas_2.elements) {cout << "Неравные массивы!!!"; return;}
    	for (int i=0; i<elements; i++)
    	{
    		mas[i]-=mas_2.mas[i];
		}
	}
    ~massiv(){delete[] mas;}
};

int main()
{
    srand(time(NULL));
    setlocale(LC_ALL, "rus");
    int input, num, data;
    cout << "Input input!" << endl;
	try {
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
		massiv obj3(obj2, data);
    	obj3.vyvod();
    	obj1+obj2;
    	obj1.vyvod();
    	obj1-obj2;
    	obj1.vyvod();
	}
    catch(const std::out_of_range &e)
    {
    	cout << e.what() << endl;
    	return 1;
	}
	catch(const std::invalid_argument &e)
    {
    	cout << e.what() << endl;
    	return 1;
	}
	catch(const std::bad_alloc &e)
    {
    	cout << e.what() << endl;
    	return 1;
	}
    return 0;
}


