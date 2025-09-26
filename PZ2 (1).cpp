#include <iostream>
#include <cstdlib>
#include <ctime>
#include <exception>
#include <stdexcept>
#include <climits>
#include <typeinfo>
#include <cmath>

using namespace std;

template<typename T>
class massiv
{
	private:
    int elements;
    T *mas;
    public:
    massiv(int i):elements(i) {
    	if ((elements<=0) || (elements>=INT_MAX))
		{
			elements = 0;
			mas = NULL;
			throw std::invalid_argument("invalid_value_of_elements");
		}
		mas = new T[elements];
		T HI=100, LO=-100;
		for (int p=0; p<i; p++) mas[p]=LO + static_cast <T> (rand()) /( static_cast <T> (RAND_MAX/(HI-LO)));;}
    massiv(const massiv& mas_past):elements(mas_past.elements)  {
		mas = new T[elements];
		for (int p=0; p<elements; p++) 
			mas[p]=mas_past.mas[p];
	}
	massiv (const massiv& mas_past, T data):elements(mas_past.elements+1)  {
		if (elements>=INT_MAX)
		{
			elements = 0;
			mas = NULL;
			throw std::invalid_argument("invalid_value_of_elements");
		}
		if ((data>100) || (data <-100))
		{
			elements = 0;
			mas = NULL;
			throw std::invalid_argument("massiv_new_element_invalid_data");
		}
		mas = new T[elements];	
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
    void setmassiv(int num, T data)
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
    	if (elements!=mas_2.elements) throw std::invalid_argument("Неравные массивы!!!");
    	for (int i=0; i<elements; i++)
    	{
    		mas[i]+=mas_2.mas[i];
		}
	}
	void operator -(const massiv& mas_2) {
    	if (elements!=mas_2.elements) throw std::invalid_argument("Неравные массивы!!!");
    	for (int i=0; i<elements; i++)
    	{
    		mas[i]-=mas_2.mas[i];
		}
	}
	friend std::ostream& operator << (ostream& out, const massiv& mass)
	{
		for (int i=0; i<mass.elements; i++)
		out << mass.mas[i] << " ";
		return out;
	}
	massiv& operator= (const massiv& mass)
	{
		if (this==&mass)
		return *this;
		if (mas) delete[] mas;
		elements=mass.elements;
		mas=new T[elements];
		for (int i=0; i<elements; i++)
		mas[i]=mass.mas[i];
		return *this;
	}
	friend float rasstoyanie (const massiv& mas1, const massiv& mas2)
	{
		if (typeid(T) != typeid(int))
		throw std::invalid_argument("std::bad_typeid - Массивы не типа int");
		if (mas1.elements!=mas2.elements) throw std::invalid_argument("Неравные массивы!!!");
		float ans=0;
		for (int i=0; i<mas1.elements; i++)
		ans+=(mas2.mas[i]-mas1.mas[i])*(mas2.mas[i]-mas1.mas[i]);
		ans=sqrt(ans);
		return ans;
	}
    ~massiv(){delete[] mas;}
};

	
int main()
{
    srand(time(NULL));
    setlocale(LC_ALL, "rus");
    int input, num, data;
    cout << "Введите количество элементов массива: " << endl;
	try {
    	cin >> input;
    	if(!cin) throw std::invalid_argument("invalid_argument");
    	massiv<int> obj1(input);
    	obj1.vyvod();
    	cout << "Сеттер:" << endl;
    	cin >> num >> data;
    	if(!cin) throw std::invalid_argument("invalid_argument");
    	obj1.setmassiv(num, data);
		cout << "Геттер:" << endl;
		cin >> num;
    	obj1.getmassiv(num);
    	cout << "Оператор присваивания" << endl;
    	massiv<int> obj2=obj1;
    	obj2.vyvod();
    	cout << "Новый элемент: " << endl;
    	cin >> data;
		massiv<int> obj3(obj2, data);
    	obj3.vyvod();
    	obj1+obj2;
    	obj1.vyvod();
    	obj1-obj2;
    	obj1.vyvod();
    	massiv<int> obj4(input);
    	cout << "Новый массив для последней функции: " << obj4 << endl;
    	float a;
		a=rasstoyanie (obj1, obj4);
		cout << a << endl;
		massiv<double> test1(input), test2(input);
		float b=rasstoyanie(test1, test2);
		cout << b << endl;
	}
    catch(const std::exception &e)
    {
    	cerr << e.what() << endl;
    	return 1;
	}
	catch(int error)
	{
		cerr << "Error №" << error << endl;
		return error;
	}
	catch(...)
	{
		cerr << "Undetermined error" << endl;
		return 404;
	}
    return 0;
}


