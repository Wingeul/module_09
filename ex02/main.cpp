#include "PmergeMe.hpp"


int main (int argc, char **argv)
{
    try
    {
        if (argc < 2 )
            throw ": Enter args";
        std::vector<int> Vec;
        std::deque<int> Deq;
        double vectorSortingTime;
        double dequeSortingTime;
        int number;
        for (int index = 1; index < argc; index++)
        {
            std::stringstream readstring(argv[index]);
            if (!(readstring >> number) || !(readstring.eof()))
                throw "";
            if (number < 0)
                throw ": Negative number !";
            Vec.push_back(number);
            Deq.push_back(number);
        }


        std::cout << std::endl;
        print_before(Vec);
        caluclateTime(Vec, Deq , vectorSortingTime, dequeSortingTime);
        print_after(Vec, vectorSortingTime, dequeSortingTime, argc);
    }
    catch(const char *errorMsg)
    {
        std::cout << "Error " << errorMsg << std::endl;
    }

}