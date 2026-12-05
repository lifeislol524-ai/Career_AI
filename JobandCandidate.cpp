#include "LinkedList.cpp"
class Job
{
public:
	int id;
	string title, company;
	int salary;
	LinkedList<string> requiredSkils;
	int minQualification, minExperience;
	string domain, location;
	bool isActive;
	Job()
	{
		id = salary = minExperience = minQualification = isActive = 0;
		title = company = domain = location = "N/A";
	}
	Job(int id, string title, string company, int salary, int minQualification, int minExperience, string domain, string location)
	{
		this->id = id;
		this->title = title;
		this->company = company;
		this->salary = salary;
		this->minQualification = minQualification;
		this->minExperience = minExperience;
		this->domain = domain;
		this->location = location;
		this->isActive = true;
	}
	void addSkill(string skill)
	{
		if (requiredSkils.contains(skill))
			return;
		requiredSkils.insertBack(skill);
	}
	void display()
	{
		cout << "Job ID: " << id << "\nTitle: " << title << "\nCompany: " <<
			company << "\nSalary: " << salary << "\nMinimum Qualification: "
			<< minQualification << "\nMinimum Experience: " << minExperience
			<< "\nDomain: " << domain << "\nLocation: " << location << "\nRequired Skills: ";
		cout << "Availablity status: ";
		cout << (isActive ? "Available" : "Inactive") << endl;
	}
};

class Candidate
{
public:
	int id;
	string name;
	LinkedList<string> skills;
	int qualification, experience;
	string interest, preferedLocation;
	int expectedSalary;
	bool isActive;
	Candidate()
	{
		id = qualification = experience = expectedSalary = isActive = 0;
		name = interest = preferedLocation = "N/A";
	}
	Candidate(int id, string name, int qualification, int experience, string interest, string preferedLocation, int expectedSalary)
	{
		this->id = id;
		this->name = name;
		this->qualification = qualification;
		this->experience = experience;
		this->interest = interest;
		this->preferedLocation = preferedLocation;
		this->expectedSalary = expectedSalary;
		this->isActive = true;
	}
	void addSkill(string skill)
	{
		if (skills.contains(skill))
			return;
		skills.insertBack(skill);
	}
	void display()
	{
		cout << "Candidate ID: " << id << "\nName: " << name << "\nQualification: " <<
			qualification << "\nExperience: " << experience << "\nInterest: "
			<< interest << "\nPreferred Location: " << preferedLocation
			<< "\nExpected Salary: " << expectedSalary << "\nSkills: ";
		cout << (isActive ? "Active" : "Inactive") << endl;
	}

};