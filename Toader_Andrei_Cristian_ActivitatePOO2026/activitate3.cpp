#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
using namespace std;

class Tableta {
private:
	const int idTableta;
	char* model;
	int spatiuMemorie;
	float putereProcesor;
	static int contor;
public:
	Tableta():idTableta(contor++) {
		this->model = new char [strlen("Samsung")+1];
		strcpy(this->model, "Samsung");
		this->spatiuMemorie = 64;
		this->putereProcesor = 4.3;
	}
	Tableta(const char* model, int spatiuMemorie, float putereProcesor) : idTableta(contor++) {
		if (model != NULL && strlen(model) > 0) {
			this->model = new char[strlen(model) + 1];
			strcpy(this->model, model);
		}
		else {
			this->model = new char[strlen("Samsung") + 1];
			strcpy(this->model, "Samsung");
		}
		if (spatiuMemorie > 0)
			this->spatiuMemorie = spatiuMemorie;
		else
			this->spatiuMemorie = 64;
		if (putereProcesor > 0)
			this->putereProcesor = putereProcesor;
		else
			this->putereProcesor = 4.3;
	}
	Tableta(const Tableta& t) :idTableta(contor++) {
		this->model = new char[strlen(t.model) + 1];
		strcpy(this->model, t.model);
		this->spatiuMemorie = t.spatiuMemorie;
		this->putereProcesor = t.putereProcesor;
	}
	~Tableta() {
		delete[] this->model;
	}
	int getSpatiuMemorie() {
		return this->spatiuMemorie;
	}
	float getPutereProcesor() {
		return this->putereProcesor;
	}
	char* getModel() {
		return this->model;
	}
	void setSpatiuMemorie(int spatiuMemorie) {
		this->spatiuMemorie = spatiuMemorie;
	}
	void setPutereProcesor(float putereProcesor) {
		this->putereProcesor = putereProcesor;
	}
	void setModel(const char* model) {
		if (model != NULL && strlen(model) > 0) {
			delete[] this->model;
			this->model = new char[strlen(model) + 1];
			strcpy(this->model, model);
		}
	}
	Tableta& operator=(const Tableta& t) {
		if (this != &t) {
			if (this->model != NULL)
				delete[] this->model;
			this->model = new char[strlen(t.model) + 1];
			strcpy(this->model, t.model);
			this->spatiuMemorie = t.spatiuMemorie;
			this->putereProcesor = t.putereProcesor;
		}
		return *this;
	}
	friend ostream& operator<<(ostream& out, const Tableta& t) {
		out << "ID: " << t.idTableta << " - ";
		out << "Model: " << t.model << " - ";
		out << "Spatiu memorie: " << t.spatiuMemorie << " - ";
		out << "Putere procesor: " << t.putereProcesor << endl;
		return out;
	}
	bool poateFiInstalata(int spatiuNecesar) {
		if (spatiuNecesar <= this->spatiuMemorie)
			return true;
		else return false;
	}
	bool operator>(const Tableta& t) {
		return this->putereProcesor > t.putereProcesor;
	}
	Tableta operator+(const Tableta& t) {
		Tableta result = *this;
		result.spatiuMemorie = this->spatiuMemorie + t.spatiuMemorie;
		return result;
	}
	friend ofstream& operator<<(ofstream& out, const Tableta& t) {
		out << t.model << endl;
		out << t.spatiuMemorie << endl;
		out << t.putereProcesor << endl;
		return out;
	}
	friend ifstream& operator>>(ifstream& in, Tableta& t) {
		char buffer[100];
		in >> buffer;
		if (t.model != NULL) {
			delete[] t.model;
		}
		t.model = new char[strlen(buffer) + 1];
		strcpy(t.model, buffer);
		in >> t.spatiuMemorie;
		in >> t.putereProcesor;
		return in;
	}
	void scrieInFisierBinar(ofstream& fis) {
		int n;
		n = strlen(this->model);
		fis.write((char*)&n, sizeof(int));
		for (int i = 0; i < n; i++)
			fis.write((char*)&this->model[i], sizeof(char));
		fis.write((char*)&this->spatiuMemorie, sizeof(this->spatiuMemorie));
		fis.write((char*)&this->putereProcesor, sizeof(this->putereProcesor));
	}
	void citireDinFisierBinar(ifstream& fis) {
		int n = 0;
		fis.read((char*)&n, sizeof(int));
		if (this->model != NULL)
			delete[] this->model;
		this->model = new char[n + 1];
		for (int i = 0; i < n; i++)
			fis.read((char*)&this->model[i], sizeof(char));
		this->model[n] = '\0';
		fis.read((char*)&this->spatiuMemorie, sizeof(this->spatiuMemorie));
		fis.read((char*)&this->putereProcesor, sizeof(this->putereProcesor));
	}
};

class TabletaGrafica :public Tableta {
	int nivelPresiune;
	bool areStylus;
public:
	TabletaGrafica() :Tableta() {
		this->nivelPresiune = 4;
		this->areStylus = true;
	}
	TabletaGrafica(int nivelPresiune, bool areStylus) :Tableta("Samsung", 128, 4.9) {
		this->nivelPresiune = nivelPresiune;
		this->areStylus = areStylus;
	}
	TabletaGrafica(const TabletaGrafica& tg) :Tableta(tg) {
		this->nivelPresiune = tg.nivelPresiune;
		this->areStylus = tg.areStylus;
	}
	TabletaGrafica(const char* model, int spatiuMemorie, float putereProcesor, int nivelPresiune, bool areStylus)
		: Tableta(model, spatiuMemorie, putereProcesor) {
		this->nivelPresiune = nivelPresiune;
		this->areStylus = areStylus;
	}
	~TabletaGrafica() {
	}
	TabletaGrafica& operator=(const TabletaGrafica& tg) {
		if (this != &tg) {
			Tableta::operator=(tg);
			this->nivelPresiune = tg.nivelPresiune;
			this->areStylus = tg.areStylus;
		}
		return *this;
	}
	friend ostream& operator<<(ostream& out, const TabletaGrafica& tg){
		out << (Tableta)tg;
		out << "Nivel presiune: " << tg.nivelPresiune << endl;
		out << "Are stylus? " << tg.areStylus << endl;
		out << endl;
		return out;
	}
};

int Tableta::contor = 0;