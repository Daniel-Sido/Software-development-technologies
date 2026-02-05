#define CATCH_CONFIG_MAIN 
#include "lib/catch_amalgamated.hpp"

#include "TPoly.h"

TPoly* P_0X0 = new TPoly();
TPoly* P_1X0 = new TPoly(1, 0);
TPoly* P_1X1 = new TPoly(1, 1);
TPoly* P_2X1 = new TPoly(2, 1);
TPoly* P_3X2 = new TPoly(3, 2);
TPoly* P_0X2 = new TPoly(0, 2);

TEST_CASE("*")
{
    CHECK((*P_0X0 * *P_0X0)->PolyToString() == "0*X^0");
    CHECK((*P_0X0 * *P_1X0)->PolyToString() == "0*X^0");
    CHECK((*P_1X0 * *P_1X0)->PolyToString() == "1*X^0");
    CHECK((*P_1X0 * *P_1X0)->PolyToString() == "1*X^0");
    CHECK((*P_1X0 * *P_2X1)->PolyToString() == "2*X^1");
    CHECK((*P_1X0 * *(*P_2X1 + *P_3X2))->PolyToString() == "3*X^2+2*X^1");
    CHECK((*(*P_1X0 + *P_1X1) * *(*P_1X0 - *P_1X1))->PolyToString() == "-1*X^2+1*X^0");
}
TEST_CASE("+")
{
    CHECK((*P_0X0 + *P_0X0)->PolyToString() == "0*X^0");
    CHECK((*P_0X0 + *P_1X0)->PolyToString() == "1*X^0");
    CHECK((*P_1X0 + *P_1X0)->PolyToString() == "2*X^0");
    CHECK((*P_1X0 + *P_2X1)->PolyToString() == "2*X^1+1*X^0");
    CHECK((*P_1X0 + *(*P_2X1 + *P_3X2))->PolyToString() == "3*X^2+2*X^1+1*X^0");
    CHECK((*(*P_1X0 + *P_1X1) + *(*P_1X0 - *P_1X1))->PolyToString() == "2*X^0");
}
TEST_CASE("-")
{
    CHECK((*P_0X0 - *P_0X0)->PolyToString() == "0*X^0");
    CHECK((*P_0X0 - *P_1X0)->PolyToString() == "-1*X^0");
    CHECK((*P_1X0 - *P_1X0)->PolyToString() == "0*X^0");
    CHECK((*P_1X0 - *P_2X1)->PolyToString() == "-2*X^1+1*X^0");
    CHECK((*P_1X0 - *(*P_2X1 + *P_3X2))->PolyToString() == "-3*X^2-2*X^1+1*X^0");
    CHECK((*(*P_1X0 + *P_1X1) - *(*P_1X0 - *P_1X1))->PolyToString() == "2*X^1");
}
TEST_CASE("INVERSE")
{
    CHECK(P_0X0->MinusPoly()->PolyToString() == "0*X^0");
    CHECK(P_1X0->MinusPoly()->PolyToString() == "-1*X^0");
    CHECK((*P_1X0 + *P_1X1)->MinusPoly()->PolyToString() == "-1*X^1-1*X^0");
    CHECK((*P_1X0 - *P_1X1)->MinusPoly()->PolyToString() == "1*X^1-1*X^0");
}
TEST_CASE("DIFF")
{
    CHECK(P_0X0->DiffPoly()->PolyToString() == "0*X^0");
    CHECK(P_1X0->DiffPoly()->PolyToString() == "0*X^0");
    CHECK((*P_1X0 + *P_1X1)->DiffPoly()->PolyToString() == "1*X^0");
    CHECK((*P_2X1 + *P_3X2)->DiffPoly()->PolyToString() == "6*X^1+2*X^0");
}
TEST_CASE("==")
{
    CHECK((*P_0X0 == *P_0X0) == 1);
    CHECK((*P_0X0 == *P_1X0) == 0);
    CHECK((*(*P_2X1 + *P_3X2) == *(*P_2X1 + *P_3X2)) == 1);
    CHECK((*(*P_1X0 + *P_1X1) == *(*P_1X0 - *P_1X1)) == 0);
}
TEST_CASE("CALC")
{
    CHECK(P_0X0->CalcPoly(123) == 0);
    CHECK(P_1X0->CalcPoly(-5) == 1);
    CHECK((*P_2X1 + *P_3X2)->CalcPoly(3.0) == 33);
    CHECK((*P_1X0 - *P_1X1)->CalcPoly(5.5) == -4.5);
}
TEST_CASE("DEGREE")
{
    CHECK(P_0X0->GetPolyDegree() == 0);
    CHECK((*P_1X0 + *P_1X1)->GetPolyDegree() == 1);
    CHECK((*P_2X1 + *P_3X2)->GetPolyDegree() == 2);
    CHECK((*P_2X1 + *P_0X2)->GetPolyDegree() == 1);
}
TEST_CASE("COEFF")
{
    CHECK(P_0X0->GetPolyCoeff(0) == 0);
    CHECK((*P_1X0 + *P_2X1)->GetPolyCoeff(1) == 2);
    CHECK((*P_2X1 + *P_3X2)->GetPolyCoeff(2) == 3);
}