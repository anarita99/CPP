/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adores <adores@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 10:46:31 by adores            #+#    #+#             */
/*   Updated: 2026/12/03 11:31:57 by adores           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

PmergeMe::PmergeMe()
	: _vecComparisons(0), _dequeComparisons(0)
{
	
}

PmergeMe::~PmergeMe()
{
	
}

PmergeMe::PmergeMe(const PmergeMe &other)
{
	*this = other;
}

PmergeMe& PmergeMe::operator=(const PmergeMe &other)
{
	if(this != &other)
	{
		this->_vecNums = other._vecNums;
		this->_dequeNums = other._dequeNums;
		this->_vecComparisons = other._vecComparisons;
		this->_dequeComparisons = other._dequeComparisons;
	}
	return (*this); 
}

bool PmergeMe::validateNums(int ac, char **av)
{
	if(ac == 1)
	{
		std::cerr << "Error: Not enough arguments." << std::endl;
		return false;
	}
	for(int i = 1; i < ac; i++)
	{
		std::istringstream iss(av[i]);
		long num;
		char c;
		if(!(iss >> num) || (iss >> c))
		{
			std::cerr << "Error: needs to be a positive number int. " << std::endl;
			return false;
		}
		if(num <= 0 || num > INT_MAX)
		{
			std::cerr << "Error: needs to be a positive number int. " << std::endl;
			return false;
		}
	}
	return true;
}

size_t PmergeMe::binarySearch(const std::vector<int> &v, int value, size_t high)
{
	size_t low = 0;
	while(low < high)
	{
		size_t mid = low + (high - low) / 2;
		++_vecComparisons;
		if (value < v[mid])
			high = mid;
		else
			low = mid + 1;
	}
	return low;
}

//último + 2 × penúltimo
//por que ordem vamos ordenar os bs
std::vector<int> PmergeMe::jacobsthalOrder(size_t N)
{
	std::vector<size_t> jac;
	std::vector<int> order;
	
	jac.push_back(1);
	jac.push_back(3);

	while(jac.back() < N)
	{
		size_t k = jac.size();
		jac.push_back(jac[k - 1] + 2 * jac[k - 2]);
	}
	for (size_t k = 1; k < jac.size(); k++)
	{
		size_t top = jac[k];
		if (top > N)
			top = N;
		for (size_t i = top; i > jac[k - 1]; i--)
			order.push_back(i);
	}
	return order;
}

//winners no first e losers no second sempre
std::vector<int> PmergeMe::sortVec(std::vector<int> &_vecNums)
{
	if (_vecNums.size() <= 1)
		return _vecNums;

	std::vector< std::pair<int,int> >pairs;
	
	std::vector<int> winners;
	std::vector<int> pend;
	std::vector<int> mainChain;
	
	size_t size = _vecNums.size();
	for (size_t i = 0; i + 1 < size; i+= 2)
	{
		++_vecComparisons;
		if(_vecNums[i] > _vecNums[i + 1])
			pairs.push_back(std::make_pair(_vecNums[i], _vecNums[i + 1]));
		else
			pairs.push_back(std::make_pair(_vecNums[i + 1], _vecNums[i]));
	}
	bool hasStraggler = (size % 2 != 0);
	int straggler = 0;
	if (hasStraggler)
		straggler = _vecNums[size - 1];
	for (unsigned long i = 0; i < pairs.size(); i++)
		winners.push_back(pairs[i].first);
	winners = sortVec(winners);
	std::vector<bool> used(pairs.size(), false);
	for(size_t w = 0; w < winners.size(); w++)
	{
		for(size_t j = 0 ; j < pairs.size(); j++)
		{
			if(used[j] == false)
			{
				if(pairs[j].first == winners[w])
				{
					pend.push_back(pairs[j].second);
					used[j] = true;
					break;
				}
			}
		}
	}
	if(hasStraggler)
		pend.push_back(straggler);
	mainChain.push_back(pend[0]);
	for (size_t i = 0; i < winners.size(); i++)
		mainChain.push_back(winners[i]);

	
	std::vector<int> order = jacobsthalOrder(pend.size());
	for(size_t k = 0; k < order.size(); k++)
	{
		size_t i = order[k] - 1;
		size_t high;
		if (i < winners.size())
		{
			high = 0;
			while (true)
			{
				if (mainChain[high] == winners[i])
					break;
				high++;
			}
		}
		else
			high = mainChain.size();
		size_t pos = binarySearch(mainChain, pend[i], high);
		mainChain.insert(mainChain.begin() + pos, pend[i]);
	}
	return mainChain;
}



std::deque<int> PmergeMe::dequeJacobsthalOrder(size_t N)
{
	std::deque<size_t> jac;
	std::deque<int> order;
	
	jac.push_back(1);
	jac.push_back(3);

	while(jac.back() < N)
	{
		size_t k = jac.size();
		jac.push_back(jac[k - 1] + 2 * jac[k - 2]);
	}
	for (size_t k = 1; k < jac.size(); k++)
	{
		size_t top = jac[k];
		if (top > N)
			top = N;
		for (size_t i = top; i > jac[k - 1]; i--)
			order.push_back(i);
	}
	return order;
}

size_t PmergeMe::dequeBinarySearch(const std::deque<int> &v, int value, size_t high)
{
	size_t low = 0;
	while(low < high)
	{
		size_t mid = low + (high - low) / 2;
		++_dequeComparisons;
		if (value < v[mid])
			high = mid;
		else
			low = mid + 1;
	}
	return low;
}

std::deque<int> PmergeMe::sortDeque(std::deque<int> &_dequeNums)
{
	if (_dequeNums.size() <= 1)
		return _dequeNums;

	std::deque< std::pair<int,int> >pairs;
	
	std::deque<int> winners;
	std::deque<int> pend;
	std::deque<int> mainChain;
	
	size_t size = _dequeNums.size();
	for (size_t i = 0; i + 1 < size; i+= 2)
	{
		++_dequeComparisons;
		if(_dequeNums[i] > _dequeNums[i + 1])
			pairs.push_back(std::make_pair(_dequeNums[i], _dequeNums[i + 1]));
		else
			pairs.push_back(std::make_pair(_dequeNums [i + 1], _dequeNums[i]));
	}
	bool hasStraggler = (size % 2 != 0);
	int straggler = 0;
	if (hasStraggler)
		straggler = _dequeNums[size - 1];
	for (unsigned long i = 0; i < pairs.size(); i++)
		winners.push_back(pairs[i].first);
	winners = sortDeque(winners);
	std::deque<bool> used(pairs.size(), false);
	for(size_t w = 0; w < winners.size(); w++)
	{
		for(size_t j = 0 ; j < pairs.size(); j++)
		{
			if(used[j] == false)
			{
				if(pairs[j].first == winners[w])
				{
					pend.push_back(pairs[j].second);
					used[j] = true;
					break;
				}
			}
		}
	}
	if(hasStraggler)
		pend.push_back(straggler);
	mainChain.push_back(pend[0]);
	for (size_t i = 0; i < winners.size(); i++)
		mainChain.push_back(winners[i]);

	
	std::deque<int> order = dequeJacobsthalOrder(pend.size());
	for(size_t k = 0; k < order.size(); k++)
	{
		size_t i = order[k] - 1;
		size_t high;
		if (i < winners.size())
		{
			high = 0;
			while (true)
			{
				if (mainChain[high] == winners[i])
					break;
				high++;
			}
		}
		else
			high = mainChain.size();
		size_t pos = dequeBinarySearch(mainChain, pend[i], high);
		mainChain.insert(mainChain.begin() + pos, pend[i]);
	}

	return mainChain;
}

static double nowUs()
{
	struct timeval tv;
	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000000.0 + tv.tv_usec);
}

void PmergeMe::fillVec(int ac, char **av)
{
	for (int i = 1; i < ac; i++)
		_vecNums.push_back(std::atoi(av[i]));
}

void PmergeMe::fillDeque(int ac, char **av)
{
	for (int i = 1; i < ac; i++)
		_dequeNums.push_back(std::atoi(av[i]));
}

void PmergeMe::sortEverything(int ac, char **av)
{
	_vecComparisons = 0;
	_dequeComparisons = 0;
	if(!validateNums(ac, av))
		return;
	
	std::cout << "Before: ";
	for (int i = 1; i < ac; i++)
		std::cout <<av[i] << " ";
	std::cout << std::endl;
	
	double startVec = nowUs();
	fillVec(ac, av);
	std::vector<int> vec = sortVec(_vecNums);
	double elapsedVec = nowUs() - startVec;
	std::cout << "After: ";
	for (unsigned long i = 0; i < vec.size(); i++)
		std::cout << vec[i] << " ";
	std::cout << std::endl;
	
	std::cout<< "Time to process a range of " << _vecNums.size() <<" elements with std::vector<int> : " << elapsedVec <<" us" << std::endl;

	double startDeque = nowUs();
	fillDeque(ac, av);
	std::deque<int> deq = sortDeque(_dequeNums);
	double elapsedDeque = nowUs() - startDeque;
	
	std::cout<< "Time to process a range of " << _dequeNums.size() <<" elements with std::deque<int> : " << elapsedDeque <<" us"  << std::endl;
	std::cout << "Comparisons with std::vector<int> : " << _vecComparisons << std::endl;
	std::cout << "Comparisons with std::deque<int> : " << _dequeComparisons << std::endl;
}