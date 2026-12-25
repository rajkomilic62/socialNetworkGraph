#pragma once
#include <iostream>
#include "Graf.h"
class Menu
{
private:
	Graf* mojGraf;

public:
	Menu() {
		mojGraf = nullptr;
	}
	void inicijalizacija() {
		cout << "------------------------ " << "Meni" << " -------------------------" << endl;
		cout << "-- 1. Ucitaj mrezu ------------------------------------" << endl;
		cout << "-- 2. Dodaj korisnika ---------------------------------" << endl;
		cout << "-- 3. Dodaj verovatnoce -------------------------------" << endl;
		cout << "-- 4. Ukloni korisnika --------------------------------" << endl;
		cout << "-- 5. Ukloni verovatnoce ------------------------------" << endl;
		cout << "-- 6. Ispisi mrezu ------------------------------------" << endl;
		cout << "-- 7. Obrisi mrezu ------------------------------------" << endl;
		cout << "-------------------------------------------------------" << endl;
		cout << "-- 8. Lajkuj objavu -----------------------------------" << endl;
		cout << "-- 9. Pronadji najvecu komponentu medjusobno ----------" << endl <<"----- vezanih korisnika -------------------------------" << endl;
		cout << "-- 10. Pokazi najverovatniji put izmedju dva ----------" << endl <<"----- korisnika ---------------------------------------" << endl;
		cout << "-- 11. Odredi k-tu osobu s najvecim uticajem na mrezi -" << endl;
		cout << "-------------------------------------------------------" << endl;
		cout << "-- 0. Ugasi program -----------------------------------" << endl;
		while (true) {
			int unos;
			cin >> unos;
			if (unos > -1 and unos < 12) {
				switch (unos) {
				case 0: {
					delete mojGraf;
					mojGraf = nullptr;
					return;
				}
				case 1: {
					cout << "--- Uneti ime datoteke. ---" << endl;
					string dat;
					cin >> dat;
					Graf* mreza = new Graf(dat);
					mojGraf = mreza;
					break;
				}
				case 2: {
					cout << "--- Uneti ime novog korisnika. ---" << endl;
					string novi;
					cin >> novi;
					mojGraf->dodajCvor(novi);
					break;
				}
				case 3: {
					cout << "--- Uneti imena prvog i drugog korisnika, kao i verovatnocu da se objava drugog korisnika vidi na liniji prvog. Odvojiti razmacima. ---" << endl;
					string korP, korD;
					double ver;
					cin >> korP >> korD >> ver;
					mojGraf->dodajGranu(korP, korD, ver);
					break;
				}
				case 6: {
					if (mojGraf == nullptr) {
						cout << "Nema ucitane mreze." << endl;
						break;
					}
					cout << *mojGraf << endl;
					break;
				}
				case 7: {
					delete mojGraf;
					mojGraf = nullptr;
					break;
				}
				case 8: {
					cout << "--- Uneti ime korisnika koji lajkuje objavu i ime korisnika cija objava je lajkovana. Odvojiti razmacima." << endl;
					string kor1, kor2;
					cin >> kor1 >> kor2;
					mojGraf->lajk(kor1, kor2);
					break;
				}
				case 9: {
					cout << *mojGraf->najvecaKomp() << endl;
					break;
				}
				case 10: {
					cout << "--- Uneti imena startnog i ciljnog korisnika odvojena razmacima. ---" << endl;
					string kor1, kor2;
					cin >> kor1 >> kor2;
					mojGraf->najverovatniji(kor1, kor2);
					cout << endl;
					break;
				}
				case 11: {
					cout << "--- Uneti redni broj osobe na rang-listi uticaja na mrezi. ---" << endl;
					int rb;
					cin >> rb;
					cout<<mojGraf->uticaj(rb)<<endl;
					break;
				}
				case 4: {
					cout << "--- Uneti ime korisnika za uklanjanje. ---" << endl;
					string ukl;
					cin >> ukl;
					mojGraf->ukloniCvor(ukl);
					break;
				}
				case 5: {
					cout << "--- Uneti imena prve i druge osobe ciju verovatnocu treba ukloniti. Odvojiti razmacima. ---" << endl;
					string prvi, drugi;
					cin >> prvi >> drugi;
					mojGraf->ukloniGranu(prvi, drugi);
					break;
				}
				}
			}
		}
		}
};

