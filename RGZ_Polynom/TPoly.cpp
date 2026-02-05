#include "TPoly.h"

TPoly::TPoly(int c, int n) 
{

    if (c != 0)
    {
        MonomialsVector.push_back(TMember(c, n));
    }

}

int TPoly::GetPolyDegree() const 
{

    if (MonomialsVector.empty())
    {
        return 0;
    }
    else
    {
        return MonomialsVector.back().GetMemberDegree();
    }

}

int TPoly::GetPolyCoeff(int n) const 
{

    for (const TMember& member : MonomialsVector)
    {

        if (member.GetMemberDegree() == n)
        {
            return member.GetMemberCoeff();
        }

    }

    return 0;
}

void TPoly::Clear() 
{
    MonomialsVector.clear();
}

TPoly* TPoly::operator + (const TPoly& t) const
{
    TPoly* result = new TPoly();

    auto it1 = MonomialsVector.begin();
    auto it2 = t.MonomialsVector.begin();

    while (it1 != MonomialsVector.end() && it2 != t.MonomialsVector.end())
    {
        auto firstDegree = it1->GetMemberDegree();
        auto secondDegree = it2->GetMemberDegree();

        if (firstDegree == secondDegree)
        {
            int c = it1->GetMemberCoeff() + it2->GetMemberCoeff();

            if (c != 0)
            {
                result->MonomialsVector.push_back(TMember(c, firstDegree));
            }

            ++it1;
            ++it2;
        }
        else if (firstDegree < secondDegree)
        {
            result->MonomialsVector.push_back(*it1);
            ++it1;
        }
        else
        {
            result->MonomialsVector.push_back(*it2);
            ++it2;
        }

    }

    while (it1 != MonomialsVector.end())
    {
        result->MonomialsVector.push_back(*it1);
        ++it1;
    }

    while (it2 != t.MonomialsVector.end())
    {
        result->MonomialsVector.push_back(*it2);
        ++it2;
    }

    return result;
}

TPoly* TPoly::operator - (const TPoly& t) const
{
    TPoly result = t;
    result = *result.MinusPoly();
    return *this + result;

}

TPoly* TPoly::operator * (const TPoly& t) const
{
    TPoly* result = new TPoly();

    for (const TMember& member1 : MonomialsVector)
    {

        for (const TMember& member2 : t.MonomialsVector)
        {
            int c = member1.GetMemberCoeff() * member2.GetMemberCoeff();
            int n = member1.GetMemberDegree() + member2.GetMemberDegree();
            result = *result + TPoly(c, n);
        }

    }

    return result;
}

TMember TPoly::operator [] (int i) const
{
    auto it = MonomialsVector.begin();
    it += i;
    return *it;
}

bool TPoly::operator == (const TPoly& t) const
{
    auto it1 = MonomialsVector.begin();
    auto it2 = t.MonomialsVector.begin();

    while (it1 != MonomialsVector.end() && it2 != t.MonomialsVector.end())
    {

        if (!it1->EqualMembers(*it2))
        {
            return false;
        }

        ++it1;
        ++it2;
    }

    return it1 == MonomialsVector.end() && it2 == t.MonomialsVector.end();
}

TPoly* TPoly::MinusPoly() const
{
    TPoly* result = new TPoly();

    for (auto& i : MonomialsVector)
    {
        auto c = i.GetMemberCoeff();
        auto p = i.GetMemberDegree();
        result->MonomialsVector.push_back(TMember(-c, p));

    }
    return result;
}

TPoly* TPoly::DiffPoly() const
{
    TPoly* result = new TPoly();

    for (const TMember& member : MonomialsVector) 
    {
        auto diff = member.DiffMember();

        if (diff.GetMemberCoeff() != 0)
        {
            result->MonomialsVector.push_back(diff);
        }

    }

    return result;
}

double TPoly::CalcPoly(double x) const
{
    double result = 0.0;

    for (const TMember& member : MonomialsVector)
    {
        result += member.CalcMember(x);
    }

    return result;
}

std::string TPoly::PolyToString() const 
{

    if (MonomialsVector.size() == 0)
        return "0*X^0";

    std::string result = "";

    for (auto it = MonomialsVector.rbegin(); it != MonomialsVector.rend(); ++it) 
    {
        auto memberStr = it->MemberToString();

        if (memberStr[0] != '-' && it != MonomialsVector.rbegin())
        {
            result += "+";
        }

        result += memberStr;
    }

    return result;
}