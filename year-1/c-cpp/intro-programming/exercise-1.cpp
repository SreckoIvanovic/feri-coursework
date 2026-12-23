#include <iostream>
using namespace std;
//Funkcija za izracun ocene na podlagi dosezenega odstotka
int izracunajOceno(double odstotek) {
    if(odstotek >= 90) {
        return 10; //Ocena 10 za odstotek 90% ali vec
    }
    else if(odstotek >= 80) {
        return 9; //Ocena 9 za odstotek nad 80% ali vec
    }
    else if(odstotek >= 70) {
        return 8; //Ocena 8 za odstotek 70% ali vec
    }
    else if(odstotek >= 60) {
        return 7; //Ocena 7 za odstotek 60% ali vec
    }
    else if(odstotek >= 50) {
        return 6; //Ocena 6 za odstotek 50% ali vec
    }
    else {
        return 5; //Ocena 5 za odstotek pod 50%
    }
}

//Funkcija, ki preverja, ali je predmet veljaven
bool veljavnaPredmet(string predmet) {
    return predmet=="programiranje" || predmet=="matematika" || predmet=="sodobna programska orodja" || predmet=="uvod v racunalnistvo" || predmet=="uvod v svetovni splet";
}

//Funkcija za opravljanje izpita pri predmetu "matematika"
void opravljanjeIzpitaMatematika() {
    double teoreticni, racunski, skupno;
    //Vnos odstotkov teoreticnega in racunskega dela izpita
    cout<<"Vnesite odstotek teoreticnega dela izpita (T): ";
    cin>>teoreticni;
    cout<<"Vnesite odstotek racunskega dela izpita (N): ";
    cin>>racunski;
    //Preverjanje, ce je vsak del izpita opravil mejo 30%
    if(teoreticni>=30 && racunski>=30) {
        skupno=0.5*teoreticni+0.5*racunski; //Izracun skupnega odstotka
        int ocena=izracunajOceno(skupno); //Izracun ocene na podlagi skupnega odstotka
        //Preverjanje, ali je skupni odstotek večji ali enak 50%
        if(skupno>=50) {
            cout<<"Student je opravil izpit s skupnim odstotkom: "<<skupno<<"%"<<endl<<"Koncna ocena je: "<<ocena<<endl;
        }
        else {
            cout<<"Student ni opravil izpita, ker skupni odstotek ni >=50%"<<endl;
        }
    }
    else {
        cout<<"Student ni opravil izpita, ker teoreticni ali racunski del ni >30%"<<endl;
    }
}
//Funkcija za opravljanje kolokvija pri predmetu "matematika"
void opravljanjeKolokvijaMatematika() {
    double n1, n2, t1, t2, povprecjeN, povprecjeT, skupno;
    //Vnos odstotkov za prvi in drugi kolokvij
    cout<<"Vnesite odstotek racunskega dela prvega kolokvija (N1): ";
    cin>>n1;
    cout<<"Vnesite odstotek teoreticnega dela prvega kolokvija (T1): ";
    cin>>t1;
    cout<<"Vnesite odstotek racunskega dela drugega kolokvija (N2): ";
    cin>>n2;
    cout<<"Vnesite odstotek teoreticnega dela drugega kolokvija (T2): ";
    cin>>t2;
    //Preverjanje, ce so vsi deli kolokvija opravljeni z vec kot 30%
    if(n1>=30 && n2>=30 && t1>=30 && t2>=30) {
        povprecjeN=(n1+n2)/2; //Izracun povprecja racunskih delov
        povprecjeT=(t1+t2)/2; //Izracun povprecja teoreticnih delov
        skupno=0.5*povprecjeN+0.5*povprecjeT; //Izracun skupnega odstotka
        int ocena=izracunajOceno(skupno); //Izracun ocene na podlagi skupnega odstotka
        //Preverjanje, ali je skupni odstotek vecji ali enak 50%
        if(skupno>=50) {
            cout<<"Student je opravil kolokvije s skupnim odstotkom: "<<skupno<<"%"<<endl<<"Koncna ocena je: "<<ocena<<endl;
        }
        else {
            cout<<"Student ni opravil, ker skupni odstotek ni >50%"<<endl;
        }
    }
    else {
        cout<<"Student ni opravil, ker eden od delov kolokvija ni >30%"<<endl;
    }
}
int main() {
    string predmet, nacinOpravljanja;
    double k1, k2, rv, pisniIzpit, povprecjeKolokvija;
    //Vnos imena predmeta
    cout<<"Vnesite ime predmeta (programiranje, matematika, sodobna programska orodja, uvod v racunalnistvo, uvod v svetovni splet): ";
    getline(cin, predmet);
    //Preverjanje, ce je predmet veljaven
    if(!veljavnaPredmet(predmet)) {
        cout<<"Vnesli ste neveljaven predmet!"<<endl;
        return 1;
    }
    else{
        //Vnos odstotkov za redne vaje
        cout<<"Vnesite odstotek za redne vaje (RV): ";
        cin>>rv;
        //Preverjanje, ali so redne vaje opravljene (mora biti ≥ 50%)
        if(rv<50) {
            cout<<"Student ni opravil, ker redne vaje niso >=50%!"<<endl;
            return 1;
        }
        //Vnos odstotkov za prvi in drugi kolokvij
        cout<<"Vnesite odstotek za prvi kolokvij (K1): ";
        cin>>k1;
        cout<<"Vnesite odstotek za drugi kolokvij (K2): ";
        cin>>k2;
        //Preverjanje, ce sta oba kolokvija opravljena z vec kot 35%
        if(k1>=35 && k2>=35) {
            povprecjeKolokvija=(k1+k2)/2; // Izračun povprecja kolokvijev
            cout<<"Povprecje kolokvija: "<<povprecjeKolokvija<<"%"<<endl;
            //Izracun koncnega odstotka in ocene
            double skupniOdstotek=(povprecjeKolokvija+rv)/2;
            cout<<"Skupni odstotek: "<<skupniOdstotek<<"%"<<endl;
            int ocena=izracunajOceno(skupniOdstotek);
            cout<<"Ocena: "<<ocena<<endl;
        }
        else {
            cout<<"Student ni opravil, ker eden ali oba kolokvija nista >=35%!"<<endl;
            //Ce kolokviji niso opravljeni, vnos odstotka za izpit
            cout<<"Vnesite odstotek za izpit: ";
            cin>>pisniIzpit;
            //Preverjanje, ce sta redne vaje in izpit opravljena
            if(pisniIzpit>=50 && rv>=50) {
                double skupniOdstotek=(pisniIzpit+rv)/2;
                int ocena=izracunajOceno(skupniOdstotek); //Izracun ocene
                cout<<"Skupni odstotek: "<<skupniOdstotek<<"%"<<endl;
                cout<<"Ocena: "<<ocena<<endl;
            }
        }
        return 0;
    }
}