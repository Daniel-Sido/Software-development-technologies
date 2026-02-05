#include "TMember.h"

TMember::TMember(int c, int n)
{
    coeff = c;
    degree = n;
}

int TMember::GetMemberDegree() const
{ 
    return degree; 
}

int TMember::GetMemberCoeff() const
{
    return coeff;
}

void TMember::SetMemberDegree(int n)
{ 
    degree = n; 
}

void TMember::SetMemberCoeff(int c) 
{ 
    coeff = c; 
}

bool TMember::EqualMembers(const TMember& t) const
{
    return coeff == t.coeff && degree == t.degree;
}

TMember TMember::DiffMember() const
{

    if (degree == 0)
    {
        return TMember(0, 0);
    }
    else
    {
        return TMember(coeff * degree, degree - 1);
    }

}

double TMember::CalcMember(double x) const 
{
    return coeff * pow(x, degree);
}

std::string TMember::MemberToString() const 
{
    return std::to_string(coeff) + "*X^" + std::to_string(degree);
}
