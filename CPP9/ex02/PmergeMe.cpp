/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adores <adores@student.42lisboa.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 10:46:31 by adores            #+#    #+#             */
/*   Updated: 2026/11/30 14:31:02 by adores           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

PmergeMe::PmergeMe()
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
		this->vecNums = other.vecNums;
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
		if(num < 0 || num > INT_MAX)
		{
			std::cerr << "Error: needs to be a positive number int. " << std::endl;
			return false;
		}
		vecNums.push_back(num);
		
	}
	std::cout << "Before: ";
	for (unsigned long i = 0; i < vecNums.size(); i++)
		std::cout << vecNums[i] << " ";
	std::cout << std::endl;
	return true;
}

size_t PmergeMe::binarySearch(const std::vector<int> &v, int value, size_t high)
{
	size_t low = 0;
	while(low < high)
	{
		size_t mid = low + (high - low) / 2;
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
std::vector<int> PmergeMe::sortVec(std::vector<int> &vecNums)
{
	if (vecNums.size() <= 1)
		return vecNums;

	std::vector< std::pair<int,int> >pairs;
	
	std::vector<int> winners;
	std::vector<int> pend;
	std::vector<int> mainChain;
	
	size_t size = vecNums.size();
	for (size_t i = 0; i + 1 < size; i+= 2)
	{
		if(vecNums[i] > vecNums[i + 1])
			pairs.push_back(std::make_pair(vecNums[i], vecNums[i + 1]));
		else
			pairs.push_back(std::make_pair(vecNums[i + 1], vecNums[i]));
	}
	bool hasStraggler = (size % 2 != 0);
	int straggler = 0;
	if (hasStraggler)
		straggler = vecNums[size - 1];
	for (unsigned long i = 0; i < pairs.size(); i++)
		winners.push_back(pairs[i].first);
	winners = sortVec(winners);
	std::vector<bool> used(pairs.size(), false);
	for(size_t w = 0; w < winners.size(); w++)
	{
		for(size_t j = 0 ; j < pairs.size(); j++)
		{
			if(used[j] == false && pairs[j].first == winners[w])
			{
				pend.push_back(pairs[j].second);
				used[j] = true;
				break;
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
			while (mainChain[high] != winners[i])
				high++;
		}
		else
			high = mainChain.size();
		size_t pos = binarySearch(mainChain, pend[i], high);
		mainChain.insert(mainChain.begin() + pos, pend[i]);
	}


		
	/*std::cout << "winners: ";
	for (size_t i = 0; i < winners.size(); i++)
		std::cout << winners[i] << " ";
	std::cout << std::endl << "pend:    ";
	for (size_t i = 0; i < pend.size(); i++)
		std::cout << pend[i] << " ";*/
	std::cout << std::endl << "main:    ";
	for (size_t i = 0; i < mainChain.size(); i++)
		std::cout << mainChain[i] << " ";
	std::cout << std::endl;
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
		if (value < v[mid])
			high = mid;
		else
			low = mid + 1;
	}
	return low;
}

std::deque<int> PmergeMe::sortDeque(std::deque<int> &dequeNums)
{
	if (dequeNums.size() <= 1)
		return dequeNums;

	std::deque< std::pair<int,int> >pairs;
	
	std::deque<int> winners;
	std::deque<int> pend;
	std::deque<int> mainChain;
	
	size_t size = vecNums.size();
	for (size_t i = 0; i + 1 < size; i+= 2)
	{
		if(vecNums[i] > vecNums[i + 1])
			pairs.push_back(std::make_pair(vecNums[i], vecNums[i + 1]));
		else
			pairs.push_back(std::make_pair(vecNums[i + 1], vecNums[i]));
	}
	bool hasStraggler = (size % 2 != 0);
	int straggler = 0;
	if (hasStraggler)
		straggler = vecNums[size - 1];
	for (unsigned long i = 0; i < pairs.size(); i++)
		winners.push_back(pairs[i].first);
	winners = sortDeque(winners);
	std::deque<bool> used(pairs.size(), false);
	for(size_t w = 0; w < winners.size(); w++)
	{
		for(size_t j = 0 ; j < pairs.size(); j++)
		{
			if(used[j] == false && pairs[j].first == winners[w])
			{
				pend.push_back(pairs[j].second);
				used[j] = true;
				break;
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
			while (mainChain[high] != winners[i])
				high++;
		}
		else
			high = mainChain.size();
		size_t pos = dequeBinarySearch(mainChain, pend[i], high);
		mainChain.insert(mainChain.begin() + pos, pend[i]);
	}


		
	/*std::cout << "winners: ";
	for (size_t i = 0; i < winners.size(); i++)
		std::cout << winners[i] << " ";
	std::cout << std::endl << "pend:    ";
	for (size_t i = 0; i < pend.size(); i++)
		std::cout << pend[i] << " ";*/
	std::cout << std::endl << "main:    ";
	for (size_t i = 0; i < mainChain.size(); i++)
		std::cout << mainChain[i] << " ";
	std::cout << std::endl;
	return mainChain;
}