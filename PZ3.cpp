#include <iostream>
#include <cstdlib>
#include <ctime>
#include <climits>
#include <chrono> // дл€ функций std::chrono
#include <exception> // дл€ std::exception

class Timer
{
private:
	// ѕсевдонимы типов, чтобы упростить доступ к вложенным типам
	using clock_t = std::chrono::steady_clock;
	using second_t = std::chrono::duration<double, std::ratio<1> >;

	std::chrono::time_point<clock_t> m_beg;

public:
	Timer() : m_beg(clock_t::now())
	{
	}

	void reset()
	{
		m_beg = clock_t::now();
	}

	double elapsed() const
	{
		return std::chrono::duration_cast<second_t>(clock_t::now() - m_beg).count();
	}
};

const char massiv_bukv[]
= { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k',
'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v',
'w', 'x', 'y', 'z' };

int sqr(int a)
{
	return a * a;
}

class hash
{
	int code = 0;
	char* str;
	int m_length = 0;
public:
	hash() : m_length(0), str(NULL) {}
	hash(int length) : m_length(length)
	{
		str = new char[m_length + 1];
		for (int i = 0; i < length; i++)
		{
			str[i] = massiv_bukv[rand() % (sizeof(massiv_bukv) / sizeof(massiv_bukv[0]))];
			code += sqr(str[i]);
		}
		str[length] = '\0';
	}

	int get_code()
	{
		return code;
	}
	std::string get_str()
	{
		return str;
	}
	hash& operator= (const hash& mass)
	{
		if (this == &mass)
			return *this;
		if (str) delete[] str;
		code = mass.code;
		m_length = mass.m_length;
		str = new char[m_length + 1];
		for (int i = 0; i < m_length; i++)
			str[i] = mass.str[i];
		str[m_length] = '\0';
		return *this;
	}
	~hash()
	{
		delete[] str;
	}
};

int main() {
	srand(time(0));
	int collisions = 0;
	int* number;
	hash mas[2000];
	Timer a;
	for (int n=3; n<=6; n++) 
	{
		number = new int[n * sqr(static_cast<int>('z'))];
			for (int i = 0; i < n * sqr(static_cast<int>('z')); i++)
				number[i] = 0;
			std::cout << "Length: " << n << std::endl;
			for (int i = 0; i < 2000; i++)
			{
				hash temp(n);
				mas[i] = temp;
				std::cout << temp.get_str() << " " << temp.get_code() << std::endl;
				++number[mas[i].get_code()];
			}
			for (int i = 0; i < n * sqr(static_cast<int>('z')); i++)
				if (number[i] > 1) ++collisions;
			std::cout << "Your program has " << collisions << " collisions\n";
			a.reset();
			for (int i = 0; i < 1999; i++)
				for (int j = i + 1; j < 2000; j++)
				{
					if (mas[i].get_str() > mas[j].get_str()) continue;
					if (mas[i].get_str() < mas[j].get_str()) continue;//std::cout << "mas[" << i <<"] < mas[" << j <<"]" << std:: endl;
					if (mas[i].get_str() == mas[j].get_str()) continue;// std::cout << "mas[" << i << "] = mas[" << j << "]" << std::endl;
				}
			std::cout << "Time taken: " << a.elapsed() << " seconds\n";
			a.reset();
			for (int i = 0; i < 1999; i++)
				for (int j = i + 1; j < 2000; j++)
				{
					if (mas[i].get_code() > mas[j].get_code()) continue;
					if (mas[i].get_code() < mas[j].get_code()) continue;//std::cout << "mas[" << i <<"] < mas[" << j <<"]" << std:: endl;
					if (mas[i].get_code() == mas[j].get_code()) continue;//std::cout << "mas[" << i <<"] = mas[" << j <<"]" << std:: endl;
				}
			std::cout << "Time taken: " << a.elapsed() << " seconds\n";
			system("pause");
			collisions = 0;
		}
	delete[] number;
	return 0;
}