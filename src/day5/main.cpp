#include<iostream>
#include<string>
#include<vector>
#include<set>
#include"ReadFile.h"
#include"StrUtils.h"

using std::cout;
using std::endl;
using std::vector;
using std::set;
using std::string;

vector<string> passes;

void readInput()
{
	ReadFile inf("input.txt");
	//ReadFile inf("test_input.txt");
	string ss;
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;
		passes.push_back(ss);
	}
	inf.close();
}

class Seat
{
public:
	Seat(int rw, int cl) : row(rw), col(cl) {}
	void print() { cout << row << " " << col << " " << getId() << endl; }
	int getId() { return row * 8 + col; }
	int row, col;
};

Seat getSeat(string ss)
{
	int top = 1;
	int bot = 128;
	if(ss[0] == 'F') bot -= 64; else top += 64;
	if(ss[1] == 'F') bot -= 32; else top += 32;
	if(ss[2] == 'F') bot -= 16; else top += 16;
	if(ss[3] == 'F') bot -=  8; else top +=  8;
	if(ss[4] == 'F') bot -=  4; else top +=  4;
	if(ss[5] == 'F') bot -=  2; else top +=  2;
	if(ss[6] == 'F') bot -=  1; else top +=  1;
	int row = top - 1;

	top = 1;
	bot = 8;
	if(ss[7] == 'L') bot -= 4; else top += 4;
	if(ss[8] == 'L') bot -= 2; else top += 2;
	if(ss[9] == 'L') bot -= 1; else top += 1;
	int col = top - 1;

	Seat seat(row, col);
	return seat;
}

string getKey(int i, int j) { return std::to_string(i) + ":" + std::to_string(j); }

int main()
{
	readInput();

	set<string> seats;
	for(int i = 11; i < 111; i++)
	{
		for(int j = 0; j < 8; j++)
			seats.emplace(getKey(i, j));
	}

	int answer1 = 0;
	for(string pass : passes)
	{
		Seat s = getSeat(pass);

		set<string>::iterator it = seats.find(getKey(s.row, s.col));
		if(it != seats.end())
			seats.erase(it);

		answer1 = std::max(answer1, s.getId());
	}

	vector<string> ll;
	StrUtils::tokenize(*seats.begin(), ":", ll);
	Seat s(std::stoi(ll[0]), std::stoi(ll[1]));
	int answer2 = s.getId();

	cout << "PART1 answer = " << answer1 << endl;
	cout << "PART2 answer = " << answer2 << endl;

	return 0;
}
