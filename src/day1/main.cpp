#include<iostream>
#include<string>
#include<vector>
#include<cmath>
#include"ReadFile.h"
#include"StrUtils.h"

using std::cout;
using std::endl;
using std::vector;
using std::string;

void readInput(vector<long> &ll)
{
	ReadFile inf("input.txt");
	string ss;
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;
		ll.push_back(stol(ss));
	}
	inf.close();
}

long calc(long i) { return floor(i / 3.0) - 2; }

int main()
{
	vector<long> ll;
	readInput(ll);

	long answer1 = 0;
	long answer2 = 0;

	int cnt = ll.size();
	for(int i = 0; i < cnt; i++)
	{
		for(int j = 0; j < cnt; j++)
		{
			if(i == j) continue;
			if((ll[i] + ll[j]) == 2020)
			{
				answer1 = ll[i] * ll[j];
				break;
			}
		}
	}

	for(int i = 0; i < cnt; i++)
	{
		for(int j = 0; j < cnt; j++)
		{
			if(i == j) continue;
			for(int k = 0; k < cnt; k++)
			{
				if(i == k) continue;
				if(j == k) continue;
				if((ll[i] + ll[j] + ll[k]) == 2020)
				{
					answer2 = ll[i] * ll[j] * ll[k];
					break;
				}
			}
		}
	}

	cout << "PART1 answer = " << answer1 << endl;
	cout << "PART2 answer = " << answer2 << endl;

	return 0;
}
