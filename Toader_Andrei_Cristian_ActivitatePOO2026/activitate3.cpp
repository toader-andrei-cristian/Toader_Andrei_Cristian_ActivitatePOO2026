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
};

int Tableta::contor = 0;