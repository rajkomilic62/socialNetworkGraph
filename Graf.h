#pragma once
#include <fstream> 
#include <iomanip>
#include <iostream>
using namespace std;
class Graf
{
private:
	int brojCvorova;
	string* nizOsoba;
	double** matrica;
	string fileName;
	const int nameWidth = 12;
	int indeksiraj(string osoba) {
		for (int i = 0; i < brojCvorova; i++) {
			if (nizOsoba[i] == osoba) {
				return i;
			}
		}
		return -1;
	}
public:
	Graf(string fN) : fileName(fN) {
		ifstream dat;
		dat.open(fN);
		dat >> brojCvorova;
		matrica = new double* [brojCvorova];
		for (int i = 0; i < brojCvorova; i++) {
			matrica[i] = new double[brojCvorova] {0};
		}
		int brojGrana;
		dat >> brojGrana;
		nizOsoba = new string[brojCvorova];
		for (int i = 0; i < brojCvorova; i++) {
			dat >> nizOsoba[i];
		}
		for (int i = 0; i < brojGrana; i++) {
			string leva;
			string desna;
			dat >> leva;
			dat >> desna;
			int intL;
			int intD;
			for (int i = 0; i < brojCvorova; i++) {
				if (nizOsoba[i] == leva) {
					intL = i;
				}
				if (nizOsoba[i] == desna) {
					intD = i;
				}
			}
			dat >> matrica[intL][intD];
		}
		dat.close();
	}
	Graf(int cvorovi) :brojCvorova(cvorovi) {
		matrica = new double* [brojCvorova];
		for (int i = 0; i < brojCvorova; i++) {
			matrica[i] = new double[brojCvorova] {0};
		}
		nizOsoba = new string[brojCvorova];
	}
	void dodajCvor(string novi) {
		brojCvorova++;
		string* nizNovi = new string[brojCvorova];
		for (int i = 0; i < brojCvorova - 1; i++) {
			nizNovi[i] = nizOsoba[i];
		}
		nizNovi[brojCvorova - 1] = novi;
		delete[]nizOsoba;
		nizOsoba = nizNovi;
		int indeksT = brojCvorova - 1;
		for (int i = brojCvorova-2; i >= 0; i--) {
			if (nizOsoba[i] > novi) {
				swap(nizOsoba[i], nizOsoba[indeksT]);
				indeksT = i;
			}
			else break;
		}
		double** matricaNova = new double* [brojCvorova];
		for (int i = 0; i < brojCvorova; i++) {
			matricaNova[i] = new double[brojCvorova] {0};
		}
		for (int i = 0; i < brojCvorova - 1; i++) {
			for (int j = 0; j < brojCvorova - 1; j++) {
				/*matricaNova[i][j] = matrica[i][j];*/
				if (i < indeksT and j < indeksT)matricaNova[i][j] = matrica[i][j];
				if (i < indeksT and j >= indeksT)matricaNova[i][j+1] = matrica[i][j];
				if (i >= indeksT and j < indeksT)matricaNova[i+1][j] = matrica[i][j];
				if (i >= indeksT and j >= indeksT)matricaNova[i+1][j+1] = matrica[i][j];
			}
		}
		for (int i = 0; i < brojCvorova - 1; i++) {
			delete[]matrica[i];
		}
		delete[]matrica;
		matrica = matricaNova;
		
	}
	void ukloniCvor(string cao) {
		int indCao;
		for (int i = 0; i < brojCvorova; i++) {
			if (nizOsoba[i] == cao) {
				indCao = i;
				break;
			}
			if (i == brojCvorova - 1 && nizOsoba[i] != cao) {
				cout << "Nije pronadjena osoba s tim imenom."<<endl;
				return;
			}
		}
		brojCvorova--;
		string* nizNovi = new string[brojCvorova];
		for (int i = 0; i < brojCvorova; i++) {
			if (i < indCao)nizNovi[i] = nizOsoba[i];
			else {
				nizNovi[i] = nizOsoba[i + 1];
			}
		}
		delete[]nizOsoba;
		nizOsoba = nizNovi;
		double** matricaNova = new double* [brojCvorova];
		for (int i = 0; i < brojCvorova; i++) {
			matricaNova[i] = new double[brojCvorova] {0};
		}
		for (int i = 0; i < brojCvorova; i++) {
			for (int j = 0; j < brojCvorova; j++) {
				if (i < indCao and j < indCao)matricaNova[i][j] = matrica[i][j];
				if (i < indCao and j >= indCao)matricaNova[i][j] = matrica[i][j + 1];
				if (i >= indCao and j < indCao)matricaNova[i][j] = matrica[i + 1][j];
				if (i >= indCao and j >= indCao)matricaNova[i][j] = matrica[i + 1][j + 1];
			}
		}
		for (int i = 0; i < brojCvorova + 1; i++) {
			delete[]matrica[i];
		}
		delete[]matrica;
		matrica = matricaNova;
	}
	void dodajGranu(string osobaL, string osobaD, double vrednost) {
		int intL;
		int intD;
		for (int i = 0; i < brojCvorova; i++) {
			if (nizOsoba[i] == osobaL) {
				intL = i;
			}
			if (nizOsoba[i] == osobaD) {
				intD = i;
			}
		}
		matrica[intL][intD] = vrednost;
	}
	void ukloniGranu(string osobaL, string osobaD) {
		int intL;
		int intD;
		for (int i = 0; i < brojCvorova; i++) {
			if (nizOsoba[i] == osobaL) {
				intL = i;
			}
			if (nizOsoba[i] == osobaD) {
				intD = i;
			}
		}
		matrica[intL][intD] = 0;
	}
	friend ostream& operator<< (ostream& napolje, Graf& graf) {
		/*for (int i = 0; i < graf.brojCvorova; i++) {
			napolje << graf.nizOsoba[i] << ' ';
		}
		napolje << endl << endl;
		for (int i = 0; i < graf.brojCvorova; i++) {
			for (int j = 0; j < graf.brojCvorova; j++) {
				napolje << graf.matrica[i][j] << ' ';
			}
			napolje << endl;
		}*/
		napolje << setw(graf.nameWidth) << setfill(' ') << ' ';
		for (int i = 0; i < graf.brojCvorova; i++) {
			napolje << setw(graf.nameWidth) << setfill(' ') << graf.nizOsoba[i] << ' ';
		}
		napolje << endl;
		for (int i = 0; i < graf.brojCvorova; i++) {
			napolje << setw(graf.nameWidth) << setfill(' ') << graf.nizOsoba[i];
			for (int j = 0; j < graf.brojCvorova; j++) {
				napolje << setw(graf.nameWidth) << setfill(' ') << graf.matrica[i][j] << ' ';
			}
			napolje << endl;
		}
		return napolje;
	}
	void lajk(string osobaL, string osobaD) {
		int indL = indeksiraj(osobaL);
		int indD = indeksiraj(osobaD);
		matrica[indL][indD] += 0.1;
		/* pretpostavka: ne ide nijedan odnos preko 1.0 */
		if (matrica[indL][indD] > 1.0)matrica[indL][indD] = 1.0;
	}
	Graf* najvecaKomp() {
		bool** matricaB = new bool* [brojCvorova];
		for (int i = 0; i < brojCvorova; i++) {
			matricaB[i] = new bool[brojCvorova] {false};
		}
		for (int i = 0; i < brojCvorova; i++) {
			for (int j = 0; j < brojCvorova; j++) {
				if (i == j) {
					matricaB[i][j] = true;
				}
				else if (matrica[i][j] > 0) {
					matricaB[i][j] = true;
				}
			}
		}
		for (int k = 0; k < brojCvorova; k++) {
			for (int i = 0; i < brojCvorova; i++) {
				if (matricaB[i][k] == true) {
					for (int j = 0; j < brojCvorova; j++) {
						matricaB[i][j] = matricaB[i][j] or matricaB[k][j];
					}
				}
			}
		}
		/*for (int i = 0; i < brojCvorova; i++) {
			for (int j = 0; j < brojCvorova; j++) {
				cout << matricaB[i][j] << ' ';
			}
			cout << endl;
		}*/
		for (int i = 0; i < brojCvorova; i++) {
			for (int j = 0; j < brojCvorova; j++) {
				if (matricaB[i][j] == false or matricaB[j][i] == false) {
					matricaB[i][j] = false;
					matricaB[j][i] = false;
				}
			}
		}
		
		int maksimalniCvor = 0;
		int maksimalniBroj = 0;
		for (int i = 0; i < brojCvorova; i++) {
			int brojKeceva = 0;
			for (int j = 0; j < brojCvorova; j++) {
				if (matricaB[i][j] == true)brojKeceva++;
			}
			if (brojKeceva > maksimalniBroj) {
				maksimalniCvor = i;
				maksimalniBroj = brojKeceva;
			}
		}
		Graf* maksimalniSegment = new Graf(maksimalniBroj);
		int t = 0;
		for (int i = 0; i < maksimalniBroj; i++) {
			while (matricaB[maksimalniCvor][t] != true) {
				t++;
			}
			maksimalniSegment->nizOsoba[i] = nizOsoba[t];
			t++;
		}
		for (int i = 0; i < maksimalniBroj; i++) {
			int ind = indeksiraj(maksimalniSegment->nizOsoba[i]);
			for (int j = 0; j < maksimalniBroj; j++) {
				int ind2 = indeksiraj(maksimalniSegment->nizOsoba[j]);
				maksimalniSegment->matrica[i][j] = matrica[ind][ind2];
			}
		}
		return maksimalniSegment;
	}
	void najverovatniji(string start, string cilj) {
		int indStart = indeksiraj(start);
		int indCilj = indeksiraj(cilj);
		bool* stek = new bool[brojCvorova] {false};
		stek[indStart] = true;
		double* d = new double[brojCvorova];
		int* t = new int[brojCvorova] {-1};
		d[indStart] = 1;
		t[indStart] = indStart;
		for (int i = 0; i < brojCvorova; i++) {
			if (i == indStart)continue;
			d[i] = matrica[indStart][i];
			if (matrica[indStart][i] != 0)t[i] = indStart;
			else t[i] = -1;
		}
		int i = 0;
		double maksD = 0;
		for (int k = 0; k < brojCvorova - 1; k++) {
			maksD = 0;
			for (int j = 0; j < brojCvorova; j++) {
				if (stek[j] == true)continue;
				if (d[j] > maksD) {
					maksD = d[j];
					i = j;
				}
			}
			if (d[i] == 0)break;
			stek[i] = true;
			for (int j = 0; j < brojCvorova; j++) {
				if (stek[j] == true)continue;
				if (d[i] * matrica[i][j] > d[j]) {
					d[j] = d[i] * matrica[i][j];
					t[j] = i;
				}
			}
		}
		if (d[indCilj] == 0) {
			cout << "Nema puta izmedju " << start << " i " << cilj << "." << endl;
			delete[] stek;
			delete[] d;
			delete[] t;
			return;
		}
		int* putanja = new int[brojCvorova];
		int kapacitet = 1;
		putanja[0] = indCilj;
		while (t[indCilj] != indStart) {
			putanja[kapacitet] = t[indCilj];
			kapacitet++;
			indCilj = t[indCilj];
		}
		putanja[kapacitet] = indStart;
		for(int j=kapacitet;j>0;j--){
			cout << nizOsoba[putanja[j]] << '-' << matrica[putanja[j]][putanja[j - 1]] << " -> ";
		}
		cout << nizOsoba[putanja[0]];
	}
	string uticaj(int k) {
		double** Flojd = new double* [brojCvorova];
		for (int i = 0; i < brojCvorova; i++) {
			Flojd[i] = new double[brojCvorova];
			for (int j = 0; j < brojCvorova; j++) {
				Flojd[i][j] = matrica[i][j];
			}
		}
		for (int k = 0; k < brojCvorova; k++) {
			for (int i = 0; i < brojCvorova; i++) {
				for (int j = 0; j < brojCvorova; j++) {
					if (Flojd[i][j] < Flojd[i][k] * Flojd[k][j]) {
						Flojd[i][j] = Flojd[i][k] * Flojd[k][j];
					}
				}
			}
		}
		int* indeksi = new int[brojCvorova] {0};
		for (int i = 0; i < brojCvorova; i++) {
			indeksi[i] = i;
		}
		double* noviNiz = new double[brojCvorova] {0};
		for (int i = 0; i < brojCvorova; i++) {
			for (int j = 0; j < brojCvorova; j++) {
				noviNiz[i] += Flojd[j][i];
			}
		}
		for (int i = 0; i < brojCvorova-1; i++) {
			for (int j = 0; j < brojCvorova-i-1; j++) {
				if (noviNiz[j] > noviNiz[j + 1]) {
					swap(noviNiz[j], noviNiz[j + 1]);
					swap(indeksi[j], indeksi[j + 1]);
				}
			}
		}
		/*for (int i = 0; i < brojCvorova; i++) {
			cout << indeksi[i] << ' ';
		}
		cout << endl;*/
		return nizOsoba[indeksi[brojCvorova - k]];
	}
	~Graf() {
		if (brojCvorova == 0) return;
		for (int i = 0; i < brojCvorova; i++) {
			delete[]matrica[i];
		}
		delete[]matrica;
		delete[]nizOsoba;
		matrica = nullptr;
		nizOsoba = nullptr;
		brojCvorova = 0;
	}
};

