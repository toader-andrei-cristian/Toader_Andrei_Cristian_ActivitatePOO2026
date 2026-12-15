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

	Incarcator(const Incarcator& i) {
		this->pret = i.pret;
		this->putereIncarcare = i.putereIncarcare;
		this->producator = new char[strlen(i.producator) + 1];
		strcpy(this->producator, i.producator);
		nrIncarcatoare++;
	}

	float getPret() {
		return this->pret;
	}

	int getPutereIncarcare() {
		return this->putereIncarcare;
	}

	char* getProducator() {
		return this->producator;
	}

	void setPret(float pret) {
		this->pret = pret;
	}

	void setPutereIncarcare(int putereIncarcare) {
		this->putereIncarcare = putereIncarcare;
	}

	void setProducator(const char* producator) {
		delete[] this->producator;
		this->producator = new char[strlen(producator) + 1];
		strcpy(this->producator, producator);
	}

	Incarcator& operator=(const Incarcator& i) {
		if (this != &i) {
			this->pret = i.pret;
			this->putereIncarcare = i.putereIncarcare;
			if (this->producator != NULL)
				delete[] this->producator;
			this->producator = new char[strlen(i.producator) + 1];
			strcpy_s(producator, strlen(i.producator) + 1, i.producator);
		}
		return *this;
	}

	friend ostream& operator<<(ostream& out, const Incarcator& actual) {
		out << "Numar incarcatoare: " << actual.nrIncarcatoare << "; ";
		out << "Pret: " << actual.pret << "; ";
		out << "Putere incarcare: " << actual.putereIncarcare << "; ";
		out << "Producator: " << actual.producator << "; ";
		out << endl;
		return out;
	}

	float getPretFinal(int tva) {
		return this->pret + (tva/100.0)*this->pret;
	}

	operator int() {
		return this->putereIncarcare;
	}

	bool operator>(const Incarcator& i) {
		return this->pret > i.pret;
	}

	friend istream& operator>>(istream& in, Incarcator& actual) {
		cout << "Pret: ";
		in >> actual.pret;
		cout << "Putere incarcare: ";
		in >> actual.putereIncarcare;
		cout << "Producator: ";
		char buffer[100];
		in >> buffer;
		if (actual.producator != NULL)
			delete[] actual.producator;
		actual.producator = new char[strlen(buffer) + 1];
		strcpy(actual.producator, buffer);
		return in;
	}

	Incarcator operator+(float crestere) {
		Incarcator result = *this;
		result.pret = this->pret + crestere;
		return result;
	}

	friend Incarcator operator+(float crestere, Incarcator i) {
		Incarcator result = i;
		result.pret = i.pret + crestere;
		return result;
	}

	bool operator==(Incarcator i) {
		if (this->pret != i.pret)
			return false;
		if (this->putereIncarcare != i.putereIncarcare)
			return false;
		if (strcmp(this->producator, i.producator) != 0)
			return false;

		return true;
	}

	Incarcator operator--(int) {
		Incarcator copie = *this;
		this->pret--;
		return copie;
	}

	Incarcator& operator--() {
		this->pret--;
		return *this;
	}

	Incarcator operator++(int) {
		Incarcator copie = *this;
		this->pret++;
		return copie;
	}

	Incarcator& operator++() {
		this->pret++;
		return *this;
	}

	bool operator!() {
		return this->pret == 0;
	}

	float operator()(int discount) {
		return this->pret - (discount / 100.0) * this->pret;
	}

	friend ofstream& operator<<(ofstream& out, const Incarcator& actual) {
		out << actual.pret << endl;
		out << actual.putereIncarcare << endl;
		out << actual.producator << endl;
		return out;
	}

	friend ifstream& operator>>(ifstream& in, Incarcator& actual) {
		in >> actual.pret;
		in >> actual.putereIncarcare;
		char buffer[100];
		in >> buffer;
		if (actual.producator != NULL)
			delete[] actual.producator;
		actual.producator = new char[strlen(buffer) + 1];
		strcpy(actual.producator, buffer);
		return in;
	}

	void scrieInFisierBinar(fstream& fis)
	{
		fis.write((char*)&this->pret, sizeof(this->pret));
		fis.write((char*)&this->putereIncarcare, sizeof(this->putereIncarcare));
		int n;
		n = strlen(this->producator);
		fis.write((char*)&n, sizeof(int));
		for (int i = 0; i < n; i++)
			fis.write((char*)&this->producator[i], sizeof(char));
	}

	void citireDinFisierBinar(fstream& fis) {
		fis.read((char*)&this->pret, sizeof(this->pret));
		fis.read((char*)&this->putereIncarcare, sizeof(this->putereIncarcare));
		int n;
		n = 0;
		fis.read((char*)&n, sizeof(n));
		if (this->producator != NULL)
			delete[] this->producator;
		this->producator = new char[n + 1];
		for (int i = 0; i < n; i++)
		{
			fis.read((char*)&this->producator[i], sizeof(char));
		}
		this->producator[n] = '\0';
	}
};

int Incarcator::nrIncarcatoare = 0;

class IncarcatorWireless :public Incarcator {
	float distantaMaxima;
public:
	IncarcatorWireless() :Incarcator() {
		this->distantaMaxima = 14.2;
	}
	IncarcatorWireless(float distantaMaxima) :Incarcator(25, 70.5, "Microsoft") {
		this->distantaMaxima = distantaMaxima;
	}
	IncarcatorWireless(const IncarcatorWireless& iw) :Incarcator(iw) {
		this->distantaMaxima = iw.distantaMaxima;
	}
	IncarcatorWireless& operator=(const IncarcatorWireless& iw) {
		if (this != &iw) {
			(Incarcator)*this = (Incarcator)iw;
			this->distantaMaxima = iw.distantaMaxima;
		}
		return *this;
	}
	~IncarcatorWireless() {

	}
	friend ostream& operator<<(ostream& out, const IncarcatorWireless& iw)
	{
		out << (Incarcator)iw;
		out << "Distanta maxima: " << iw.distantaMaxima << endl;
		out << endl;
		return out;
	}
};

int main() {
	/*Incarcator i1;
	Incarcator i2(120, 52.3, "Sony");
	Incarcator i3 = i1;
	i3 = i2;

	cin >> i1;
	cout << i2;

	i1.setPret(80.5);
	i1.setPutereIncarcare(65);
	i1.setProducator("Apple");

	cout << "Pretul primului incarcator: " << i1.getPret() << endl;
	cout << "Puterea de incarcare a primului incarcator: " << i1.getPutereIncarcare() << endl;
	cout << "Producatorul primului incarcator: " << i1.getProducator() << endl;
	cout << "Pretul final pentru al doilea incarcator cu TVA 19%: " << i2.getPretFinal(19) << endl;

	int putere = i1;
	cout << "Cast implicit la int (putere): " << putere << endl;

	if (i1 > i2)
		cout << "Primul incarcator este mai scump." << endl;
	else
		cout << "Al doilea incarcator este mai scump." << endl;

	if (i1 == i3)
		cout << "Incarcatoare identice." << endl;
	else
		cout << "Incarcatoare diferite." << endl;

	Incarcator i4 = i1 + 10.5f;
	Incarcator i5 = 20.0f + i1;
	i4 = i1--;
	i4 = --i1;
	i4 = i1++;
	i4 = ++i1;
	cout << "Pretul pentru al doilea incarcator cu discount 20%: " << i2(20) << endl;
	if (!i1)
		cout << "Incarcatorul este gratuit." << endl;
	else
		cout << "Incarcatorul are pret > 0." << endl;*/

	/*Incarcator i1;

	ofstream fisier2("incarcator.txt", ios::out);
	fisier2 << i1;
	fisier2.close();

	ifstream fisier1("incarcator.txt", ios::in);
	fisier1 >> i1;
	fisier1.close();
	cout << i1;*/

	Incarcator i2;

	fstream fis1("incarcatorb.txt", ios::out | ios::binary);
	i2.scrieInFisierBinar(fis1);
	fis1.close();

	fstream fis2("incarcatorb.txt", ios::in | ios::binary);
	i2.citireDinFisierBinar(fis2);
	fis2.close();
	cout << "Citit din fisier binar: " << i2;
}