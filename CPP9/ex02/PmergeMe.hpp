/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adores <adores@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 10:46:37 by adores            #+#    #+#             */
/*   Updated: 2026/12/03 10:47:49 by adores           ###   ########.fr       */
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
	private:
		std::vector<int> _vecNums;
		std::deque<int> _dequeNums;
		size_t _vecComparisons;
		size_t _dequeComparisons;
	public:
		PmergeMe();
		~PmergeMe();
		PmergeMe(const PmergeMe &other);
		PmergeMe &operator=(const PmergeMe &other);
		bool validateNums(int ac, char **av);
		std::vector<int> sortVec(std::vector<int> &_vecNums);
		std::deque<int> sortDeque(std::deque<int> &_dequeNums);
		size_t binarySearch(const std::vector<int> &v, int value, size_t high);
		size_t dequeBinarySearch(const std::deque<int> &v, int value, size_t high);
		std::vector<int> jacobsthalOrder(size_t N);
		std::deque<int> dequeJacobsthalOrder(size_t N);
		void sortEverything(int ac, char **av);
		void fillVec(int ac, char **av);
		void fillDeque(int ac, char **av);
};

#endif