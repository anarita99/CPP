#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <cstddef>
#include "PmergeMe.hpp"
 
static void printVec(const std::string &label, const std::vector<int> &v)
{
	std::cout << label;
	for (size_t i = 0; i < v.size(); i++)
		std::cout << " " << v[i];
	std::cout << std::endl;
}
 
// Devolve true se o teu sortVec deu o mesmo resultado que o std::sort
static bool runCase(size_t n, int maxValue, unsigned int seed)
{
	std::srand(seed);
 
	std::vector<int> input;
	for (size_t i = 0; i < n; i++)
		input.push_back(std::rand() % maxValue);
 
	std::vector<int> expected = input;
	std::sort(expected.begin(), expected.end());
 
	PmergeMe p;
	std::vector<int> work = input;
	std::vector<int> result = p.sortVec(work);
 
	if (result != expected)
	{
		std::cout << "FALHOU com n = " << n << ", valores < " << maxValue
				  << ", seed = " << seed << std::endl;
		std::cout << "tamanho obtido: " << result.size()
				  << " (esperado " << expected.size() << ")" << std::endl;
		if (n <= 30)
		{
			printVec("entrada: ", input);
			printVec("esperado:", expected);
			printVec("obtido:  ", result);
		}
		return false;
	}
	return true;
}
 
int main()
{
	const size_t sizes[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 21, 22,
							23, 42, 43, 44, 85, 100, 171, 341, 1000, 3000};
	const int maxValues[] = {5, 100, 100000}; // 5 => muitos duplicados
	const int attempts = 100;
 
	size_t nSizes = sizeof(sizes) / sizeof(sizes[0]);
	size_t nMax = sizeof(maxValues) / sizeof(maxValues[0]);
 
	for (size_t s = 0; s < nSizes; s++)
	{
		for (size_t m = 0; m < nMax; m++)
		{
			for (int a = 0; a < attempts; a++)
			{
				if (!runCase(sizes[s], maxValues[m], a + 1))
					return 1;
			}
		}
		std::cout << "n = " << sizes[s] << " OK" << std::endl;
	}
	std::cout << "Todos os testes passaram." << std::endl;
	return 0;
}