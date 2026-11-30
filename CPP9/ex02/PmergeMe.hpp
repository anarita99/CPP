/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adores <adores@student.42lisboa.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 10:46:37 by adores            #+#    #+#             */
/*   Updated: 2026/11/30 14:29:09 by adores           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <iostream>
#include <cstdlib>
#include <sstream>
#include <climits>
#include <vector>
#include <deque>
#include <sys/time.h>
#include <utility>

class PmergeMe
{
		
	public:
		std::vector<int> vecNums;
		std::deque<int> dequeNums;
		PmergeMe();
		~PmergeMe();
		PmergeMe(const PmergeMe &other);
		PmergeMe &operator=(const PmergeMe &other);
		bool validateNums(int ac, char **av);
		std::vector<int> sortVec(std::vector<int> &vecNums);
		std::deque<int> sortDeque(std::deque<int> &dequeNums);
		size_t binarySearch(const std::vector<int> &v, int value, size_t high);
		size_t dequeBinarySearch(const std::deque<int> &v, int value, size_t high);
		std::vector<int> jacobsthalOrder(size_t N);
		std::deque<int> dequeJacobsthalOrder(size_t N)
};

#endif