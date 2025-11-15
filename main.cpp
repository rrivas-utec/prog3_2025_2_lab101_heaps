#include <iostream>
#include <vector>
#include <deque>
#include "heap.h"

void test_1() {
    const std::vector<int> v1 = {7, 15, 23, 9, 12, 6, 18, 2, 10};
    utec::heap<int> pq(std::less<int>{}, v1); // Max Heap
    std::vector<int> v2;
    while (!pq.empty()) {
        v2.emplace_back(pq.top());
        pq.pop();
    }
    for (const auto &i : v2) {
        std::cout << i << " ";
    }
}

void test_2() {
    const std::vector<int> v1 = {7, 15, 23, 9, 12, 6, 18, 2, 10};
    utec::heap<int, std::vector<int>, std::greater<>> pq(std::greater<>{}, v1); // Min Heap
    std::vector<int> v2;
    while (!pq.empty()) {
        v2.emplace_back(pq.top());
        pq.pop();
    }
    for (const auto &i : v2) {
        std::cout << i << " ";
    }
}

void test_3() {
    const std::deque<int> d1 = {7, 15, 23, 9, 12, 6, 18, 2, 10};
    utec::heap<int> pq(d1.begin(), d1.end()); // Max Heap
    std::vector<int> v2;
    while (!pq.empty()) {
        v2.emplace_back(pq.top());
        pq.pop();
    }
    for (const auto &i : v2) {
        std::cout << i << " ";
    }
}

class Person {
    std::string name;
    int age{};
    double height{};
    double incomes{};
public:
    Person() = default;
    Person(std::string name, const int age, const double height = 0, const double incomes = 0):
        name(std::move(name)), age(age), height(height), incomes(incomes) {}
    friend std::ostream &operator<<(std::ostream &os, const Person &person) {
        os << person.name << " " << person.age << " " << person.height << " " << person.incomes;
        return os;
    }
    bool operator<(const Person &other) const {
        return age < other.age;
    }
    bool operator>(const Person &other) const {
        return age > other.age;
    }

    [[nodiscard]] int get_age() const { return age; }
    [[nodiscard]] double get_height() const { return height; }
    [[nodiscard]] double get_incomes() const { return incomes; }

};

void test_4() {
    Person p1("John", 23);
    Person p2("Jane", 34);
    Person p3("Mary", 35);
    Person p4("Claus", 80);
    Person p5("Teresa", 58);

    utec::heap<Person> pq; // Max Heap
    pq.push(p1);
    pq.push(p2);
    pq.push(p3);
    pq.push(p4);
    pq.push(p5);
    std::cout << pq.top() << std::endl;
}

void test_5() {
    Person p1("John", 23);
    Person p2("Jane", 34);
    Person p3("Mary", 35);
    Person p4("Claus", 80);
    Person p5("Teresa", 58);

    utec::heap<Person, std::vector<Person>, std::greater<>> pq; // Min Heap
    pq.push(p1);
    pq.push(p2);
    pq.push(p3);
    pq.push(p4);
    pq.push(p5);
    std::cout << pq.top() << std::endl;
}

template <class PriorityQueue>
void print_pq(PriorityQueue pq) {
    while (!pq.empty()) {
        std::cout << pq.top() << std::endl;
        pq.pop();
    }
    std::cout << std::string(20, '-') << std::endl;
}

void test_6() {
    std::vector<Person> persons = {
        Person("John", 23, 1.70, 2000),
        Person("Jane", 34, 1.55, 4000),
        Person("Mary", 35, 1.65, 15000),
        Person("Claus", 80, 1.48, 9000),
        Person("Teresa", 58, 1.72, 500),
    };
    auto compare_ages = [](const Person &p1, const Person &p2) { return p1.get_age() < p2.get_age(); };
    auto compare_heights = [](const Person &p1, const Person &p2) { return p1.get_height() < p2.get_height(); };
    auto compare_incomes = [](const Person &p1, const Person &p2) { return p1.get_incomes() < p2.get_incomes(); };

    utec::heap<Person, std::vector<Person>, decltype(compare_incomes)> pq1(compare_incomes, persons);
    utec::heap<Person, std::vector<Person>,
        bool(*)(const Person&, const Person&)> pq2(compare_ages, persons);
    utec::heap<Person, std::vector<Person>,
        std::function<bool(const Person&, const Person&)>> pq3(compare_heights, persons);

    print_pq(pq1);
    print_pq(pq2);
    print_pq(pq3);
}



int main() {
    // test_1();
    // test_2();
    // test_3();
    // test_4();
    // test_5();
    test_6();
  return 0;
}