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
	friend ostream& operator<<(ostream& out, const Concert& c) {
		out << "Artist: " << c.artist << endl;
		out << "Numar bilete: " << c.nrBilete << endl;
		out << "Pret bilet: " << c.pretBilet << endl;
		return out;
	}
	Concert& operator=(const Concert& c) {
		if (this != &c) {
			if (this->artist != NULL)
				delete[] this->artist;
			this->artist = new char[strlen(c.artist) + 1];
			strcpy(this->artist, c.artist);
			this->nrBilete = c.nrBilete;
			this->pretBilet = c.pretBilet;
		}
		return *this;
	}
	Concert& operator+=(int bileteNoi) {
		this->nrBilete += bileteNoi;
		return *this;
	}
	friend ofstream& operator<<(ofstream& out, const Concert& c) {
		out << c.artist << endl;
		out << c.nrBilete << endl;
		out << c.pretBilet << endl;
		return out;
	}
	explicit operator float() const {
		return this->nrBilete * this->pretBilet;
	}
};

class ConcertCaritabil : public Concert{
private:
	float procentDonat;
public:
	ConcertCaritabil(const char* artist, int nrBilete, float pretBilet,
		float procentDonat) : Concert(artist, nrBilete, pretBilet) {
		this->procentDonat = procentDonat;
	}
	float sumaDonata() const {
		float incasariTotale = (float)*this;
		return incasariTotale * (this->procentDonat / 100.0f);
	}
	friend ostream& operator<<(ostream& out, const ConcertCaritabil& cc) {
		out << (Concert)cc;
		out << "Procentul donat este: " << cc.procentDonat << "%" << endl;
		return out;
	}
};

int main() {
	Concert c1;
	Concert c2("Inna", 500, 120.5f);

	cout << c1 << endl;
	cout << c2 << endl;

	c2 += 50;
	cout << "Dupa adaugare bilete:\n" << c2 << endl;

	cout << "Incasari totale c2: " << (float)c2 << endl;

	ofstream fis("concert.txt", ios::out);
	fis << c2;
	fis.close();

	ConcertCaritabil cc("Smiley", 1000, 100.0f, 25.0f);
	cout << cc;
	cout << "Suma donata: " << cc.sumaDonata() << endl;

	return 0;
}