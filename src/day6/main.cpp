#include<iostream>
#include<string>
#include<vector>
#include<set>
#include"ReadFile.h"
#include"StrUtils.h"

using std::cout;
using std::endl;
using std::string;
using std::vector;
using std::set;

vector<string> data;

void readInput()
{
	ReadFile inf("input.txt");
	//ReadFile inf("test_input.txt");
	string ss;
	while(inf.readLine(ss))
		data.push_back(ss);
	inf.close();
}

class Group
{
public:
	Group() {}

	void add(string ss)
	{
		for(char c : ss)
			all.emplace(c);
		adds.push_back(ss);
	}

	int getCommonCount()
	{
		int cnt = 0;
		for(char c : all)
		{
			bool fnd = true;
			for(string ss : adds)
			{
				if(ss.find(c) == string::npos)
				{
					fnd = false;
					break;
				}
			}
			if(fnd) cnt++;
		}
		return cnt;
	}

	void clear()
	{
		all.clear();
		adds.clear();
	}

	int getCount() { return all.size(); }

	void print()
	{
		for(char c : all)
			cout << c;
		cout << endl;
	}

private:
	set<char> all;
	vector<string> adds;
};

void part1()
{
	int answer1 = 0;
	Group g;
	for(string ss : data)
	{
		if(ss.empty())
		{
			answer1 += g.getCount();
			g.clear();
		}
		else
			g.add(ss);
	}
	cout << "PART1 answer = " << answer1 << endl;
}

void part2()
{
	int answer2 = 0;
	Group g;
	for(string ss : data)
	{
		if(ss.empty())
		{
			answer2 += g.getCommonCount();
			g.clear();
		}
		else
			g.add(ss);
	}
	cout << "PART2 answer = " << answer2 << endl;
}

int main()
{
	readInput();
	part1();
	part2();
	return 0;
}
