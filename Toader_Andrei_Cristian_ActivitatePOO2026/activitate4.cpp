#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
using namespace std;

class Concert {
protected:
	char* artist;
	int nrBilete;
	float pretBilet;
public:
	Concert() {
		this->artist = new char[strlen("Pitbull") + 1];
		strcpy(this->artist, "Pitbull");
		this->nrBilete = 1000;
		this->pretBilet = 45.5;
	}
	Concert(const char* artist, int nrBilete, float pretBilet){
		this->artist = new char[strlen(artist) + 1];
		strcpy(this->artist, artist);
		this->nrBilete = nrBilete;
		this->pretBilet = pretBilet;
	}
	~Concert(){
		delete[] this->artist;
		}
	Concert(const Concert& c)
	{
		this->artist = new char[strlen(c.artist) + 1];
		strcpy(this->artist, c.artist);
		this->nrBilete = c.nrBilete;
		this->pretBilet = c.pretBilet;
	}
};