#include<iostream>
#include<string>
#include<vector>
#include"ReadFile.h"
#include"StrUtils.h"

using std::cout;
using std::endl;
using std::vector;
using std::string;

class Password
{
public:
	Password(int imin, int imax, char ic, string &ipwd) : min(imin), max(imax), ch(ic), pwd(ipwd) {}

	bool isOk()
	{
		int cnt = 0;
		for(char c : pwd)
			if(c == ch) cnt++;
		if(cnt < min) return false;
		if(cnt > max) return false;
		return true;
	}

	bool isOkPart2()
	{
		int cnt = 0;
		if(pwd[min-1] == ch) cnt++;
		if(pwd[max-1] == ch) cnt++;
		if(cnt == 1) return true;
		return false;
	}

	int min, max;
	char ch;
	string pwd;
};

vector<Password> passwords;

void readInput()
{
	ReadFile inf("input.txt");
	//ReadFile inf("test_input.txt");
	string ss;
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;
		vector<string> ll;
		StrUtils::tokenize(ss, "-: ", ll);
		if(ll.size() == 4)
		{
			int min = std::stoi(ll[0]);
			int max = std::stoi(ll[1]);
			char ch = ll[2][0];
			passwords.emplace_back(min, max, ch, ll[3]);
		}
	}
	inf.close();
}

int main()
{
	readInput();

	long answer1 = 0;
	long answer2 = 0;

	for(Password p : passwords)
	{
		if(p.isOk()) answer1++;
		if(p.isOkPart2()) answer2++;
	}

	cout << "PART1 answer = " << answer1 << endl;
	cout << "PART2 answer = " << answer2 << endl;

	return 0;
}
