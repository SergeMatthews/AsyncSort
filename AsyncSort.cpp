#include <iostream>
#include <list>
#include <future>
#include <algorithm>


void MinValue(std::list<int>& lst, std::list<int>::iterator& elemIt, std::promise<std::list<int>::iterator> Pr)
{
    auto minIt = std::min_element(elemIt, lst.end());

    if (minIt == lst.end())
        return;
    Pr.set_value(minIt);
}


int main()
{
    std::list<int> list1{ 5, 7, 85, 65, 4, 86, 12, 98, 79, 98, 6565, 3, 9, 78, 10, 35, 78, 41, 98, 33, 87, 54, 56, 11, 88 };

    for (auto n : list1)
        std::cout << n << ' ';
    std::cout << std::endl;

    for (auto it = list1.begin(); it != list1.end(); ++it)
    {
        std::promise<std::list<int>::iterator> Pr;
        std::future<std::list<int>::iterator> Ft;
        Ft = Pr.get_future();
        auto res = async(MinValue, std::ref(list1), std::ref(it), std::move(Pr));
        Ft.wait();
        
        std::swap(*Ft.get(), *it);
    }

    for (auto n : list1)
        std::cout << n << ' ';
    std::cout << std::endl;

    return EXIT_SUCCESS;
}
