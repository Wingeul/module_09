#include "PmergeMe.hpp"

PmergeMe::PmergeMe(){};
PmergeMe::~PmergeMe(){};
PmergeMe& PmergeMe::operator=(const PmergeMe& other) {
    if (this == &other) {
        return *this; 
    }
    return *this;
};
PmergeMe::PmergeMe(const PmergeMe& other){(void)(other);
};

void PmergeMe::mergeInsertSortVector(std::vector<int> &container, int start, int end)
{
    int newEnd;
    if (start < end)
    {
        if ((end - start) < 10)
            insertSortVector(container, start, end);
        else
        {
            newEnd = start + (end - start) / 2;
            mergeInsertSortVector(container,  start, newEnd);
            mergeInsertSortVector(container, START(newEnd), end);
            mergeSortVector(container, start, newEnd, end);
        }
    }
};

void PmergeMe::mergeSortVector(std::vector<int> &container, int start, int mid, int end)
{
    int i, j , k;

    std::vector<int> left(mid - start + 1);
    std::vector<int> right(end - mid);

    for(i = 0; i < (mid - start + 1); ++i)
        left[i] = container[start + i];
    for(j = 0; j < (end - mid); ++j)
        right[j] = container[mid + 1 + j];
    i = 0;
    j = 0;
    k = start;
    while(i < (mid - start + 1) && j < (end - mid))
    {
        if (left[i] <= right[j])
            container[k++] = left[i++];
        else
            container[k++] = right[j++];
    }

    while(i < (mid - start + 1))
        container[k++] =  left[i++];
    while (j < (end - mid))
        container[k++] = right[j++];
};

void PmergeMe::insertSortVector(std::vector<int> &container, int start, int end)
{
    for(int index = START(start); index <= end; index++)
    {
        int hold = container[index];
        int j = index - 1;
        for(; j >= start && container[j] > hold; --j)
            container[j + 1] = container[j];
        container[j + 1] = hold;
    }
};

void PmergeMe::runVector(std::vector<int> &container)
{
    mergeInsertSortVector(container, 0, container.size() - 1);
};

void PmergeMe::runDeque(std::deque<int> &container)
{
    mergeInsertSortDeque(container, 0, container.size() - 1);
};

void PmergeMe::mergeInsertSortDeque(std::deque<int> &container, int start, int end)
{
    int newEnd;
    if (start < end)
    {
        if ((end - start) < 10)
            insertSortDeque(container, start, end);
        else
        {
            newEnd = start + (end - start) / 2;
            mergeInsertSortDeque(container,  start, newEnd);
            mergeInsertSortDeque(container, START(newEnd), end);
            mergeSortDeque(container, start, newEnd, end);
        }
    }
};

void PmergeMe::mergeSortDeque(std::deque<int> &container, int start, int mid, int end)
{
    int i, j , k;

    std::deque<int> left(mid - start + 1);
    std::deque<int> right(end - mid);

    for(i = 0; i < (mid - start + 1); ++i)
        left[i] = container[start + i];
    for(j = 0; j < (end - mid); ++j)
        right[j] = container[mid + 1 + j];
    i = 0;
    j = 0;
    k = start;
    while(i < (mid - start + 1) && j < (end - mid))
    {
        if (left[i] <= right[j])
            container[k++] = left[i++];
        else
            container[k++] = right[j++];
    }

    while(i < (mid - start + 1))
        container[k++] =  left[i++];
    while (j < (end - mid))
        container[k++] = right[j++];
};

void PmergeMe::insertSortDeque(std::deque<int> &container, int start, int end)
{
    for(int index = START(start); index <= end; index++)
    {
        int hold = container[index];
        int j = index - 1;
        for(; j >= start && container[j] > hold; --j)
            container[j + 1] = container[j];
        container[j + 1] = hold;
    }
};

void caluclateTime(std::vector<int> &Vcontainer, std::deque<int> &Dcontainer,double &vecTime, double &deqTime)
{
    std::clock_t start = std::clock();
    PmergeMe::runVector(Vcontainer);
    std::clock_t end = std::clock();
    double elapsed = static_cast<double>(end - start) / (CLOCKS_PER_SEC / 1000000.0);
    vecTime = elapsed;
    start = std::clock();
    PmergeMe::runDeque(Dcontainer);
    end = std::clock();
    elapsed = static_cast<double> (end - start) / (CLOCKS_PER_SEC / 1000000.0);
    deqTime = elapsed;
    
}

void print_before(std::vector<int> &Vec)
{
    std::cout << "Before: ";
    typedef std::vector<int>::const_iterator Viterator;
    for (Viterator Vit = Vec.begin(); Vit != Vec.end(); ++Vit)
		std::cout << *Vit << " ";
    std::cout << std::endl;
}

void print_after(std::vector<int> &Vec, double timevec, double timedeque, int size)
{
    std::cout << "After: ";
    typedef std::vector<int>::const_iterator Viterator;
    for (Viterator Vit = Vec.begin(); Vit != Vec.end(); ++Vit)
		std::cout << *Vit << " ";
    std::cout << std::endl;
    std::cout << std::endl << "Time to process a range of " <<  size - 1 <<  " elements with std::vector : " << timevec << " us" << std::endl;
    std::cout << "Time to process a range of " <<  size - 1 <<  " elements with std::deque :  " << timedeque << " us" << std::endl;
}

int midPoint(int start, int end)
{
    return(start + (end - start) / 2);
}