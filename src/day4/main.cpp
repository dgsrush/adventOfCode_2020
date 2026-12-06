#include<iostream>
#include<string>
#include<vector>
#include<map>
#include"ReadFile.h"
#include"StrUtils.h"

using std::cout;
using std::endl;
using std::vector;
using std::map;
using std::string;

class Passport
{
public:
	Passport() {}

	void add(string ss)
	{
		vector<string> ll;
		StrUtils::tokenize(ss, ": ", ll);
		for(int i = 0; i < ll.size(); i += 2)
			fields[ll[i]] = ll[i+1];
	}

	void print()
	{
		map<string, string>::iterator it;
		for(it = fields.begin() ; it != fields.end(); it++)
			cout << it->first << " : " << it->second << endl;
		cout << endl;
	}

	bool isValidP1()
	{
		if(fields.count("byr") == 0) return false;
		if(fields.count("iyr") == 0) return false;
		if(fields.count("eyr") == 0) return false;
		if(fields.count("hgt") == 0) return false;
		if(fields.count("hcl") == 0) return false;
		if(fields.count("ecl") == 0) return false;
		if(fields.count("pid") == 0) return false;
		return true;
	}

	bool isValid_byr()
	{
		string ss = fields["byr"];
		int byr = std::stoi(ss);
		if(byr < 1920 || byr > 2002) return false;
		return true;
	}

	bool isValid_iyr()
	{
		string ss = fields["iyr"];
		int iyr = std::stoi(ss);
		if(iyr < 2010 || iyr > 2020) return false;
		return true;
	}

	bool isValid_eyr()
	{
		string ss = fields["eyr"];
		int eyr = std::stoi(ss);
		if(eyr < 2020 || eyr > 2030) return false;
		return true;
	}

	bool isValid_hgt()
	{
		string ss = fields["hgt"];
		bool cm = StrUtils::endsWith(ss, "cm");
		bool in = StrUtils::endsWith(ss, "in");
		if(!cm && !in) return false;
		ss = ss.substr(0, ss.length() - 2);
		int hgt = std::stoi(ss);
		if(cm && (hgt < 150 || hgt > 193)) return false;
		if(in && (hgt < 59 || hgt > 76)) return false;
		return true;
	}

	bool isValid_hcl()
	{
		string ss = fields["hcl"];
		if(ss.length() != 7) return false;
		if(ss[0] != '#') return false;
		string chars = "#abcdefghijklmnopqrstuvwxyz0123456789";
		string x = " ";
		for(char c : chars)
		{
			x[0] = c;
			StrUtils::replaceAll(ss, x, "");
		}
		if(ss.length() > 0) return false;
		return true;
	}

	bool isValid_ecl()
	{
		string ss = fields["ecl"];
		if(ss == "amb") return true;
		if(ss == "blu") return true;
		if(ss == "brn") return true;
		if(ss == "gry") return true;
		if(ss == "grn") return true;
		if(ss == "hzl") return true;
		if(ss == "oth") return true;
		return false;
	}

	bool isValid_pid()
	{
		string ss = fields["pid"];
		if(ss.length() != 9) return false;
		string chars = "0123456789";
		string x = " ";
		for(char c : chars)
		{
			x[0] = c;
			StrUtils::replaceAll(ss, x, "");
		}
		if(ss.length() > 0) return false;
		return true;
	}

	bool isValidP2()
	{
		if(!isValidP1()) return false;
		if(!isValid_byr()) return false;
		if(!isValid_iyr()) return false;
		if(!isValid_eyr()) return false;
		if(!isValid_hgt()) return false;
		if(!isValid_hcl()) return false;
		if(!isValid_ecl()) return false;
		if(!isValid_pid()) return false;
		return true;
	}

private:
	map<string, string> fields;
};

vector<Passport> passports;

void readInput()
{
	ReadFile inf("input.txt");
	//ReadFile inf("test_input.txt");
	string ss;
	passports.emplace_back();
	while(inf.readLine(ss))
	{
		if(ss.empty())
			passports.emplace_back();
		else
			passports.back().add(ss);
	}
	inf.close();
}

int main()
{
	readInput();

	int answer1 = 0;
	int answer2 = 0;

	for(Passport p : passports)
	{
		if(p.isValidP1()) answer1++;
		if(p.isValidP2()) answer2++;
	}
	cout << "PART1 answer = " << answer1 << endl;
	cout << "PART2 answer = " << answer2 << endl;

	return 0;
}
