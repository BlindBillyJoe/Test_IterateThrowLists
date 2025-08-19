#include <list>
#include <functional>
#include <iostream>

int GetNext(const std::list<int>& l1, const std::list<int>& l2, const std::list<int>& l3)
{
    using iter = std::list<int>::const_iterator;
        auto compare = [](std::pair<iter, bool>& first, std::pair<iter, bool>& second, std::pair<iter, bool>& third)
        {
            const auto v1{ *first.first };
            const auto v2{ *second.first };
            const auto v3{ *third.first };

            const bool b1{ first.second };
            const bool b2{ second.second };
            const bool b3{ third.second };
            if (b1) {
                if (b2) {
                    if (b3) {
                        if (v1 < v2) {
                            return v1 < v3 ? *(first.first++) : *(third.first++);
                        } else {
                            return v2 < v3 ? *(second.first++) : *(third.first++);
                        }
                    } else {
                        return v1 < v2 ? *(first.first++) : *(second.first++);
                    }
                } else {
                    if (b3) {
                        return v1 < v3 ? *(first.first++) : *(third.first++);
                    } else {
                        return *(first.first++);
                    }
                }
            } else {
                if (b2) {
                    if (b3) {
                        return v2 < v3 ? *(second.first++) : *(third.first++);
                    } else {
                        return *(second.first++);
                    }
                } else {
                    if (b3) {
                        return *(third.first++);
                    } else {
                        throw std::runtime_error{"End of lists"};
                    }
                }
            }
        };

        static std::pair<iter, bool> it1{l1.begin(), true};
        static std::pair<iter, bool> it2{l2.begin(), true};
        static std::pair<iter, bool> it3{l3.begin(), true};

        const int result{ compare(it1, it2, it3) };

        if(it1.second && it1.first == l1.end()) { it1.second = false; }
        if(it2.second && it2.first == l2.end()) { it2.second = false; }
        if(it3.second && it3.first == l3.end()) { it3.second = false; }
        
        return result;
}

int main(int argc, char const *argv[])
{
    std::list<int> l1{-10, 1,3,4,9};
    std::list<int> l2{0,2,7,12,14};
    std::list<int> l3{5,6,8,10,11,13};

    for(int out = GetNext(l1, l2, l3);;out = GetNext(l1, l2, l3)) {
        std::cout << out << std::endl;
    }

    return 0;
}
