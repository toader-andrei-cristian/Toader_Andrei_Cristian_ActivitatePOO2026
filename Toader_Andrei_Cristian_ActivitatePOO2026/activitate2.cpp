#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
using namespace std;

class Incarcator {
private:
	static int nrIncarcatoare;
	int putereIncarcare;
	float pret;
	char* producator;
public:
	Incarcator() {
		this->putereIncarcare = 120;
		this->pret = 50.8;
		this->producator = new char[strlen("Samsung") + 1];
		strcpy_s(producator, strlen("Samsung") + 1, "Samsung");
		nrIncarcatoare++;
	}

};

int Incarcator::nrIncarcatoare = 0;
