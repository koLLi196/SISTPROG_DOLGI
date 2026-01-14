
#include <iostream>
#include <locale>
#include <vector>
using namespace std;



struct GovernmentApartment {
    char fioTenant[255];
};

struct PersonalHome {
    char fioOwner[255];
};

struct DepartmentalApartment {
    char titleInstitution[255];
    int numBankAccount;
};


union Option {
    GovernmentApartment governmentApartment;
    PersonalHome personalHome;
    DepartmentalApartment departmentalApartment;
};


struct House {
    double totalAreaHouse;
    char typeHouse;

    Option option;
};

int getFirstNameLength(const char* str) {
    if (!str) return 0;
    int i = 0;
    while (str[i] != ' ' && str[i] != '\0' && str[i] != '\n') {
        i++;
    }
    return i;
}

int compareFirstWords(const char* a, const char* b) {
    if (!a || !b) return 0;

    int lenA = getFirstNameLength(a);
    int lenB = getFirstNameLength(b);
    int minLen = (lenA < lenB) ? lenA : lenB;

    for (int i = 0; i < minLen; i++) {
        if (a[i] < b[i]) return -1;
        if (a[i] > b[i]) return 1;
    }

    // Если общая часть одинакова — короткая строка "меньше"
    if (lenA < lenB) return -1;
    if (lenA > lenB) return 1;
    return 0;
}

void bubbleSortByLastName(House list[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - i - 1; ++j) {
            const char* fio1 = nullptr;
            const char* fio2 = nullptr;

            if (list[j].typeHouse == 'g') {
                fio1 = list[j].option.governmentApartment.fioTenant;
            }
            else if (list[j].typeHouse == 'p') {
                fio1 = list[j].option.personalHome.fioOwner;
            }

            if (list[j + 1].typeHouse == 'g') {
                fio2 = list[j + 1].option.governmentApartment.fioTenant;
            }
            else if (list[j + 1].typeHouse == 'p') {
                fio2 = list[j + 1].option.personalHome.fioOwner;
            }

            // Если одно из значений не определено — пропускаем (не должно быть в корректных данных)
            if (!fio1 || !fio2) continue;

            if (compareFirstWords(fio1, fio2) > 0) {
                // Меняем местами
                House temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
}

void PrintHouses(House house[], int num) {
    cout << "Список жилья" << endl;

    for (int i = 0; i < num; i++) {
        cout << "\nОбщая жилая площадь: " << house[i].totalAreaHouse << endl;

        if (house[i].typeHouse == 'g') {
            cout << "ФИО арендатора: " << house[i].option.governmentApartment.fioTenant << endl;
        }
        else if (house[i].typeHouse == 'p') {
            cout << "ФИО владельца: " << house[i].option.personalHome.fioOwner << endl;
        }
        else if (house[i].typeHouse == 'd') {
            cout << "Название учреждения: " << house[i].option.departmentalApartment.titleInstitution << endl;
            cout << "Номер банковского счета: " << house[i].option.departmentalApartment.numBankAccount << endl;
        }
    }
}



int main()
{
    setlocale(LC_ALL, "Russian");

    int numberOfApartments;

    cout << "Введите количество жилья: ";
    cin >> numberOfApartments;

    if (numberOfApartments <= 0) {
        cout << "Количество жилья должно быть больше 0" << endl;
        return 1;
    }

    House* house = new House[numberOfApartments];

    char choise;

    for (int i = 0; i < numberOfApartments; i++) {
        cout << "Жильё: " << i + 1 << endl;

        cout << "Общая площадь: ";
        cin >> house[i].totalAreaHouse;
        cout << "Выбор жилья (g - гос. квартира; p - личный дом; d - ведомственная квартира): ";
        cin.ignore();
        cin >> choise;
        house[i].typeHouse = choise;

        if (house[i].typeHouse == 'g') {
            cout << "ФИО арендатора: ";
            cin.ignore();
            cin.getline(house[i].option.governmentApartment.fioTenant, 255);
        }
        else if (house[i].typeHouse == 'p') {
            cout << "ФИО владельца: ";
            cin.ignore();
            cin.getline(house[i].option.personalHome.fioOwner, 255);
        }
        else if (house[i].typeHouse == 'd') {
            cout << "Название учреждения: ";
            cin.ignore();
            cin.getline(house[i].option.departmentalApartment.titleInstitution, 255);

            cout << "Номер банковского счета: ";
            cin >> house[i].option.departmentalApartment.numBankAccount;
        }
        else {
            cout << "Ошибка" << endl;
            i--;
        }
    }

    vector<House> peopleHouses;
    for (int i = 0; i < numberOfApartments; ++i) {
        if (house[i].typeHouse == 'g' || house[i].typeHouse == 'p') {
            peopleHouses.push_back(house[i]);
        }
    }

    PrintHouses(house, numberOfApartments);
    bubbleSortByLastName(peopleHouses, count);
    delete[] house;
    return 0;
}

