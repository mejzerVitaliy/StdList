#include <iostream>
#include <vector>
#include <list>
#include "Person.h"

void Show(const std::list<int>& container);
void Show(const std::list<Person>& container);

// Конструктори

void AllContainers();
void Constructors();
void Destructor();
void Methods();
void GlobalOperatorsAndFunctions();
void ContainerAliases();
void OwnClassInContainer();
void PointersInContainer();

int main()
{
    // Тут можна викликати потрібні функції для тестування
    return 0;
}

void Show(const std::list<int>& container)
{
    if (container.empty())
    {
        std::cout << "Container is empty:\n";
    }
    else
    {
        std::cout << "Elements: ";
        for (int value : container)
        {
            std::cout << value << " ";
        }
        std::cout << std::endl;
    }

    std::cout << "Size = " << container.size() << "\n\n";
}

void Show(const std::list<Person>& container)
{
    if (container.empty())
    {
        std::cout << "Container is empty:\n";
    }
    else
    {
        std::cout << "People:\n";
        for (const Person& person : container)
        {
            std::cout << "\t";
            person.ShowInfo();
        }
    }

    std::cout << "Size = " << container.size() << "\n\n";
}

void AllContainers() {}

void Constructors()
{
    // 1. Конструктор за замовчуванням
    std::list<int> list1;
    Show(list1);

    // 2. Конструктор за замовчуванням, який приймає користувацький аллокатор
    std::allocator<int> myAllocator; // Уявімо, що ви написали свій аллокатор
    std::list<int> list2(myAllocator);
    Show(list2);

    // 3. Конструктор, що приймає std::initializer_list
    std::list<int> list3{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    Show(list3);

    // 4. Конструктор копії
    std::list<int> list4(list3);

    // 5. Конструктор переміщення
    std::list<int> list5(std::move(list4));

    // 6. Конструктор, який приймає кількість елементів
    std::list<int> list6(10);

    // 7. Конструктор, який приймає кількість елементів і їх значення
    std::list<int> list7(3, 100);

    // 8. Конструктор, який приймає 2 ітератори
    std::vector<int> vector{ 10, 20, 30 };
    std::list<int> list8(vector.cbegin(), vector.cend());
}

// Деструктор

void Destructor()
{
    // У контейнера є деструктор, в якому вся пам'ять під виділені елементи на купі
    // автоматично звільняється/видаляється. Вам не потрібно викликати деструктор явно.
    std::list<Person> container(2);
}

// Методи



void Methods()
{
    // 1. front - повертає посилання на перший елемент.
    // 2. back - повертає посилання на останній елемент.
    {
        std::cout << "---------- front & back ----------\n";

        std::list<int> list{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
        std::cout << "list.front() = " << list.front() << std::endl;
        std::cout << "list.back() = " << list.back() << std::endl;

        list.front() = 100;
        list.back() = 100;

        std::cout << "list.front() = " << list.front() << std::endl;
        std::cout << "list.back() = " << list.back() << std::endl;
    }

    // 3. get_allocator - повертає аллокатор, який прив'язаний до контейнера.
    {
        std::list<int> list;
        std::allocator<int> allocator = list.get_allocator();
    }

    // 4. operator= - дозволяє переписувати вміст контейнера новими значеннями.
    {
        std::cout << "---------- operator= ----------\n";

        std::list<int> list{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
        Show(list);

        list = { 1, 2, 3, 4, 5 }; // std::initializer_list
        Show(list);

        list = std::list<int>(10, 1); // move assignment
        Show(list);

        std::list<int> otherList{ 200, 100, 0 };
        list = otherList; // copy assignment
        Show(list);
    }

    // 5. assign - дозволяє переписувати вміст контейнера новими значеннями.
    // Схожий на оператор =, але має більше можливостей, бо може приймати більше одного параметра.
    {
        std::cout << "---------- assign ----------\n";

        std::list<int> list{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
        Show(list);

        list.assign(5, 100);    // 5 елементів, значення кожного 100
        Show(list);

        list.assign({ 1, 2, 3, 4, 5 }); // std::initializer_list
        Show(list);

        std::vector<int> vector{ 500, 499, 388 };
        list.assign(vector.cbegin(), vector.cend()); // діапазон значень через ітератори будь-якого контейнера
        Show(list);
    }

    // 6. begin - повертає ітератор на початок. Можна міняти значення.
    // 7. end - повертає ітератор на кінець (за останнім елементом).
    // 8. cbegin/cend - константні ітератори (тільки для читання).
    // 10. empty - повертає true, якщо контейнер пустий.
    {
        std::cout << "---------- empty ----------\n";
        std::list<int> list1{ 1, 2, 3 };
        std::list<int> list2;
        std::cout << (list1.empty() ? "list1 is empty" : "list1 isn't empty") << std::endl;
        std::cout << (list2.empty() ? "list2 is empty" : "list2 isn't empty") << std::endl;
    }

    // 11. size - повертає кількість елементів.
    // 12. max_size - повертає максимально можливу кількість елементів.
}

// Глобальні перезавантаження операторів і функцій

void GlobalOperatorsAndFunctions()
{
    // 1. operator== - порівнює вміст контейнерів.
    // true - якщо контейнери мають однаковий розмір і всі їх елементи рівні між собою.
    std::list<int> list1 = { 1, 2, 3 };
    std::list<int> list2 = { 1, 2, 3 };

    if (list1 == list2) std::cout << "list1 = list2\n";

    // У стандарті C++20 замість операторів 1-6 з'явився оператор <=> (тристороннє порівняння).

    // 8. std::swap - міняє місцями вміст двох контейнерів.
    std::cout << "---------- swap ----------\n";
}

// Псевдоніми контейнеру

void ContainerAliases()
{
    // Приклади:
    std::list<int>::value_type value = 10;             // int value = 10;
    std::list<int>::const_reference reference = value; // const int& reference = value;
    std::list<int>::pointer pointer = &value;          // int* pointer = &value;
}

// Використання власного класу у List

void OwnClassInContainer()
{
    std::list<Person> people;
    people.push_back(Person());
    people.cbegin()->ShowInfo();

    std::cout << "--------------------\n";

    people.emplace_back(25, "Demian");
    people.back().ShowInfo();

    std::cout << "--------------------\n";

    for (auto iterator = people.cbegin(); iterator != people.cend(); ++iterator)
    {
        iterator->ShowInfo();
    }
}