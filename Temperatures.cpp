#include <iostream>
#include <cmath>

using namespace std;

class Temperature{
private:
    double value;
    char scale;

    double toCelsius(double v, char s) const{
        if (s == 'C') return v;
        else if (s == 'F') return (v - 32) * 0.5 / 0.9;
        else  if (s == 'K') return v - 273.15;
        else return v;
    }

public:
    Temperature(){
        value = 0;
        scale = 'C';
    }

    Temperature(double v, char s){
        value = v;

        if (s == 'C' || s == 'F' || s == 'K')
            scale = s;
        else
            scale = 'C';
    }

    //Setters
    void setValue(double v){
        value = v;
    }

    void setScale(char s){
        if ((s == 'C') || (s == 'F') || (s == 'K'))
            scale = s;
        else
            scale = 'C';
    }

    //Getters
    double getValue() const{
        return value;
    }

    char getScale() const{
        return scale;
    }

    //Methods
    void convertTo(char newScale){
        if (newScale == 'C'){
            if (scale == 'F'){
                value = (value - 32) * 0.5 / 0.9;
                scale = 'C';
            }
            else if (scale == 'K'){
                value = value - 273.15;
                scale = 'C';
            }
        }
        else if (newScale == 'F'){
            if (scale == 'C'){
                value = value * (0.9 / 0.5) + 32;
                scale = 'F';
            }
            else if (scale == 'K'){
                value = (value - 273.15) * (0.9 / 0.5) + 32;
                scale = 'F';
            }
        }
        else if (newScale == 'K'){
            if (scale == 'C'){
                value = value + 273.15;
                scale = 'K';
            }
            else if (scale == 'F'){
                value = (value - 32) * (0.5 / 0.9) + 273.15;
                scale = 'K';
            }
        }
        else{
            if (scale == 'F'){
                value = (value - 32) * 0.5 / 0.9;
                scale = 'C';
            }
            else if (scale == 'K'){
                value = value - 273.15;
                scale = 'C';
            }
        }

    }

    bool isHigher(Temperature t) const{
        double currentCelsius = toCelsius(value, scale);
        double otherCelsius = toCelsius(t.getValue(), t.getScale());
        return currentCelsius > otherCelsius;
    }

    double difference(Temperature t) const{
        double nowCelsius = toCelsius(value, scale);
        double newCelsius = toCelsius(t.getValue(), t.getScale());
        double dif = fabs(nowCelsius - newCelsius);
        return dif;
    }

    double getValueToCelsius() const{
        return toCelsius(value, scale);
    }

};

int main(){

    double a, b, c;
    char k, l, m;

    cout << "Enter temperature value: ";
    cin >> a;

    cout << "Enter the scale of the temperature (C/F/K): ";
    cin >> k;

    Temperature f(a, k);

    //
    cout << "Temperature in all scales:\n";
    f.convertTo('C');
    cout << f.getValue() << " " << f.getScale() <<endl;

    f.convertTo('F');
    cout << f.getValue() << " " << f.getScale() <<endl;

    f.convertTo('K');
    cout << f.getValue() << " " << f.getScale() <<endl;

    //Compares a temperature with the boiling point and freezing point of water (in C)
    Temperature f0(0, 'C'), f100(100, 'C');
    double differenceToBoiling = f.difference(f100);
    double differenceToFreezing = f.difference(f0);

    if (differenceToBoiling > differenceToFreezing){
        cout << "The temperature is closer to the boiling point of water (100 C).\n";
    }
    else if (differenceToBoiling < differenceToFreezing){
        cout << "The temperature is closer to the freezing point of water (0 C).\n";
    }

    //Compares two cities temperatures
    cout << "Enter the temperature and scale of city 1: ";
    cin >> b >> l;

    cout << "Enter the temperatures adn scale of city 2: ";
    cin >> c >> m;

    Temperature f1(b, l), f2(c, m);
    if (f1.isHigher(f2)){
        cout << "City 1 is warmer.\n";
    }
    else if (f2.isHigher(f1)){
        cout << "City 2 is warmer.\n";
    }


    return 0;
}