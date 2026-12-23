#include <iostream>
#include <cmath>
using namespace std;
int main() {
    int izbira;
    do {
        cout<<"\n Izberite geometrijski lik:\n";
        cout<<"1. Kvadrat"<<endl;
        cout<<"2. Trikotnik"<<endl;
        cout<<"3. Krog"<<endl;
        cout<<"4. Elipsa"<<endl;
        cout<<"5. Deltoid"<<endl;
        cout<<"6. Trapez"<<endl;
        cout<<"7. Paralelogram"<<endl;
        cin>>izbira;
        if(izbira==1) {
            //Kvadrat
            double a;
            double povrsina;
            double obseg;
            cout<<"Vnesite dolzino stranice kvadrata: ";
            cin>>a;
            povrsina=a*a;
            obseg=4*a;
            cout<<"Povrsina kvadrata je: "<<povrsina<<endl;
            cout<<"Obseg kvadrata je: "<<obseg<<endl;
        }
        else if(izbira==2) {
            //Trikotnik
            double a, b, c, s;
            cout<<"Vnesite dolzine treh stranica trikotnika: ";
            cin>>a>>b>>c;
            s=(a+b+c)/2; //polovicni obseg
            double povrsina=sqrt(s*(s-a)*(s-b)*(s-c));
            double obseg=a+b+c;
            cout<<"Povrsina trikotnika je: "<<povrsina<<endl;
            cout<<"Obseg trikotnika je: "<<obseg<<endl;
        }
        else if(izbira==3) {
            //Krog
            double r;
            const double pi=3.14159265359;
            cout<<"Vnesite polmer kroga: ";
            cin>>r;
            double povrsina=r*r*pi;
            double obseg=2*r*pi;
            cout<<"Povrsina kroga: "<<povrsina<<endl;
            cout<<"Obseg kroga je: "<<obseg<<endl;
        }
        else if(izbira==4) {
            //Elipsa
            double a,b;
            const double pi=3.14159265359;

            cout<<"Vnesite duzine polosi elipse (a in b): ";
            cin>>a>>b;
            double povrsina=pi*a*b;
            double obseg=pi*(3*(a+b)-sqrt((3*a+b)*(a+3*b)));
            cout<<"Povrsina elipse je: "<<povrsina<<endl;
            cout<<"Obseg elipse je: "<<obseg<<endl;
        }
        else if(izbira==5) {
            //Deltoid
            double d1,d2,a,b;
            cout<<"Vnesite dolzini diagonal deltoida(d1 in d2): ";
            cin>>d1>>d2;
            cout<<"Vnesite dolzino stranice deltoida: ";
            cin>>a;
            cin>>b;
            double povrsina=(d1*d2)/2;
            double obseg=2*a+2*b;
            cout<<"Povrsina deltoida: "<<povrsina<<endl;
            cout<<"Obseg deltoida: "<<obseg<<endl;
        }
        else if(izbira==6) {
            //Trapez
            double a,b,h,c,d;
            cout<<"Vnesite dolzini dveh vzporednih stranic trapeza(a in b) in visino h: ";
            cin>>a>>b>>h;
            cout<<"Vnesite dolzini preostalih dveh stranic trapeza (c in d): ";
            cin>>c>>d;
            double povrsina=((a+b)*h)/2;
            double obseg=a+b+c+d;
            cout<<"Povrsina trapeza: "<<povrsina<<endl;
            cout<<"Obseg trapeza: "<<obseg<<endl;
        }
        else if(izbira==7) {
            double a,b,h;
            cout<<"Vnesite dolzini in dveh stranica paralelograma (a in b) in visino h: ";
            cin>>a>>b>>h;
            double povrsina=a*h;
            double obseg=2*(a+b);
            cout<<"Povrsina paralelograma: "<<povrsina<<endl;
            cout<<"Obseg paralelograma: "<<obseg<<endl;
        }
        else if(izbira==8) {
            cout<<"Izhod iz programa";
        }else {
            cout<<"Napacen vnos, poskusite znova.";
        }
    }
    while(izbira!=8);
    return 0;}