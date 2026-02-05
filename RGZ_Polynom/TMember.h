#ifndef TMEMBER_H
#define TMEMBER_H

#include <string>
#include <cmath>
/* Класс одночлен */
class TMember 
{
    private:
        /* Коэффициент одночлена */
        int coeff;
        /* Степень одночлена */
        int degree;
    public:
        /* Конструктор одночлена */
        TMember(int c = 0, int n = 0);
        /* Получить степень одночлена */
        int GetMemberDegree() const;
        /* Получить коэффициент одночлена */
        int GetMemberCoeff() const;
        /* Изменить степень одночлена */
        void SetMemberDegree(int n);
        /* Изменить коэффициент одночлена */
        void SetMemberCoeff(int c);
        /* Проверка на равенство одночленов */
        bool EqualMembers(const TMember& t) const;
        /* Получить дифференциал одночлена */
        TMember DiffMember() const;
        /* Вычисление одночлена в точке х */
        double CalcMember(double x) const;
        /* Преобразование одночлена в строку */
        std::string MemberToString() const;
};
#endif