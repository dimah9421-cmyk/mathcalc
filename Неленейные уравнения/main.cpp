#include <cmath>
#include <iomanip>
#include <iostream>


double g(double x){
    return 7 * x + pow(5, x) - 3;
}

double dg(double x){
    return 7 + pow(5, x) * log(5);
}

double ddg(double x){
    return pow(log(5), 2) * pow(5, x);
}

double Chords_g(double a, double b, double eps){
    double cNew = (a * g(b) - g(a)) / (g(b) - g(a));
    double cOld = 0;

    while(true){
        if (g(a) * g(cNew) < 0)
            b = cNew;
        else 
            a = cNew;
        cOld = cNew;
        cNew = (a * g(b) - b * g(a)) / (g(b) - g(a));

        if(abs(cNew - cOld) < eps)
            break;
        return cNew;
    }
}

double Tangents_g(double a, double b, double eps){
    double dNew = 0;
    double dOld = 0;
    
    if(g(a) * ddg(a) > 0)
        dNew = a - g(a) / dg(a);
    else if(g(b) * ddg(b) > 0)
        dNew = b - g(b) / dg(b);

    while(true){
        dOld = dNew;
        if(g(a) * ddg(a) > 0){
            a = dNew;
            dNew = a - g(a) / dg(a);
        }else if(g(b) * ddg(b) > 0){
            b = dNew;
            dNew = b - g(b) / dg(b);
        }

        if(abs(dNew - dOld) < eps)
            break;
        
        return dNew;
    }
}

double Combined_g(double a, double b, double eps){
    while(true){
        double c = (a * g(b) - b * g(a)) / (g(b) - g(a));
        if (g(a) * ddg(a) > 0){
            double d = a - g(a) / dg(a);
            a = d;
            b = c;
        }else if (g(b) * ddg(b) > 0){
            double d = b - g(b) / dg(b);
            b = d;
            a = c;
        }

        if (abs(a - b) < 2 * eps)
            break;
    }
    return (a + b) / 2;
}

double f(double x){
    return 4 * pow(x, 3) + 4 * x + 3;
}

double df(double x){
    return 12 * pow(x, 2) + 4;
}

double ddf(double x){
    return 24.0 * x;
}

double Chords_f(double a, double b, double eps){
    double cNew = (a * f(b) - b * f(a)) / (f(b) - f(a));
    double cOld = 0.0;

    while(true){
        if (f(a) * f(cNew) < 0)
            b = cNew;
        else
            a = cNew;
        
        cOld = cNew;
        cNew = (a * f(b) - b * f(a)) / (f(b) - f(a));

        if(abs(cNew - cOld) < eps)
            break;
        
    }
    return cNew;
}

double Tangents_f(double a, double b, double eps){
    double dNew = 0.0;
    double dOld = 0.0;

    if(f(a) * ddf(a) > 0)
        dNew = a - f(a) / df(a);
    else if(f(b) * ddf(b) > 0)
        dNew = b - f(b) / df(b);
    

    while(true){
        dOld = dNew;
        if(f(a) * ddf(a) > 0){
            a = dNew;
            dNew = a - f(a) / df(a);
        }else if (f(b) * ddf(b) > 0){
            b = dNew;
            dNew = b - f(b) / df(b);
        }

        if(abs(dNew - dOld) < eps)
            break;
    }
    return dNew;
}

double Combined_f(double a, double b, double eps){
    while (true){
        double c = (a * f(b) - b * f(a)) / (f(b) - f(a));
        if (f(a) * ddf(a) > 0){
            double d = a - f(a) / df(a);
            a = d;
            b = c;
        }else if (f(b) * ddf(b) > 0){
            double d = b - f(b) / df(b);
            b = d;
            a = c;
        }

        if (abs(b - a) < 2.0 * eps)
            break;        
    }
    return (a + b) / 2.0;
}

int main(){
    printf("Метод хорд: %f\n", Chords_f(-1.0, 1.0, 1.e-5));
    printf("Метод касательных: %f\n", Tangents_f(-1.0, 1.0, 1.e-5));
    printf("Комбинированный метод: %f\n",  Combined_f(-1.0, 1.0, 1.e-5));

    printf("\nМетод хорд: %f\n", Chords_g(-1.0, 1.0, 1.e-5));
    printf("Метод касательных: %f\n", Tangents_g(-1.0, 1.0, 1.e-5));
    printf("Комбинированный метод: %f\n",  Combined_g(-1.0, 1.0, 1.e-5));

}
