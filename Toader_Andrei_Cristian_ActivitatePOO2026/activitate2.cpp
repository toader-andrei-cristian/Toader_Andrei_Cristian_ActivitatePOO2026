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

	Incarcator(int putereIncarcare, float pret, const char* producator) {
		if (putereIncarcare > 0)
			this->putereIncarcare = putereIncarcare;
		else
			this->putereIncarcare = 120;

		if (pret > 0)
			this->pret = pret;
		else
			this->pret = 50.8;

		if (producator != NULL && strlen(producator) > 0) {
			this->producator = new char[strlen(producator) + 1];
			strcpy(this->producator, producator);
		}
		else {
			this->producator = new char[strlen("Samsung") + 1];
			strcpy(this->producator, "Samsung");
		}
		nrIncarcatoare++;
	}

	~Incarcator() {
		delete[] producator;
	}
};

int Incarcator::nrIncarcatoare = 0;
