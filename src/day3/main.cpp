#include<iostream>
#include<string>
#include<vector>
#include"ReadFile.h"
#include"StrUtils.h"

using std::cout;
using std::endl;
using std::vector;
using std::string;

vector<string> hill;
int colcnt;

void readInput()
{
	ReadFile inf("input.txt");
	//ReadFile inf("test_input.txt");
	string ss;
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;
		hill.push_back(ss);
	}
	inf.close();
	colcnt = hill[0].length();
}

unsigned long calc(int colAdv, int rowAdv)
{
	unsigned long answer = 0;
	int x = 0;
	for(int i = 0; i < hill.size(); i++)
	{
		if(hill[i][x] == '#') answer++;
		x += colAdv;
		if(x >= colcnt) x -= colcnt;
		if(rowAdv == 2) i++;
	}
	return answer;
}

int main()
{
	readInput();

	int answer1 = calc(3, 1);
	cout << "PART1 answer = " << answer1 << endl;

	unsigned long c1 = calc(1, 1);
	unsigned long c2 = calc(3, 1);
	unsigned long c3 = calc(5, 1);
	unsigned long c4 = calc(7, 1);
	unsigned long c5 = calc(1, 2);
	unsigned answer2 = c1 * c2 * c3 * c4 * c5;
	cout << "PART2 answer = " << answer2 << endl;

	return 0;
}
