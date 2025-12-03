#include <iostream>
#include <Windows.h>
#include <ctime>
#include <iomanip>
#include <string>
#include <unordered_set>

// оформление
void setColor(int color);



void resetColor();

// ------------------------------------------- Учетные записи --------------------------------------------------
size_t userSize = 2;
size_t staffCount = 1;
std::string userStatus[3]{ "Супер администратор", "Администратор", "Сотрудник" };
std::string* loginArr = new std::string[userSize]{ "admin","user" };
std::string* passArr = new std::string[userSize]{ "admin","user" };
std::string* statusArr = new std::string[userSize]{ userStatus[0], userStatus[2] };
double* awardArr = new double[userSize] {0.0, 0.0};
std::string currentStatus; // = statusArr[0]
unsigned int* userIdArr = new unsigned[userSize] {1, 2};
int currentId = 0;

void ChangeUsers();

//  -------------------------------------------------- Склад  --------------------------------------------------
std::size_t storageSize = 0;
bool staticStorageCreated = false;

int* idArr;
std::string* nameArr;
unsigned int* countArr;
double* priceArr;
void PrintCheck(double& totalSum);
// Функции склада
void DeleteUser();
void CreateStorage();
void ShowStorage(int mode = 0);
void AddStorageItem();
void RemoveStorageItem();
void ChangePrice();
template<typename T>
void SwapArr(T* Arr, T* Arr2, std::size_t SizeArr);
void ChangeStorage();
void AddNewItem();
void ChangeName();
void DeleteItem();
void ShowAccount(int mode = 0);
void ChangeUsers();
void ChangePass();








void AddNewstorage();



// ---------------------------- ------ продажи ---------------------------
size_t checkSize = 0;
int* idArrCheck;
std::string* nameArrCheck;
unsigned int* countArrCheck;
double* priceArrCheck;
double* totalPriceArrCheck;


double cash = 4000 + rand() % 7000;
double cashIncome = 0.0; // нал
double bankIncome = 0.0; // безнал

// добавить awardArr



void StorageReturner();



// ----------------------------------------------------------------------



// ----------------------------------------------------------------------


// Служебные функции
void Start();
bool Login();
void ShowSuperAdminMenu();
inline void Getline(std::string& str);
inline void Err(int time = 1500);
bool CheckLogin(const std::string& str);
bool CheckPass(const std::string& str);
void AddNewUser();
void Error();
bool IsNumber(const std::string& str);

// добавить awardArr
void Selling();
void CheckArrAppend();
void SellActiv(double& totalSum);


//  -------------------------------------------------- main  ----------------------------------------------------
int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    std::srand(std::time(NULL));

    Start();

    // Освобождение памяти
    delete[] loginArr;
    delete[] passArr;
    delete[] statusArr;

    if (staticStorageCreated)
    {
        delete[] idArr;
        delete[] nameArr;
        delete[] countArr;
        delete[] priceArr;
    }

    return 0;
}

void Selling()
{
    std::string chooseId, chooseCount, choose, chooseCash;
    unsigned int id = 0, count = 0, index = -1;
    double totalSum = 0.0, money = 0.0;
    bool isFirst = false;


    checkSize = 0;
    idArrCheck = new int[0];
    nameArrCheck = new std::string[0];
    countArrCheck = new unsigned int[0];
    priceArrCheck = new double[0];
    totalPriceArrCheck = new double[0];

    while (true)
    {
        ShowStorage();

        std::cout << "\nВведите ID товара для покупки или \"exit\" для завершения покупок - ";
        Getline(chooseId);

        if (chooseId == "exit")
        {
            if (isFirst == false)
            {
                std::cout << "Выход без покупок\n";
                Sleep(1500);


                delete[] idArrCheck;
                delete[] nameArrCheck;
                delete[] countArrCheck;
                delete[] priceArrCheck;
                delete[] totalPriceArrCheck;

                break;
            }

            // РЕАЛИЗАЦИЯ
            /*

            /std::cout << "Вы хотите поучаствовать в акции? 1 - Да, 2 - Нет и перейти к оплате\n";
            Getline(choose);
            if (choose == "1")
            {
                SellActiv(totalSum);

            }
            else if(choose == "2")
            {
                std::cout << "Покупка без акций\n";
            }
            else
            {
                Err();
                continue;
            }

            */
            system("cls");
            PrintCheck(totalSum);
            std::cout << "\nПодтвердите покупку?\n1 - Да\n2 - Добавить ещё товар\n3 - Отмена\nВвод - ";
            Getline(choose);

            if (choose == "1")
            {
                while (true)
                {
                    system("cls");
                    std::cout << "Выберите способ оплаты\n1 - Наличными\n2 - Безнал\nВвод - ";
                    Getline(choose);

                    if (choose == "1")
                    {
                        std::cout << "Введите кол-во наличных - ";
                        Getline(chooseCash);

                        if (IsNumber(chooseCash))
                        {
                            money = std::stod(chooseCash);

                            if (money < totalSum)
                            {
                                std::cout << "Недостаточно средств!\n";
                                Sleep(1500);
                                continue;
                            }
                            else
                            {

                                double change = money - totalSum;

                                std::cout << "Ваши " << money << " рублей\n";
                                Sleep(400);

                                if (change > 0)
                                {

                                    if (change <= cash)
                                    {
                                        cash += money;
                                        cash -= change;
                                        cashIncome += totalSum;
                                        std::cout << "Оплата прошла успешно. Ваша сдача " << change << " рублей\n";
                                    }
                                    else
                                    {
                                        std::cout << "Нет возможности дать сдачи. Повторите попытку\n";
                                        Sleep(1500);
                                        continue;
                                    }
                                }
                                else
                                {
                                    cash += money;
                                    cashIncome += totalSum;
                                    std::cout << "Оплата прошла успешно. Сдачи нет\n";
                                }


                                if (currentId > 0)
                                {
                                    awardArr[currentId] += totalSum * 0.01;
                                }

                                Sleep(1800);
                                system("cls");
                                break;
                            }
                        }
                    }
                    else if (choose == "2")
                    {
                        system("cls");
                        std::cout << "Приложите карту\n\n";
                        Sleep(1000);

                        if (rand() % 10 <= 2)
                        {
                            for (size_t i = 0; i < 5; i++)
                            {
                                std::cout << i + 1 << "\t";
                                Sleep(800);
                            }
                            std::cout << "\nСоединение не установлено. Повторите попытку\n";
                            Sleep(1500);
                            continue;
                        }
                        else
                        {
                            for (size_t i = 0; i < 5; i++)
                            {
                                std::cout << i + 1 << "\t";
                                Sleep(800);
                            }
                            std::cout << "\nОплата прошла успешно\n\nСпасибо за покупку!\n\n";


                            bankIncome += totalSum;


                            if (currentId > 0)
                            {
                                awardArr[currentId] += totalSum * 0.01;
                            }

                            Sleep(2500);
                            system("cls");
                            break;
                        }
                    }
                    else
                    {
                        Err();
                        continue;
                    }
                }


                delete[] idArrCheck;
                delete[] nameArrCheck;
                delete[] countArrCheck;
                delete[] priceArrCheck;
                delete[] totalPriceArrCheck;


                checkSize = 0;
                totalSum = 0.0;
                isFirst = false;

                std::cout << "Покупка завершена успешно!\n";
                system("pause");
                break;
            }
            else if (choose == "2")
            {
                continue;
            }
            else if (choose == "3")
            {
                std::cout << "Отмена покупки!\n";
                StorageReturner();


                delete[] idArrCheck;
                delete[] nameArrCheck;
                delete[] countArrCheck;
                delete[] priceArrCheck;
                delete[] totalPriceArrCheck;

                Sleep(1500);
                system("cls");
                return;
            }
            else
            {
                Err();
                continue;
            }
        }


        if (IsNumber(chooseId))
        {
            id = std::stoi(chooseId) - 1;

            if (id < 0 || id >= storageSize)
            {
                std::cout << "Ошибка ID! Нет такого товара\n";
                Sleep(1500);
                continue;
            }
        }
        else
        {
            std::cout << "Некорректный ID!\n";
            Sleep(1500);
            continue;
        }


        std::cout << "\nВведите кол-во товара или \"exit\" для выбора другого товара - ";
        Getline(chooseCount);

        if (chooseCount == "exit")
        {
            std::cout << "Отмена покупки товара - " << nameArr[id] << "\n";
            Sleep(1500);
            continue;
        }

        if (IsNumber(chooseCount))
        {

            count = std::stoi(chooseCount);

            if (count <= 0 || count > countArr[id])
            {
                std::cout << "Ошибка количества! Максимум - " << countArr[id] << "\n";
                Sleep(1500);
                continue;
            }
        }
        else
        {
            std::cout << "Некорректное количество!\n";
            Sleep(1500);
            continue;
        }


        CheckArrAppend();
        index++;

        idArrCheck[index] = idArr[id];
        nameArrCheck[index] = nameArr[id];
        priceArrCheck[index] = priceArr[id];
        countArrCheck[index] = count;
        totalPriceArrCheck[index] = count * priceArr[id];


        countArr[id] -= count;
        totalSum += totalPriceArrCheck[index];

        std::cout << "\nТовар добавлен в чек\n\n";
        isFirst = true;
        Sleep(1000);
    }
}
void CheckArrAppend()
{
    checkSize++;
    int* idArrCheckTemp = new int[checkSize];
    std::string* nameArrCheckTemp = new std::string[checkSize];
    unsigned int* countArrCheckTemp = new unsigned[checkSize];
    double* priceArrCheckTemp = new double[checkSize];
    double* totalArrCheckTemp = new double[checkSize];

    /// !!

    SwapArr(idArrCheckTemp, idArrCheck, checkSize - 1);
    SwapArr(nameArrCheckTemp, nameArrCheck, checkSize - 1);
    SwapArr(countArrCheckTemp, countArrCheck, checkSize - 1);
    SwapArr(priceArrCheckTemp, priceArrCheck, checkSize - 1);
    SwapArr(totalArrCheckTemp, totalPriceArrCheck, checkSize - 1);


    std::swap(idArrCheckTemp, idArrCheck);
    std::swap(nameArrCheckTemp, nameArrCheck);
    std::swap(countArrCheckTemp, countArrCheck);
    std::swap(priceArrCheckTemp, priceArrCheck);
    std::swap(totalArrCheckTemp, totalPriceArrCheck);

    delete[]totalArrCheckTemp, priceArrCheckTemp, countArrCheckTemp, nameArrCheckTemp, idArrCheckTemp;
}
// РЕАЛИЗАЦИЯ
void SellActiv(double& totalSum)
{
    std::string choose;
    while (true)
    {
        std::cout << "Акции в нашем магазине\n";
        std::cout << "Акция 1. При покупке на сумму свыше 2000 рублей - акция 15% на весь чек\n";
        std::cout << "Акция 2. Расшифровать шифр и получить скидку 30% на весь чек\n";
        std::cout << "Акция 3. При покупке 10 кг мяса - скидка 200 рублей\n";
        std::cout << "Акция 4. Колесо фартуны, стоимость участия 1000 рублей, скидка на весь чек 50%\n";
        std::cout << "Акция 5. Основы информационных технологий, скидка за правильный ответ на вопрос\n";
        std::cout << "Правила участия в акции:\n Акцию можно применить только один раз, акция действует только на один чек";
        std::cout << "Вы хотите поучаствовать в акции? 1 - Да, 2 - Нет\n";
        Getline(choose);
        if (choose == "1")
        {
            system("cls");
            std::cout << "Выберите желаемую акцию\n";
            std::cout << "Акции в нашем магазине\n";
            std::cout << "Акция 1. При покупке на сумму свыше 2000 рублей - акция 15% на весь чек\n";
            std::cout << "Акция 2. Расшифровать шифр и получить скидку 30% на весь чек\n";
            std::cout << "Акция 3. При покупке 10 кг мяса - скидка 200 рублей\n";
            std::cout << "Акция 4. Колесо фартуны, стоимость участия 1000 рублей, скидка на весь чек 50%\n";
            std::cout << "Акция 5. Основы информационных технологий, скидка за правильный ответ на вопрос\n";
            std::cout << "Правила участия в акции:\n Акцию можно применить только один раз, акция действует только на один чек";
            std::cout << "Ввод:\n";
            Getline(choose);
            if (choose == " ")
            {

            }
        }
        else if (choose == "2")
        {
            std::cout << "Отмена участия в акции\n";
            break;
        }
        else
        {
            Err();
            continue;
        }
    }
}

void PrintCheck(double& totalSum)
{
    std::cout << "ID\t" << std::left << std::setw(25) << "Название товара"
        << "Цена за кг или упаковку\t\t" << "Количество\t" << "Итого:\n";
    std::cout << std::string(80, '-') << std::endl;

    for (std::size_t i = 0; i < checkSize; i++)
    {
        std::cout << idArrCheck[i] << "\t" << std::left << std::setw(25) << nameArrCheck[i]
            << "\t\t" << priceArrCheck[i] << " Рублей\t\t"
            << countArrCheck[i] << "\t\t" << totalPriceArrCheck[i] << "\n";
    }

    std::cout << std::string(80, '-') << std::endl;
    std::cout << "\nОбщая сумма: " << totalSum << " рублей\n";
}

void StorageReturner()
{

    for (size_t i = 0; i < checkSize; i++)
    {

        countArr[idArrCheck[i] - 1] += countArrCheck[i];
    }
    delete[] idArrCheck;
    delete[] nameArrCheck;
    delete[] countArrCheck;
    delete[] priceArrCheck;
    delete[] totalPriceArrCheck;
}

//  -------------------------------------------------- СЛУЖЕБНЫЕ ФУНКЦИИ  -------------------------------------------
void Start()
{
    std::string choose;

    if (Login())
    {
        if (currentStatus == userStatus[0])
        {
            while (true)
            {
                system("cls");
                setColor(7);
                std::cout << "Выберите склад:\n1 - Готовый\n2 - Создать новый\nВыбор: ";
                resetColor();
                Getline(choose);

                if (choose == "1")
                {
                    if (staticStorageCreated == false)
                    {
                        CreateStorage();
                    }
                    system("cls");
                    ShowSuperAdminMenu();
                    break;
                }
                else if (choose == "2")
                {
                    if (staticStorageCreated == false)
                    {
                        AddNewstorage();

                    }
                    break;
                }
                else
                {
                    Err();
                }
            }
        }
        else if (currentStatus == userStatus[1])
        {
            if (staticStorageCreated == false)
            {
                CreateStorage();
            }
        }
        else if (currentStatus == userStatus[2])
        {
            if (staticStorageCreated == false)
            {
                CreateStorage();
            }
        }
    }
    else
    {
        system("cls");
        setColor(7);
        std::cout << "Завершение работы магазина\n\n";
        resetColor();

    }
}

bool Login()
{
    std::string login, pass;

    while (true)
    {
        system("cls");
        setColor(9);
        std::cout << "\n\n\n\t\t\tПРОДУКТОВЫЙ МАГАЗИН\n\n\n";
        resetColor();
        std::cout << "Введите логин: ";
        Getline(login);
        std::cout << "Введите пароль: ";
        Getline(pass);

        if (login == "exit" && pass == "exit")
        {
            currentStatus = "";
            return false;
        }

        if (login == loginArr[0] && pass == passArr[0])
        {

            std::cout << "Пользователь - " << loginArr[0] << "\n\nДобро пожаловать!\n";
            std::cout << "Ваш статус - " << statusArr[0] << "\n\n";
            currentStatus = statusArr[0];
            system("pause");

            return true;
        }

        for (std::size_t i = 0; i < userSize; i++)
        {
            if (login == loginArr[i] && pass == passArr[i])
            {

                std::cout << "Пользователь - " << loginArr[i] << "\n\nДобро пожаловать!\n";
                std::cout << "Ваш статус - " << statusArr[i] << "\n\n";
                currentStatus = statusArr[i];
                currentId = userIdArr[i];
                system("pause");

                return true;
            }
        }
        setColor(4);
        std::cout << "Неверный логин или пароль!\n";
        resetColor();
        Sleep(1500);
    }
}

void ShowSuperAdminMenu()
{
    std::string choose;

    while (true)
    {
        system("cls");
        std::cout << "1 - Начать продажу\n";
        std::cout << "2 - Показать склад\n";
        std::cout << "3 - Пополнить склад\n";
        std::cout << "4 - Списать товар\n";
        std::cout << "5 - Изменить цену\n";
        std::cout << "6 - Редактировать склад\n";
        std::cout << "7 - Редактировать персонал\n";
        std::cout << "8 - Отчет о прибыли\n";
        std::cout << "0 - Закрыть магазин\n";
        std::cout << "Выбор: ";
        Getline(choose);

        if (choose == "1" && storageSize > 0)
        {
            Selling();
            // Начать продажу
        }
        else if (choose == "2" && storageSize > 0)
        {
            ShowStorage();
        }
        else if (choose == "3" && storageSize > 0)
        {
            AddStorageItem();
        }
        else if (choose == "4" && storageSize > 0)
        {
            RemoveStorageItem();
        }
        else if (choose == "5" && storageSize > 0)
        {
            ChangePrice();
        }
        else if (choose == "6")
        {
            ChangeStorage();
        }
        else if (choose == "7")
        {
            ChangeUsers();
        }
        else if (choose == "8")
        {
            // Отчет о прибыли
        }
        else if (choose == "0")
        {
            std::cout << "Подтвердить закрытие магазина? 1 - Да, 2 - Нет\nВвод: ";
            Getline(choose);
            if (choose == "1")
            {
                setColor(9);
                std::cout << "Магазин успешно закрыт";
                resetColor();
                break;
            }
            else if (choose == "2")
            {
                std::cout << "Отмена операции закрытия магазина\n";
                setColor(9);
                std::cout << "Продолжение работы";
                resetColor();
            }
            else
            {
                Err();
            }

        }
        else
        {
            if (storageSize <= 0)
            {
                setColor(4);
                std::cout << "Склад пустой!\n";
                resetColor();
            }
            Err();
        }
    }
}

bool CheckLogin(const std::string& str)
{
    for (size_t i = 0; i < userSize; i++)
    {
        if (str == loginArr[i])
        {
            std::cout << "Такой пользователь существует!\n";
            Sleep(1500);
            return false;
        }
    }


    if (str.size() < 5 || str.size() >= 20)
    {
        setColor(4);
        std::cout << "Недопустимая длина логина. От 5 до 20 символов\n";
        resetColor();

        Sleep(1500);
        return false;
    }

    std::unordered_set<char> specialSymbols;
    for (char i = 'A'; i <= 'Z'; i++)
    {
        specialSymbols.insert(i);
    }
    for (char i = 'a'; i <= 'z'; i++)
    {
        specialSymbols.insert(i);
    }

    for (char symb : str)
    {
        if (!specialSymbols.count(symb))
        {
            setColor(4);
            std::cout << "Некорректные символы в логине\n\n";
            resetColor();
            Sleep(1500);
            return false;
        }
    }
    return true;
}

bool CheckPass(const std::string& str)
{
    if (str.size() < 5 || str.size() >= 64)
    {
        setColor(4);
        std::cout << "Недопустимая длина пароля! От 5 до 64 символов\n";
        resetColor();
        Sleep(1500);
        return false;
    }

    int symbolsCount = 0;
    std::unordered_set<char> specialSymbols;
    std::unordered_set<char> passSymbols{ '!', '@', '#', '%', '^', '&', '*', '(',')', '-', '_', '=', '+', '/', '?', '|', '\\', '\"', '\'', ',', '.', '>', '<', '~', '`', ':', ';', '{','}', '[', ']' };

    for (char i = '!'; i <= '~'; i++)
    {
        specialSymbols.insert(i);
    }

    for (char symb : str)
    {
        if (!specialSymbols.count(symb))
        {
            setColor(4);
            std::cout << "Некорректные символы в пароле\n\n";
            resetColor();

            Sleep(1500);
            return false;
        }
    }

    for (char symb : str)
    {
        if (passSymbols.count(symb))
        {
            symbolsCount++;
            if (symbolsCount == 3)
            {
                return true;
            }
        }
    }
    setColor(4);
    std::cout << "Требуется минимум 3 специальных символа\n\n";
    Sleep(1500);
    return false;
}

//  -------------------------------------------------- ФУНКЦИИ УЧЕТНЫХ ЗАПИСЕЙ -------------------------------------------
void AddNewUser()
{
    std::string newLogin, newPass, newRole, choose;
    bool exit = true;

    while (true)
    {
        exit = true;

        // Ввод логина
        while (true)
        {
            system("cls");
            std::cout << "\tСоздание нового пользователя\n";
            std::cout << "Введите логин нового пользователя или \"exit\": ";
            Getline(newLogin);
            if (newLogin == "exit")
            {
                std::cout << "Операция добавления пользователя прервана!\n\n";
                Sleep(1500);
                exit = false;
                break;
            }

            if (CheckLogin(newLogin))
            {
                break;
            }
        }
        if (!exit) break;

        // Ввод пароля
        while (true)
        {
            system("cls");
            std::cout << "\tСоздание нового пользователя\n";
            std::cout << "Введите пароль нового пользователя или \"exit\": ";
            Getline(newPass);
            if (newPass == "exit")
            {
                std::cout << "Операция добавления пользователя прервана!\n\n";
                Sleep(1500);
                exit = false;
                break;
            }
            if (CheckPass(newPass))
            {
                break;
            }
        }
        if (!exit) break;

        // Выбор роли
        while (true)
        {
            system("cls");
            std::cout << "\tСоздание нового пользователя\n";
            std::cout << "Выберите роль нового пользователя или \"exit\":\n";
            std::cout << "1 - Администратор\n2 - Сотрудник\nВыбор: ";
            Getline(choose);
            if (choose == "exit")
            {
                std::cout << "Операция добавления пользователя прервана!\n\n";
                Sleep(1500);
                exit = false;
                break;
            }
            if (choose == "1")
            {
                newRole = userStatus[1];
                break;
            }
            else if (choose == "2")
            {
                newRole = userStatus[2];
                break;
            }
            else
            {
                Err();
            }
        }
        if (!exit) break;

        // Подтверждение
        while (true)
        {
            system("cls");
            std::cout << "Пользователь: " << newLogin << "\n";
            std::cout << "Пароль: " << newPass << "\n";
            std::cout << "Роль: " << newRole << "\n\n";
            std::cout << "Подтвердить?\n1 - Да\n2 - Нет\nВыбор: ";
            Getline(choose);
            if (choose == "1")
            {
                userSize++;
                std::string* loginArrTemp = new std::string[userSize];
                std::string* passArrTemp = new std::string[userSize];
                std::string* statusArrTemp = new std::string[userSize];
                double* awardArrTemp = new double[userSize];


                SwapArr(loginArrTemp, loginArr, userSize - 1);
                SwapArr(passArrTemp, passArr, userSize - 1);
                SwapArr(statusArrTemp, statusArr, userSize - 1);
                SwapArr(awardArrTemp, awardArr, userSize - 1);


                loginArrTemp[userSize - 1] = newLogin;
                passArrTemp[userSize - 1] = newPass;
                statusArrTemp[userSize - 1] = newRole;
                awardArrTemp[userSize - 1] = 0.0;

                delete[] loginArr;
                delete[] passArr;
                delete[] statusArr;
                delete[] awardArrTemp;

                loginArr = loginArrTemp;
                passArr = passArrTemp;
                statusArr = statusArrTemp;
                setColor(2);
                std::cout << "Пользователь успешно добавлен!\n\n";
                resetColor();
                Sleep(1500);
                break;
            }
            else if (choose == "2")
            {
                std::cout << "Отмена\n";
                Sleep(1500);
                break;
            }
            else
            {
                Err();
            }
        }
        break;
    }
}

// админ НЕ МОЖЕТ МЕНЯТЬ ПАРОЛИ ДРУГИМ АДМИНАМ -----------------
void ChangePass()
{
    std::string newPass1, newPass2, choose;
    int userNumber = 0;
    int isAdmin = 0;

    while (true)
    {
        if (currentStatus == userStatus[0])
        {

            ShowAccount(1);
            isAdmin = 0;
        }
        else
        {
            ShowAccount();
            isAdmin = 1;
        }

        std::cout << "\nВыберите номер пользователя для смены пароля или \"exit\"для выхода - ";
        Getline(choose);
        if (choose == "exit")
        {
            std::cout << "Отмена изменения пароля!\n";
            Sleep(1500);
            break;
        }
        else if (IsNumber(choose))
        {
            userNumber = std::stoi(choose);
            if (userNumber < isAdmin || userNumber > userSize - 1)
            {
                std::cout << "Пользователь с таким номером не существует!\n";
                Sleep(1500);
            }
            else
            {
                while (true)
                {
                    system("cls");

                    if (currentStatus == userStatus[1] && statusArr[userNumber] == userStatus[1])
                    {
                        std::cout << "Нельзя менять пароли Администраторам!\n";
                        Sleep(1500);
                        break;
                    }

                    std::cout << "Введите новый пароль для пользователя" << loginArr[userNumber] << " - ";
                    Getline(newPass1);
                    std::cout << "Подтвердите пароль для пользователя" << loginArr[userNumber] << " - ";
                    Getline(newPass2);
                    if (CheckPass(newPass1) && CheckPass(newPass2) && newPass1 == newPass2)
                    {
                        passArr[userNumber] = newPass1;
                        std::cout << "Успешно\n";
                        Sleep(1500);
                        break;
                    }
                    else
                    {
                        std::cout << "Повторите попытку\n";
                        Sleep(1500);
                    }
                }
            }
        }
        else
        {
            Err();
        }

    }
}

void DeleteUser()
{
    std::string chooseNumber, checkPass, choose;
    int userNumber = 0, isAdmin = 0;

    while (true)
    {
        if (currentStatus == userStatus[0])
        {
            if (userSize < 2)
            {
                std::cout << "Нет доступных пользователей для удаления!\n";
                Sleep(1500);
                return;
            }
        }

        else if (currentStatus == userStatus[1])
        {
            if (staffCount < 1)
            {
                std::cout << "Нет доступных пользователей для удаления!\n";
                Sleep(1500);
                return;
            }
        }

        ShowAccount();
        isAdmin = 1;

        std::cout << "\nВыберите номер пользователя для удаления или \"exit\"для выхода - ";
        Getline(choose);
        if (choose == "exit")
        {
            std::cout << "Отмена удаления пароля!\n";
            Sleep(1500);
            break;
        }
        else if (IsNumber(choose))
        {
            userNumber = std::stoi(choose);

            if (userNumber < isAdmin || userNumber > userSize - 1)
            {
                std::cout << "Пользователя с таким номером не существует!\n";
                Sleep(1500);
                break;
            }

            while (true)
            {
                system("cls");

                if (currentStatus == userStatus[1] && statusArr[userNumber] != userStatus[2])
                {
                    std::cout << "Нельзя удалять администратора\n";
                    Sleep(1500);
                    break;
                }

                std::cout << "Удаление пользователя - " << loginArr[userNumber] << "\n";
                std::cout << "Для подтверждения введите пароль супер администратора или\"exit\"для выхода - ";
                Getline(checkPass);

                if (checkPass == "exit")
                {
                    std::cout << "Отмена удаления пользователя - " << loginArr[userNumber] << "\n\n";
                    Sleep(1500);
                    break;
                }

                else if (checkPass == passArr[0])
                {
                    if (statusArr[userNumber] == userStatus[2])
                    {
                        staffCount--;
                    }

                    userSize--;
                    std::string* loginArrTemp = new std::string[userSize];
                    std::string* passArrTemp = new std::string[userSize];
                    std::string* statusArrTemp = new std::string[userSize];
                    double* awardArrTemp = new double[userSize];
                    for (size_t i = 0, c = 0; i < userSize; i++, c++)
                    {
                        if (userNumber == c)
                        {
                            c++;
                        }
                        loginArrTemp[i] = loginArr[c];
                        passArrTemp[i] = passArr[c];
                        statusArrTemp[i] = statusArr[c];
                        awardArrTemp[i] = awardArr[c];
                    }
                    std::swap(loginArrTemp, loginArr);
                    std::swap(passArrTemp, passArr);
                    std::swap(statusArrTemp, statusArr);

                    delete[]loginArrTemp, passArrTemp, statusArrTemp, awardArrTemp;
                    std::cout << "Идет подготовка... ";
                    Sleep(2000);
                    std::cout << "Пользователь успешно удалён!\n\n";
                    Sleep(1500);
                    break;

                }
                else
                {
                    std::cout << "Некорректный пароль\n";
                    Sleep(1500);
                }
            }
        }
        else
        {
            Err();
        }
    }



}



//  -------------------------------------------------- ФУНКЦИИ СКЛАДА  ---------------------------------------
bool IsNumber(const std::string& str)
{
    if (str.empty() || str.size() >= 10)
    {
        Error();
        return false;
    }

    for (std::size_t i = 0; i < str.size(); i++)
    {
        if (!std::isdigit(str[i]))
        {
            Error();
            return false;
        }
    }
    return true;
}

void CreateStorage()
{
    const int staticSize = 10;
    int id[staticSize]{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    std::string name[staticSize]{
        "Яблоки", "Мясо", "Вода", "Рис", "Гречка",
        "Бананы", "Специи", "Хлеб", "Мука", "Томаты"
    };
    unsigned int count[staticSize]{ 32, 54, 213, 65, 23, 88, 433, 42, 66, 100 };
    double price[staticSize]{ 120.0, 400.0, 75.0, 88.0, 90.0, 123.0, 54.0, 70.5, 87.0, 143.4 };

    if (staticStorageCreated)
    {
        delete[] idArr;
        delete[] nameArr;
        delete[] countArr;
        delete[] priceArr;
        staticStorageCreated = false;
    }

    storageSize = staticSize;
    idArr = new int[storageSize];
    nameArr = new std::string[storageSize];
    countArr = new unsigned int[storageSize];
    priceArr = new double[storageSize];

    staticStorageCreated = true;

    SwapArr(idArr, id, storageSize);
    SwapArr(priceArr, price, storageSize);
    SwapArr(countArr, count, storageSize);
    SwapArr(nameArr, name, storageSize);
}


void AddNewstorage()
{

    std::string choose;
    std::cout << "Создание склада с нуля\n";
    Sleep(2000);
    while (true)
    {

        std::cout << "Введите пароль супер администратора, чтобы начать заполнение склада или \"exit\" чтобы выйти ";
        std::cout << "Вы хотите продолжить заполнение склада? 1 - Да, 2 - Нет\nВвод: ";
        Getline(choose);
        if (choose == "1")
        {
            AddNewItem();
        }
        else if (choose == "2")
        {
            ShowSuperAdminMenu();
            break;
        }



        else
        {
            Err();
        }



    }





}



void ShowStorage(int mode)
{
    system("cls");

    if (mode == 0)
    {
        std::cout << "ID\t" << std::left << std::setw(25) << "Название товара" << "Цена\t\t" << "Количество\n";
        std::cout << std::string(60, '-') << std::endl;

        for (std::size_t i = 0; i < storageSize; i++)
        {
            std::cout << idArr[i] << "\t" << std::left << std::setw(25) << nameArr[i]
                << priceArr[i] << " Рублей\t" << countArr[i] << "\n";

        }
        system("pause");
    }
    else if (mode == 1)
    {
        std::cout << "ID\t" << std::left << std::setw(25) << "Название товара" << "Количество\n";
        std::cout << std::string(50, '-') << std::endl;

        for (std::size_t i = 0; i < storageSize; i++)
        {
            std::cout << idArr[i] << "\t" << std::left << std::setw(25) << nameArr[i] << countArr[i] << "\n";
        }
    }
    else if (mode == 2)
    {
        std::cout << "ID\t" << std::left << std::setw(25) << "Название товара" << "Цена\n";
        std::cout << std::string(45, '-') << std::endl;

        for (std::size_t i = 0; i < storageSize; i++)
        {
            std::cout << idArr[i] << "\t" << std::left << std::setw(25) << nameArr[i] << priceArr[i] << " Рублей\n";
        }
    }
    else if (mode == 3)
    {
        std::cout << "ID\t" << std::left << std::setw(25) << "Название товара" << "\n";
        std::cout << std::string(35, '-') << std::endl;

        for (std::size_t i = 0; i < storageSize; i++)
        {
            std::cout << idArr[i] << "\t" << std::left << std::setw(25) << nameArr[i] << "\n";
        }
    }
    else
    {
        setColor(4);
        std::cout << "Ошибка режима отображения\n\n";
        resetColor();
    }
}

void AddStorageItem()
{
    std::string chooseId, chooseCount, choose;
    int id = 0;
    unsigned int count = 0;

    while (true)
    {
        system("cls");
        ShowStorage(1);
        std::cout << "\nВведите ID товара или \"exit\" для выхода: ";
        Getline(chooseId);
        if (chooseId == "exit")
        {
            setColor(4);
            std::cout << "Отмена операции пополнения\n";
            resetColor();
            Sleep(1500);
            break;
        }

        std::cout << "Введите количество товара для пополнения: ";
        Getline(chooseCount);

        if (IsNumber(chooseId) && IsNumber(chooseCount))
        {
            id = std::stoi(chooseId) - 1;
            count = std::stoi(chooseCount);

            if (id < 0 || id >= storageSize || count <= 0 || count > 199)
            {
                setColor(4);
                std::cout << "Некорректный ID или количество! Максимальное количество 199\n";
                resetColor();
                Sleep(1500);
            }
            else
            {
                std::cout << std::left << std::setw(25) << nameArr[id] << "\t"
                    << countArr[id] << " --> " << countArr[id] + count << "\n\n";
                std::cout << "Подтвердить?\n1 - Да\n2 - Нет\nВыбор: ";
                Getline(choose);

                if (choose == "1")
                {
                    countArr[id] += count;
                    setColor(2);
                    std::cout << "Товар успешно пополнен!\n\n";
                    resetColor();
                    Sleep(1500);
                    break;
                }
                else if (choose == "2")
                {
                    setColor(4);
                    std::cout << "Отмена пополнения товара\n";
                    resetColor();
                    Sleep(1500);
                }
                else
                {
                    Err();
                }
            }
        }
    }
}

void RemoveStorageItem()
{
    std::string chooseId, chooseCount, choose;
    int id = 0;
    unsigned int count = 0;

    while (true)
    {
        system("cls");
        ShowStorage(1);
        std::cout << "\nВведите ID товара или \"exit\" для выхода: ";
        Getline(chooseId);
        if (chooseId == "exit")
        {
            setColor(4);
            std::cout << "Отмена операции списания товара\n";
            resetColor();
            Sleep(1500);
            break;
        }

        std::cout << "Введите количество товара для списания: ";
        Getline(chooseCount);

        if (IsNumber(chooseId) && IsNumber(chooseCount))
        {
            id = std::stoi(chooseId) - 1;
            count = std::stoi(chooseCount);

            if (id < 0 || id >= storageSize || count <= 0 || count > countArr[id])
            {
                setColor(4);
                std::cout << "Некорректный ID или количество!\n";
                resetColor();
                Sleep(1500);
            }
            else
            {
                std::cout << std::left << std::setw(25) << nameArr[id] << "\t"
                    << countArr[id] << " --> " << countArr[id] - count << "\n\n";
                std::cout << "Подтвердить?\n1 - Да\n2 - Нет\nВыбор: ";
                Getline(choose);

                if (choose == "1")
                {
                    countArr[id] -= count;
                    setColor(2);
                    std::cout << "Товар успешно списан!\n\n";
                    resetColor();
                    Sleep(1500);
                    break;
                }
                else if (choose == "2")
                {
                    setColor(4);
                    std::cout << "Отмена списания товара\n";
                    resetColor();
                    Sleep(1500);
                }
                else
                {
                    Err();
                }
            }
        }
    }
}

// ИСПРАВЛЕННАЯ ФУНКЦИЯ ИЗМЕНЕНИЯ ЦЕНЫ
void ChangePrice()
{
    std::string chooseId, newPrice, choose;
    int id = 0;
    double price = 0.0;

    while (true)
    {
        system("cls");
        ShowStorage(2);
        std::cout << "\nВведите ID товара или \"exit\" для выхода: ";
        Getline(chooseId);
        if (chooseId == "exit")
        {
            setColor(4);
            std::cout << "Отмена операции изменения цены\n";
            resetColor();
            Sleep(1500);
            break;
        }

        std::cout << "Введите новую цену товара: ";
        Getline(newPrice);

        if (IsNumber(chooseId) && IsNumber(newPrice))
        {
            id = std::stoi(chooseId) - 1;
            price = std::stod(newPrice);

            if (id < 0 || id >= storageSize || price < 0.0 || price > 3000)
            {
                setColor(4);
                std::cout << "Некорректный ID или цена! Максимальная цена 3000\n";
                resetColor();
                Sleep(1500);
            }
            else
            {
                std::cout << std::left << std::setw(25) << nameArr[id] << "\t"
                    << priceArr[id] << " --> " << price << "\n\n";
                std::cout << "Подтвердить?\n1 - Да\n2 - Нет\nВыбор: ";
                Getline(choose);

                if (choose == "1")
                {
                    priceArr[id] = price;
                    setColor(2);
                    std::cout << "Цена успешно изменена!\n\n";
                    resetColor();
                    Sleep(1500);
                    break;
                }
                else if (choose == "2")
                {
                    setColor(4);
                    std::cout << "Отмена изменения цены\n";
                    resetColor();
                    Sleep(1500);
                }
                else
                {
                    Err();
                }
            }
        }
    }
}

void AddNewItem()
{
    std::string newName, newPrice, newCount, choose;
    double price = 0.0;
    unsigned int count = 0;
    bool exit = true;

    while (true)
    {
        while (true)
        {
            system("cls");
            std::cout << "\tДобавление нового товара!\n\nВведите \"exit\" для прекращения операции\n\n";
            std::cout << "Введите название нового товара: ";
            Getline(newName);
            if (newName == "exit")
            {
                setColor(4);
                std::cout << "Операция добавления товара прервана!\n\n";
                resetColor();
                Sleep(1500);
                exit = false;
                break;
            }

            if (newName.empty() || newName.size() >= 60)
            {
                setColor(4);
                std::cout << "Ошибка названия. Максимальная длина 60 символов\n";
                resetColor();
                Sleep(1500);
            }
            else
            {
                break;
            }
        }
        if (!exit)
        {
            break;
        }

        while (true)
        {
            system("cls");
            std::cout << "\tДобавление нового товара!\n\nВведите \"exit\" для прекращения операции\n\n";
            std::cout << "Введите количество нового товара: ";
            Getline(newCount);
            if (newCount == "exit")
            {
                setColor(4);
                std::cout << "Операция добавления товара прервана!\n\n";
                resetColor();
                Sleep(1500);
                exit = false;
                break;
            }
            if (IsNumber(newCount))
            {
                count = std::stoi(newCount);
                if (count > 199)
                {
                    setColor(4);
                    std::cout << "Ошибка максимального количества товара. Не более 199 ед.\n";
                    resetColor();
                    Sleep(1500);
                }
                else
                {
                    break;
                }
            }
        }
        if (!exit)
        {
            break;
        }


        while (true)
        {
            system("cls");
            std::cout << "\tДобавление нового товара!\n\nВведите \"exit\" для прекращения операции\n\n";
            std::cout << "Введите цену нового товара: ";
            Getline(newPrice);
            if (newPrice == "exit")
            {
                setColor(4);
                std::cout << "Операция добавления товара прервана!\n\n";
                resetColor();
                Sleep(1500);
                exit = false;
                break;
            }
            if (IsNumber(newPrice))
            {
                price = std::stod(newPrice);
                if (price > 3000)
                {
                    setColor(4);
                    std::cout << "Ошибка: слишком высокая цена.\n";
                    resetColor();
                    Sleep(1500);
                }
                else
                {
                    break;
                }
            }
        }
        if (!exit) break;

        while (true)
        {
            system("cls");
            std::cout << "Новый товар: " << newName << "\n";
            std::cout << "Количество: " << count << "\n";
            std::cout << "Цена: " << price << "\n\n";
            std::cout << "Подтвердить?\n1 - Да\n2 - Нет\nВыбор: ";
            Getline(choose);
            if (choose == "1")
            {
                storageSize++;
                int* idArrTemp = new int[storageSize];
                std::string* nameArrTemp = new std::string[storageSize];
                unsigned int* countArrTemp = new unsigned int[storageSize];
                double* priceArrTemp = new double[storageSize];

                SwapArr(idArrTemp, idArr, storageSize - 1);
                SwapArr(nameArrTemp, nameArr, storageSize - 1);
                SwapArr(countArrTemp, countArr, storageSize - 1);
                SwapArr(priceArrTemp, priceArr, storageSize - 1);

                idArrTemp[storageSize - 1] = storageSize;
                nameArrTemp[storageSize - 1] = newName;
                countArrTemp[storageSize - 1] = count;
                priceArrTemp[storageSize - 1] = price;

                delete[] idArr;
                delete[] nameArr;
                delete[] countArr;
                delete[] priceArr;

                idArr = idArrTemp;
                nameArr = nameArrTemp;
                countArr = countArrTemp;
                priceArr = priceArrTemp;
                setColor(2);
                std::cout << "Товар успешно добавлен!\n\n";
                resetColor();
                Sleep(1500);
                break;
            }
            else if (choose == "2")
            {
                setColor(4);
                std::cout << "Отмена\n\n";
                resetColor();
                Sleep(1500);
                break;
            }
            else
            {
                Err();
            }
        }
        break;
    }
}

void ChangeStorage()
{
    std::string choose;
    while (true)
    {
        system("cls");
        std::cout << "1 - Добавить новый товар\n";
        std::cout << "2 - Изменить название товара\n";
        std::cout << "3 - Удалить товар\n";
        std::cout << "0 - Выйти из редактора\n";
        std::cout << "Выбор: ";
        Getline(choose);

        if (choose == "1")
        {
            AddNewItem();
        }
        else if (choose == "2" && storageSize > 0)
        {
            ChangeName();
        }
        else if (choose == "3" && storageSize > 0)
        {
            DeleteItem();
        }
        else if (choose == "0")
        {
            system("cls");
            break;
        }
        else
        {
            if (storageSize <= 0)
            {
                setColor(4);
                std::cout << "Склад пустой!\n";
                resetColor();
            }
            Err();
        }
    }
}

void ChangeName()
{
    std::string newName, choose, chooseId;
    unsigned int id = 0;

    while (true)
    {
        system("cls");
        ShowStorage(3);
        std::cout << "\nВведите ID товара или \"exit\" для выхода: ";
        Getline(chooseId);
        if (chooseId == "exit")
        {
            setColor(4);
            std::cout << "Отмена операции изменения названия\n";
            resetColor();
            Sleep(1500);
            break;
        }

        std::cout << "Введите новое название товара: ";
        Getline(newName);

        if (newName.empty() || newName.size() >= 60)
        {
            setColor(4);
            std::cout << "Ошибка названия. Максимальная длина 60 символов\n";
            resetColor();
            Sleep(1500);
        }
        else if (IsNumber(chooseId))
        {
            id = std::stoi(chooseId) - 1;
            if (id < 0 || id >= storageSize)
            {
                setColor(4);
                std::cout << "Ошибка ID!\n";
                resetColor();
                Sleep(1500);
            }
            else
            {
                std::cout << std::left << std::setw(25) << nameArr[id] << " --> " << newName << "\n\n";
                std::cout << "Подтвердить?\n1 - Да\n2 - Нет\nВыбор: ";
                Getline(choose);
                if (choose == "1")
                {
                    nameArr[id] = newName;
                    setColor(2);
                    std::cout << "Название успешно изменено!\n";
                    resetColor();
                    Sleep(1500);
                    break;
                }
                else if (choose == "2")
                {
                    std::cout << "Отмена операции\n";
                    Sleep(1500);
                }
                else
                {
                    Err();
                }
            }
        }
    }
}

void DeleteItem()
{
    std::string chooseId, choose;
    unsigned int id = 0;

    while (true)
    {
        system("cls");
        ShowStorage(3);
        std::cout << "\nВведите ID товара для удаления или \"exit\" для выхода: ";
        Getline(chooseId);
        if (chooseId == "exit")
        {
            std::cout << "Отмена операции удаления\n";
            Sleep(1500);
            break;
        }

        if (IsNumber(chooseId))
        {
            id = std::stoi(chooseId) - 1;
            if (id < 0 || id >= storageSize)
            {
                std::cout << "Ошибка ID\n";
                Sleep(1500);
            }
            else
            {
                std::cout << "Удаляемый товар - " << std::left << std::setw(25) << nameArr[id] << "\n\n";
                std::cout << "Подтвердить?\n1 - Да\n2 - Нет\nВыбор: ";
                Getline(choose);
                if (choose == "1")
                {
                    storageSize--;
                    int* idArrTemp = new int[storageSize];
                    std::string* nameArrTemp = new std::string[storageSize];
                    unsigned int* countArrTemp = new unsigned int[storageSize];
                    double* priceArrTemp = new double[storageSize];

                    for (std::size_t i = 0, c = 0; i < storageSize; i++, c++)
                    {
                        if (id == c)
                        {
                            c++;
                        }
                        idArrTemp[i] = i + 1;
                        nameArrTemp[i] = nameArr[c];
                        countArrTemp[i] = countArr[c];
                        priceArrTemp[i] = priceArr[c];
                    }

                    delete[] idArr;
                    delete[] nameArr;
                    delete[] countArr;
                    delete[] priceArr;

                    idArr = idArrTemp;
                    nameArr = nameArrTemp;
                    countArr = countArrTemp;
                    priceArr = priceArrTemp;

                    std::cout << "Товар пользователь удален!\n\n";
                    Sleep(1500);
                    break;
                }
                else if (choose == "2")
                {
                    std::cout << "Отмена операции удаления!\n";
                    Sleep(1500);
                }
                else
                {
                    Err();
                }
            }
        }
    }
}

void ShowAccount(int mode)
{
    if (mode == 0)
    {
        system("cls");
        std::cout << "ID\t" << std::left << std::setw(15) << "Логин" << std::setw(15) << "Пароль" << std::setw(25) << "Роль" << std::endl;
        std::cout << std::string(60, '-') << std::endl;

        for (std::size_t i = 1; i < userSize; i++)
        {
            std::cout << i << "\t" << std::left << std::setw(15) << loginArr[i] << std::setw(15) << passArr[i] << std::setw(25) << statusArr[i] << std::endl;
        }
        Sleep(1500);
    }
    else if (mode == 1)
    {
        system("cls");
        std::cout << "ID\t" << std::left << std::setw(15) << "Логин" << std::setw(15) << "Пароль" << std::setw(25) << "Роль" << std::endl;
        std::cout << std::string(60, '-') << std::endl;

        for (std::size_t i = 0; i < userSize; i++)
        {
            std::cout << i << "\t" << std::left << std::setw(15) << loginArr[i] << std::setw(15) << passArr[i] << std::setw(25) << statusArr[i] << std::endl;
        }
        system("pause");
    }




}

void ChangeUsers()
{
    std::string choose;
    while (true)
    {
        system("cls");
        std::cout << "1 - Добавить нового пользователя\n";
        std::cout << "2 - Показать пользователей\n";
        std::cout << "3 - Изменить пароль пользователя\n";
        std::cout << "4 - Удалить пользователя\n";
        std::cout << "0 - Выйти из редактора\n";
        std::cout << "Выбор: ";
        Getline(choose);

        if (choose == "1")
        {
            AddNewUser();
        }
        else if (choose == "2" && userSize > 1)
        {
            ShowAccount();
        }
        else if (choose == "3" && userSize > 1)
        {
            ChangePass();
        }
        else if (choose == "4" && userSize > 1)
        {
            DeleteUser();
        }
        else if (choose == "0")
        {
            system("cls");
            break;
        }
        else
        {
            if (userSize <= 1)
            {
                setColor(4);
                std::cout << "Пользователей нет\n";
                resetColor();
            }
            Err();
        }
    }
}

// -------------------------------------------------- ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ  --------------------------------------

void setColor(int color)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}
void resetColor()
{
    setColor(7);
}

template<typename T>
void SwapArr(T* Arr, T* Arr2, std::size_t SizeArr)
{
    for (std::size_t i = 0; i < SizeArr; i++)
    {
        Arr[i] = Arr2[i];
    }
}

inline void Getline(std::string& str)
{
    setColor(6);
    std::getline(std::cin, str, '\n');
    resetColor();

    if (std::cin.fail())
    {
        std::cin.clear();
        std::cin.ignore(365000, '\n');

    }
}

inline void Err(int time)
{
    setColor(4);
    std::cout << "Некорректный ввод!\n";
    resetColor();
    Sleep(time);
}

void Error()
{
    setColor(4);
    std::cout << "Некорректный ввод!\n";
    std::cout << "Введенные данные не являются числом\n\n";
    resetColor();
    Sleep(1500);
}