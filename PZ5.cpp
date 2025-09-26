#include <cstdlib>
#include <iostream>
#include <fstream>
#include <string>
/* run this program using the console pauser or add your own getch, system("pause") or input loop */

struct criterias
{
	int size;
	int prize;
	int weight;
	std::string color;
};

int main(int argc, char** argv) {
	try
	{
		criterias items[500];
		std::ifstream fin("aaa.txt");
		std::string buf;
		if (!fin.is_open())
		throw std::exception();
		for (int i=0; i<500; i++)
		{fin >> buf;
		items[i].size=std::stoi(buf);
		fin >> buf;
        items[i].prize=std::stoi(buf);
		fin >> buf;
		items[i].weight=std::stoi(buf);
		fin >> buf;
		items[i].color=buf;}
		for (int i=0; i<500; i++)
		std::cout << items[i].size << " " << items[i].prize << " " << items[i].weight << " " << items[i].color << std::endl;
		fin.close();
	}
	catch(const std::exception &e)
    {
    	std::cerr << e.what() << std::endl;
    	return 1;
    }
	return 0;
}
