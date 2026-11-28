#include <iostream>
#include <cmath>

using namespace std;

int main() {
double carga, fp, watts, voltiosistema, minutos, efic, dod, temp;
double voltabanco, corriente, horas, factortemp, factorenv, k;
double amperiosreq, corrientebanco, capacidadinstalada, capacidadutil;
double autonomiahora, autonomiaminutos, cargadormin, cargadormax;
double capacidadbase, ahporbanco;
int tipocarga, tecnologia, envejecimiento, bateriasserie, paralelo, totalbaterias, repetir, usopeukert;

do {
cout << endl << "CALCULADORA DE BANCOS DE BATERIAS" << endl;

cout << "1. La carga esta en 1 Watts o 2 VA?: ";
cin >> tipocarga;
while (tipocarga != 1 && tipocarga != 2) {
cout << "Error, ingrese 1 para Watts o 2 para VA: ";
cin >> tipocarga;
}

cout << "2. Ingrese el valor de la carga: ";
cin >> carga;
while (carga <= 0) {
cout << "Error, ingrese un numero mayor a 0: ";
cin >> carga;
}

if (tipocarga == 2) {
cout << "Ingrese el Factor de Potencia (0.1 a 1.0): ";
cin >> fp;
while (fp < 0.1 || fp > 1.0) {
cout << "Error, ingrese un valor entre 0.1 y 1.0: ";
cin >> fp;
}
watts = carga * fp;
} else {
watts = carga;
}

cout << "3. Voltaje del sistema DC (12, 24, 36, 48, 96, 120, 240): ";
cin >> voltiosistema;
while (voltiosistema < 12 || fmod(voltiosistema, 12.0) != 0) {
cout << "Error, debe ser minimo 12V y multiplo de 12: ";
cin >> voltiosistema;
}

cout << "4. Minutos de autonomia deseados: ";
cin >> minutos;
while (minutos <= 0) {
cout << "Error, ingrese minutos mayores a 0: ";
cin >> minutos;
}

cout << "5. Eficiencia del inversor en % (50 a 100): ";
cin >> efic;
while (efic < 50 || efic > 100) {
cout << "Error, ingrese un numero entre 50 y 100: ";
cin >> efic;
}

cout << "6. Porcentaje de descarga DoD (10 a 100): ";
cin >> dod;
while (dod < 10 || dod > 100) {
cout << "Error, ingrese un numero entre 10 y 100: ";
cin >> dod;
}

cout << "7. Temperatura ambiente en grados C (-20 a 60): ";
cin >> temp;
while (temp < -20 || temp > 60) {
cout << "Error, ingrese una temperatura entre -20 y 60: ";
cin >> temp;
}

cout << "8. Tecnologia de bateria: (1) AGM / Gel o (2) Abierta / Tubular: ";
cin >> tecnologia;
while (tecnologia != 1 && tecnologia != 2) {
cout << "Error, ingrese 1 o 2: ";
cin >> tecnologia;
}

cout << "9. Incluir factor de envejecimiento 1.25 (1 = Si, 0 = No): ";
cin >> envejecimiento;
while (envejecimiento != 0 && envejecimiento != 1) {
cout << "Error, ingrese 1 para Si o 0 para No: ";
cin >> envejecimiento;
}

bateriasserie = (int)(voltiosistema / 12.0);
voltabanco = bateriasserie * 12.0;
corriente = (watts / (efic / 100.0)) / voltabanco;
horas = minutos / 60.0;

if (temp < 25.0) {
factortemp = 1.0 - ((25.0 - temp) * 0.008);
if (factortemp < 0.20) {
factortemp = 0.20;
}
} else {
factortemp = 1.0;
}

if (envejecimiento == 1) {
factorenv = 1.25;
} else {
factorenv = 1.0;
}

if (tecnologia == 1) {
k = 1.12;
} else {
k = 1.25;
}

if (horas < 3.0) {
usopeukert = 1;
capacidadbase = 20.0 * corriente * pow(horas / 20.0, 1.0 / k);
} else {
usopeukert = 0;
capacidadbase = corriente * horas;
}

amperiosreq = (capacidadbase / ((dod / 100.0) * factortemp)) * factorenv;

paralelo = 1;
while ((amperiosreq / paralelo) > 255.0) {
paralelo = paralelo + 1;
}

ahporbanco = amperiosreq / paralelo;

if (ahporbanco <= 7) {
corrientebanco = 7;
} else if (ahporbanco <= 9) {
corrientebanco = 9;
} else if (ahporbanco <= 12) {
corrientebanco = 12;
} else if (ahporbanco <= 18) {
corrientebanco = 18;
} else if (ahporbanco <= 26) {
corrientebanco = 26;
} else if (ahporbanco <= 33) {
corrientebanco = 33;
} else if (ahporbanco <= 40) {
corrientebanco = 40;
} else if (ahporbanco <= 55) {
corrientebanco = 55;
} else if (ahporbanco <= 65) {
corrientebanco = 65;
} else if (ahporbanco <= 75) {
corrientebanco = 75;
} else if (ahporbanco <= 100) {
corrientebanco = 100;
} else if (ahporbanco <= 150) {
corrientebanco = 150;
} else if (ahporbanco <= 200) {
corrientebanco = 200;
} else {
corrientebanco = 255;
}

totalbaterias = bateriasserie * paralelo;
capacidadinstalada = corrientebanco * paralelo;

capacidadutil = (capacidadinstalada * (dod / 100.0) * factortemp) / factorenv;

if (usopeukert == 1) {
autonomiahora = 20.0 * pow(capacidadutil / (20.0 * corriente), k);
} else {
autonomiahora = capacidadutil / corriente;
}

autonomiaminutos = autonomiahora * 60.0;

cargadormin = capacidadinstalada * 0.10;
cargadormax = capacidadinstalada * 0.20;

cout.setf(ios::fixed);
cout.precision(2);

cout << endl << "RESULTADOS:" << endl;
cout << "Potencia activa real: " << watts << " W" << endl;
cout << "Corriente de descarga DC: " << corriente << " A" << endl;

if (usopeukert == 1) {
cout << "Metodo de calculo: Descarga rapida (Con Peukert)" << endl;
} else {
cout << "Metodo de calculo: Descarga estandar (3 horas o mas)" << endl;
}

cout << "Capacidad minima requerida: " << amperiosreq << " Ah" << endl;
cout << "Bateria seleccionada: 12V / " << corrientebanco << " Ah" << endl;
cout << "Baterias en serie: " << bateriasserie << endl;
cout << "Bancos en paralelo: " << paralelo << endl;
cout << "Total de baterias: " << totalbaterias << " unidades" << endl;
cout << "Capacidad total instalada: " << capacidadinstalada << " Ah" << endl;
cout << "Autonomia real en minutos: " << autonomiaminutos << " min" << endl;
cout << "Autonomia real en horas: " << autonomiahora << " h" << endl;
cout << "Cargador recomendado: " << cargadormin << " A a " << cargadormax << " A" << endl;

if (paralelo > 3) {
cout << endl << "ADVERTENCIA: Mas de 3 bancos en paralelo (" << paralelo << ") generan desbalance." << endl;
cout << "Se recomienda subir el voltaje del sistema (ej. de 12V a 24V o 48V)." << endl;
}

if (corriente > 150.0) {
cout << endl << "ADVERTENCIA: Corriente DC muy alta (" << corriente << " A). Requiere cableado grueso." << endl;
}

if (temp > 30.0) {
cout << endl << "ADVERTENCIA: Temperatura mayor a 30 C reduce la vida util de las baterias." << endl;
}

cout << endl << "Quiere hacer otro calculo? (1 = Si, 0 = No): ";
cin >> repetir;

while (repetir != 0 && repetir != 1) {
cout << "Error, escriba 1 para Si o 0 para No: ";
cin >> repetir;
}

} while (repetir == 1);

cout << endl << "Fin del programa." << endl;
return 0;
}
