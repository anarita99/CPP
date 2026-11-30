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

	
	std::deque<int> order = jacobsthalOrder(pend.size());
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