#ifndef TPOLY_H
#define TPOLY_H

#include <vector>
#include <string>
#include "TMember.h"

/* Класс Полином */
class TPoly 
{
    private:
        /* Вектор одночленов, которые составляют полином */
        std::vector<TMember> MonomialsVector;
    public:
        TPoly(int c = 0, int n = 0);

        /* Получение степени полинома */
        int GetPolyDegree() const;
        /* Получение коэффициента одночлена со степенью n */
        int GetPolyCoeff(int n) const;
        /* Очистка вектора одночленов */
        void Clear();
        /* Операция сложения */
        TPoly* operator + (const TPoly& t) const;
        /* Операция вычитания */
        TPoly* operator - (const TPoly& t) const;
        /* Операция умножения */
        TPoly* operator * (const TPoly& t) const;
        /* Операция проверка равенства */
        bool operator == (const TPoly& t) const;
        /* Получение одночлена по индексу */
        TMember operator [] (int i) const;
        /* Инверсия знаков полинома */
        TPoly* MinusPoly() const;
        /* Дифференцирование полинома */
        TPoly* DiffPoly() const;
        /* Вычисление значения полинома в точке х */
        double CalcPoly(double x) const;
        /* Преобразование полинома в строку */
        std::string PolyToString() const;
};
#endif