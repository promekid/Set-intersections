#include <iostream>
#include <set>
#include <random>
#include <format>

void print_set(const std::set<unsigned> &num)
{
    for(auto &x : num)
        std::cout << std::format("{} ", x);
    std::cout << std::endl;
}

std::set<unsigned> insert_random_set(int amount)
{
    std::set<unsigned> num;
    std::mt19937 engine(std::random_device{}());
    std::uniform_int_distribution<unsigned> dis(10, 50);
    for(int i = 0; i < amount; i++)
    {
        int it = dis(engine);
        num.insert(it);
    }
    return num;
}

void intersection(const std::set<unsigned> &num1, const std::set<unsigned> &num2)
{
    std::set<unsigned> num;
    for(int i : num1)
    {
        if(num2.find(i) != num2.end())
            num.insert(i);
    }
    if(!num.empty())
    {
        std::cout << "Intersection set: \t\t";
        print_set(num);
    }
    else std::cout << "No intersections\n";
}

void union_set(const std::set<unsigned> &num1, const std::set<unsigned> &num2)
{
    std::set<unsigned> num;
    std::merge(num1.begin(), num1.end(), num2.begin(), num2.end(), inserter(num, num.begin()));
    std::cout << "Union set: \t\t\t";
    print_set(num);
}

void difference(const std::set<unsigned> &num1, const std::set<unsigned> &num2)
{
    std::set<unsigned> num;

    for(int i : num1)
    {
        if(num2.find(i) == num2.end())
            num.insert(i);
    }
    if(!num.empty())
    {
        std::cout << "Difference set: \t\t";
    print_set(num);
    }
    else std::cout << "No difference\n";
}

bool subset(const std::set<unsigned> &num1, const std::set<unsigned> &num2)
{
    if(num1.empty())
        return true;
    for(int i : num1)
    {
        if(num2.find(i) == num2.end()) return false;
    }

    return true;
}

void symmetric_difference(const std::set<unsigned> &num1, const std::set<unsigned> &num2)
{
    std::set<unsigned> num;
    for(int i : num1)
    {
        if(num2.find(i) == num2.end())
            num.insert(i);
    }
    for(int i : num2)
    {
        if(num1.find(i) == num1.end())
            num.insert(i);

    }
    if(!num.empty())
    {
        std::cout << "Symmetry difference set: \t";
        print_set(num);
    }
    else std::cout << "No difference\n";
}

bool isIdentical(const std::set<unsigned> &num1, const std::set<unsigned> &num2)
{
    if(num1.size() == num2.size())
    {
        if(num1 == num2)
            return true;
        else return false;
    }


    return false;
}

int main()
{
    int amount = 10;

    std::set<unsigned> num1 = insert_random_set(amount);
    std::set<unsigned> num2 = insert_random_set(amount);

    std::cout << "Set 1: \t\t\t\t";
    print_set(num1);
     std::cout << "Set 2: \t\t\t\t";
    print_set(num2);
    intersection(num1, num2);
    union_set(num1, num2);
    difference(num1, num2);
    symmetric_difference(num1, num2);
    subset(num1, num2) ? std::cout << "Set 1 is a subset of the set 2\n" : std::cout << "Set 1 is NOT a subset of the set 2\n";
    isIdentical(num1, num2) ? std::cout << "Sets are identical\n" : std::cout << "Sets are NOT identical\n";
    return 0;
}
