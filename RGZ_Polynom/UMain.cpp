#define CATCH_CONFIG_RUNNER
#include "lib/catch_amalgamated.hpp"

#include <iostream>
#include "TPoly.h"

int main(int argc, char* argv[])
{
    int result = Catch::Session().run(argc, argv);

    setlocale(LC_ALL, "Russian");

    TPoly* P_0X0 = new TPoly();
    TPoly* P_1X0 = new TPoly(1, 0);
    TPoly* P_1X1 = new TPoly(1, 1);
    TPoly* P_2X1 = new TPoly(2, 1);
    TPoly* P_3X2 = new TPoly(3, 2);
    TPoly* P_0X2 = new TPoly(0, 2);

    std::cout << "Тестирование операции \"Умножение\"" << std::endl;
    std::cout << "0*X^0 * 0*X^0 = " << (*P_0X0 * *P_0X0)->PolyToString() << std::endl;
    std::cout << "0*X^0 * 1*X^0 = " << (*P_0X0 * *P_1X0)->PolyToString() << std::endl;
    std::cout << "1*X^0 * 1*X^0 = " << (*P_1X0 * *P_1X0)->PolyToString() << std::endl;
    std::cout << "2*X^1 * 1*X^0 = " << (*P_1X0 * *P_2X1)->PolyToString() << std::endl;
    std::cout << "1*X^0 * (3*X^2 + 2*X^1) = " << (*P_1X0 * *(*P_2X1 + *P_3X2))->PolyToString() << std::endl;
    std::cout << "(1*X^0 + 1*X^1) * (1*X^0 - 1*X^1) = " << (*(*P_1X0 + *P_1X1) * *(*P_1X0 - *P_1X1))->PolyToString() << std::endl;
    std::cout << "(1*X^0 + 1*X^1) * (1*X^0 + 1*X^1) = " << (*(*P_1X0 + *P_1X1) * *(*P_1X0 + *P_1X1))->PolyToString() << std::endl;

    std::cout << std::endl << "Тестирование операции \"Сложение\"" << std::endl;
    std::cout << "0*X^0 + 0*X^0 = " << (*P_0X0 + *P_0X0)->PolyToString() << std::endl;
    std::cout << "0*X^0 + 1*X^0 = " << (*P_0X0 + *P_1X0)->PolyToString() << std::endl;
    std::cout << "1*X^0 + 1*X^0 = " << (*P_1X0 + *P_1X0)->PolyToString() << std::endl;
    std::cout << "2*X^1 + 1*X^0 = " << (*P_1X0 + *P_2X1)->PolyToString()<< std::endl;
    std::cout << "1*X^0 + (2*X^1 + 3*X^2) = " << (*P_1X0 + *(*P_2X1 + *P_3X2))->PolyToString() << std::endl;
    std::cout << "(1*X^0 + 1*X^1) + (1*X^0 - 1*X^1) = " << (*(*P_1X0 + *P_1X1) + *(*P_1X0 - *P_1X1))->PolyToString() << std::endl;

    std::cout << std::endl << "Тестирование операции \"Вычитание\"" << std::endl;
    std::cout << "0*X^0 - 0*X^0 = " << (*P_0X0 - *P_0X0)->PolyToString() << std::endl;
    std::cout << "0*X^0 - 1*X^0 = " << (*P_0X0 - *P_1X0)->PolyToString() << std::endl;
    std::cout << "1*X^0 - 1*X^0 = " << (*P_1X0 - *P_1X0)->PolyToString() << std::endl;
    std::cout << "1*X^0 - 2*X^1 = " << (*P_1X0 - *P_2X1)->PolyToString() << std::endl;
    std::cout << "1*X^0 - (2*X^1 + 3*X^2) = " << (*P_1X0 - *(*P_2X1 + *P_3X2))->PolyToString() << std::endl;
    std::cout << "(1*X^0 + 1*X^1) - (1*X^0 - 1*X^1) = " << (*(*P_1X0 + *P_1X1) - *(*P_1X0 - *P_1X1))->PolyToString() << std::endl;

    std::cout << std::endl << "Тестирование операции \"Инверсия знаков\"" << std::endl;
    std::cout << "0*X^0 * (-1) = " << P_0X0->MinusPoly()->PolyToString() << std::endl;
    std::cout << "1*X^0 * (-1) = " << P_1X0->MinusPoly()->PolyToString()<< std::endl;
    std::cout << "(1*X^0 + 1*X^1) * (-1) = " << (*P_1X0 + *P_1X1)->MinusPoly()->PolyToString() << std::endl;
    std::cout << "(1*X^0 - 1*X^1) * (-1) = " << (*P_1X0 - *P_1X1)->MinusPoly()->PolyToString() << std::endl;

    std::cout << std::endl << "Тестирование операции \"Дифференцировать\"" << std::endl;
    std::cout << "d(0*X^0) = " << P_0X0->DiffPoly()->PolyToString() << std::endl;
    std::cout << "d(1*X^0) = " << P_1X0->DiffPoly()->PolyToString() << std::endl;
    std::cout << "d(1*X^0 + 1*X^1) = " << (*P_1X0 + *P_1X1)->DiffPoly()->PolyToString() << std::endl;
    std::cout << "d(2*X^1 + 3*X^2) = " << (*P_2X1 + *P_3X2)->DiffPoly()->PolyToString() << std::endl;

    std::cout << std::endl << "Тестирование операции \"Равно\"" << std::endl;
    bool test = *P_0X0 == *P_0X0;
    std::cout << "0*X^0 и 0*X^0: " << test << std::endl;
    test = *P_0X0 == *P_1X0;
    std::cout << "0*X^0 и 1*X^0: " << test << std::endl;
    test = *(*P_2X1 + *P_3X2) == *(*P_2X1 + *P_3X2);
    std::cout << "2*X^1 + 3*X^2 и 2*X^1 + 3*X^2: " << test << std::endl;
    test = *(*P_1X0 + *P_1X1) == *(*P_1X0 - *P_1X1);
    std::cout << "1*X^0 + 1*X^1 и 1*X^0 - 1*X^1: " << test << std::endl;

    std::cout << std::endl << "Тестирование операции \"Вычислить\"" << std::endl;
    std::cout << "0*X^0 при x = 123: " << P_0X0->CalcPoly(123) << std::endl;
    std::cout << "1*X^0 при x = -5: " << P_1X0->CalcPoly(-5) << std::endl;
    std::cout << "2*X^1 + 3*X^2 при x = 3: " << (*P_2X1 + *P_3X2)->CalcPoly(3.0) << std::endl;
    std::cout << "1*X^0 - 1*X^1 при x = 5,5: " << (*P_1X0 - *P_1X1)->CalcPoly(5.5) << std::endl;

    std::cout << std::endl << "Тестирование операции \"Получить степень\"" << std::endl;
    std::cout << "0*X^0 : " << P_0X0->GetPolyDegree() << std::endl;
    std::cout << "1*X^0 + 1*X^1 : " << (*P_1X0 + *P_1X1)->GetPolyDegree() << std::endl;
    std::cout << "2*X^1 + 3*X^2: " << (*P_2X1 + *P_3X2)->GetPolyDegree() << std::endl;
    std::cout << "2*X^1 + 0*X^2: " << (*P_2X1 + *P_0X2)->GetPolyDegree() << std::endl;

    std::cout << std::endl << "Тестирование операции \"Получить коэффициент\"" << std::endl;
    std::cout << "0*X^0 при x^0: " << P_0X0->GetPolyCoeff(0) << std::endl;
    std::cout << "1*X^0 + 2*X^1 при x^1: " << (*P_1X0 + *P_2X1)->GetPolyCoeff(1) << std::endl;
    std::cout << "2*X^1 + 3*X^2 при x^2: " << (*P_2X1 + *P_3X2)->GetPolyCoeff(2) << std::endl;

    return 0;
}
