#pragma once
#include<iostream>
#include<string>
#include<cstdlib>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include<windows.h>
#endif
using namespace std;
//Console front end for CareerAI. Only talks to CareerSystem, never to the data structures directly.
class Frontend {
private:
	CareerSystem& career;
	const string RESET = "\033[0m";
	const string BOLD = "\033[1m";
	const string DIM = "\033[2m";
	const string RED = "\033[91m";
	const string GREEN = "\033[92m";
	const string YELLOW = "\033[93m";
	const string BLUE = "\033[94m";
	const string MAGENTA = "\033[95m";
	const string CYAN = "\033[96m";
	const string WHITE = "\033[97m";
	const int WIDTH = 76;

	void enableColors()
	{
#ifdef _WIN32
		HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
		DWORD mode = 0;
		if (GetConsoleMode(out, &mode))
			SetConsoleMode(out, mode | 0x0004);
#endif
	}
	//---------------- small helpers ----------------
	string repeat(char c, int n)
	{
		string s = "";
		for (int i = 0; i < n; i++)
			s += c;
		return s;
	}
	string fit(const string& s, int width)
	{
		if ((int)s.length() > width)
			return s.substr(0, width - 2) + "..";
		return s + repeat(' ', width - (int)s.length());
	}
	string capitalize(const string& s)
	{
		string r = s;
		bool start = true;
		for (int i = 0; i < (int)r.length(); i++)
		{
			if (start && r[i] >= 'a' && r[i] <= 'z')
				r[i] = r[i] - 'a' + 'A';
			start = (r[i] == ' ');
		}
		return r;
	}
	string money(int thousands)
	{
		return "Rs " + to_string(thousands) + "k";
	}
	string qualificationName(int q)
	{
		if (q == 1)
			return "Matric";
		if (q == 2)
			return "Intermediate";
		if (q == 3)
			return "Bachelor";
		if (q == 4)
			return "Master";
		if (q == 5)
			return "PhD";
		return "Unknown";
	}
	string listToText(LinkedList<string>& list)
	{
		string s = "";
		NodeforLinkedlist<string>* p = list.getHead();
		while (p != nullptr)
		{
			if (s != "")
				s += ", ";
			s += p->data;
			p = p->next;
		}
		if (s == "")
			return "-";
		return s;
	}
	void clear()
	{
		cout << "\033[2J\033[H";
	}
	void pause()
	{
		cout << endl << DIM << "  Press Enter to continue..." << RESET;
		string dummy;
		if (!getline(cin, dummy))
			exit(0);
	}
	void line()
	{
		cout << DIM << "  " << repeat('-', WIDTH) << RESET << endl;
	}
	void header(const string& title, const string& subtitle)
	{
		clear();
		cout << CYAN << "  +" << repeat('=', WIDTH - 2) << "+" << RESET << endl;
		cout << CYAN << "  |" << RESET << BOLD << WHITE << "  " << fit(title, WIDTH - 4) << RESET << CYAN << "|" << RESET << endl;
		if (subtitle != "")
			cout << CYAN << "  |" << RESET << DIM << "  " << fit(subtitle, WIDTH - 4) << RESET << CYAN << "|" << RESET << endl;
		cout << CYAN << "  +" << repeat('=', WIDTH - 2) << "+" << RESET << endl << endl;
	}
	void success(const string& msg)
	{
		cout << endl << GREEN << BOLD << "  [OK] " << RESET << GREEN << msg << RESET << endl;
	}
	void error(const string& msg)
	{
		cout << endl << RED << BOLD << "  [!] " << RESET << RED << msg << RESET << endl;
	}
	void info(const string& msg)
	{
		cout << DIM << "  " << msg << RESET << endl;
	}
	//---------------- safe input ----------------
	string readText(const string& prompt, bool allowEmpty)
	{
		while (true)
		{
			cout << "  " << YELLOW << "> " << RESET << prompt << ": ";
			string s;
			if (!getline(cin, s))
				exit(0);
			if (allowEmpty || career.normalize(s) != "")
				return s;
			error("This field cannot be empty.");
		}
	}
	int readInt(const string& prompt, int low, int high)
	{
		while (true)
		{
			string s = career.normalize(readText(prompt, false));
			bool ok = s.length() > 0 && s.length() < 10;
			for (int i = 0; i < (int)s.length(); i++)
			{
				if (s[i] < '0' || s[i] > '9')
					ok = false;
			}
			if (ok)
			{
				int x = stoi(s);
				if (x >= low && x <= high)
					return x;
			}
			error("Please enter a number from " + to_string(low) + " to " + to_string(high) + ".");
		}
	}
	bool confirm(const string& prompt)
	{
		while (true)
		{
			string s = career.normalize(readText(prompt + " (y/n)", false));
			if (s == "y" || s == "yes")
				return true;
			if (s == "n" || s == "no")
				return false;
		}
	}
	int readQualification(const string& prompt)
	{
		info("1 Matric   2 Intermediate   3 Bachelor   4 Master   5 PhD");
		return readInt(prompt, 1, 5);
	}
	//---------------- drawing records ----------------
	string scoreColor(int score)
	{
		if (score >= 70)
			return GREEN;
		if (score >= 45)
			return YELLOW;
		return RED;
	}
	void scoreBar(int score)
	{
		int filled = score / 5;
		cout << scoreColor(score) << "[" << repeat('#', filled) << RESET << DIM << repeat('.', 20 - filled)
			<< RESET << scoreColor(score) << "] " << BOLD << score << "%" << RESET;
	}
	void jobTableHeader()
	{
		cout << BOLD << "  " << fit("ID", 7) << fit("Title", 25) << fit("Company", 20) << fit("City", 11) << "Salary" << RESET << endl;
		line();
	}
	void jobRow(Job& j)
	{
		cout << "  " << MAGENTA << fit(to_string(j.id), 7) << RESET << fit(j.title, 25) << fit(j.company, 20)
			<< fit(capitalize(j.location), 11) << GREEN << money(j.salary) << RESET << endl;
	}
	void candidateTableHeader()
	{
		cout << BOLD << "  " << fit("ID", 7) << fit("Name", 20) << fit("City", 11) << fit("Degree", 14) << fit("Exp", 6) << "Expects" << RESET << endl;
		line();
	}
	void candidateRow(Candidate& c)
	{
		cout << "  " << MAGENTA << fit(to_string(c.id), 7) << RESET << fit(c.name, 20) << fit(capitalize(c.preferedLocation), 11)
			<< fit(qualificationName(c.qualification), 14) << fit(to_string(c.experience) + " yr", 6) << GREEN << money(c.expectedSalary) << RESET << endl;
	}
	void jobCard(Job& j)
	{
		cout << "  " << BOLD << WHITE << j.title << RESET << DIM << "  at  " << RESET << BOLD << CYAN << j.company << RESET << endl;
		line();
		cout << "  " << fit("Job ID", 18) << MAGENTA << j.id << RESET << endl;
		cout << "  " << fit("Location", 18) << capitalize(j.location) << endl;
		cout << "  " << fit("Domain", 18) << capitalize(j.domain) << endl;
		cout << "  " << fit("Salary", 18) << GREEN << money(j.salary) << " / month" << RESET << endl;
		cout << "  " << fit("Min degree", 18) << qualificationName(j.minQualification) << endl;
		cout << "  " << fit("Min experience", 18) << j.minExperience << " year(s)" << endl;
		cout << "  " << fit("Required skills", 18) << YELLOW << listToText(j.requiredSkils) << RESET << endl;
	}
	void candidateCard(Candidate& c)
	{
		cout << "  " << BOLD << WHITE << c.name << RESET << DIM << "  (Candidate " << c.id << ")" << RESET << endl;
		line();
		cout << "  " << fit("Preferred city", 18) << capitalize(c.preferedLocation) << endl;
		cout << "  " << fit("Degree", 18) << qualificationName(c.qualification) << endl;
		cout << "  " << fit("Experience", 18) << c.experience << " year(s)" << endl;
		cout << "  " << fit("Expected salary", 18) << GREEN << money(c.expectedSalary) << " / month" << RESET << endl;
		cout << "  " << fit("Skills", 18) << YELLOW << listToText(c.skills) << RESET << endl;
		cout << "  " << fit("Interest", 18) << capitalize(c.interest) << endl;
	}
	//shows which of the job's skills the candidate has (green) and is missing (red)
	void skillMatchLine(Candidate& c, Job& j)
	{
		cout << "     " << DIM << "skills  " << RESET;
		NodeforLinkedlist<string>* p = j.requiredSkils.getHead();
		while (p != nullptr)
		{
			if (c.skills.contains(p->data))
				cout << GREEN << "+" << p->data << RESET << "  ";
			else
				cout << RED << "-" << p->data << RESET << "  ";
			p = p->next;
		}
		cout << endl;
	}
	void breakdownLine(ScoreBreakdown& s)
	{
		cout << "     " << DIM << "points  " << RESET
			<< "skills " << BOLD << s.skillPoints << "/40" << RESET << DIM << " (" << s.matchedSkills << " of " << s.requiredSkills << ")" << RESET
			<< "  degree " << BOLD << s.qualificationPoints << "/20" << RESET
			<< "  exp " << BOLD << s.experiencePoints << "/15" << RESET
			<< "  interest " << BOLD << s.interestPoints << "/15" << RESET
			<< "  city+pay " << BOLD << s.locationSalaryPoints << "/10" << RESET << endl;
	}
	//---------------- jobs menu ----------------
	void postJob()
	{
		header("Post a New Job", "Saved in the dynamic array; indexed by AVL, BST and hash table");
		int id = readInt("Job ID (e.g. 5021)", 1, 999999);
		if (career.findJob(id) != nullptr)
		{
			error("Job " + to_string(id) + " already exists. IDs must be unique.");
			pause();
			return;
		}
		Job j;
		j.id = id;
		j.title = readText("Job title", false);
		j.company = readText("Company", false);
		j.location = readText("Location (city)", false);
		j.domain = readText("Domain (e.g. web, ai, data, cloud)", false);
		j.salary = readInt("Salary in thousands per month (e.g. 150)", 1, 100000);
		j.minQualification = readQualification("Minimum degree");
		j.minExperience = readInt("Minimum experience in years", 0, 50);
		career.splitInto(readText("Required skills, comma separated", false), j.requiredSkils);
		if (career.Addjob(j))
		{
			success("Job posted.");
			cout << endl;
			jobCard(*career.findJob(id));
		}
		else
			error("The job could not be added.");
		pause();
	}
	void viewAllJobs()
	{
		header("All Jobs", "In the order they were added (dynamic array)");
		jobTableHeader();
		for (int i = 0; i < career.jobSlots(); i++)
		{
			Job* j = career.jobAtSlot(i);
			if (j != nullptr)
				jobRow(*j);
		}
		line();
		info(to_string(career.getActiveJobs()) + " active job(s)");
		pause();
	}
	void viewJobsBySalary()
	{
		header("All Jobs by Salary", "Highest paying first, read from the BST in sorted order");
		LinkedList<int> ids = career.jobsInSalaryRange(0, 2000000000);
		DynamicArray<int> order;
		NodeforLinkedlist<int>* p = ids.getHead();
		while (p != nullptr)
		{
			order.pushBack(p->data);
			p = p->next;
		}
		jobTableHeader();
		for (int i = order.getSize() - 1; i >= 0; i--)
		{
			Job* j = career.findJob(order.get(i));
			if (j != nullptr)
				jobRow(*j);
		}
		line();
		pause();
	}
	void findJobById()
	{
		header("Find Job by ID", "AVL tree lookup, O(log n)");
		int id = readInt("Job ID", 1, 999999);
		Job* j = career.findJob(id);
		cout << endl;
		if (j == nullptr)
			error("No job with ID " + to_string(id) + ".");
		else
			jobCard(*j);
		pause();
	}
	void updateSalary()
	{
		header("Update Job Salary", "Removed from the salary BST and re-inserted at its new position");
		int id = readInt("Job ID", 1, 999999);
		Job* j = career.findJob(id);
		if (j == nullptr)
		{
			error("No job with ID " + to_string(id) + ".");
			pause();
			return;
		}
		info("Current salary: " + money(j->salary));
		int newSalary = readInt("New salary in thousands", 1, 100000);
		career.updateJobSalary(id, newSalary);
		success("Salary of job " + to_string(id) + " is now " + money(newSalary) + ".");
		pause();
	}
	void removeJob()
	{
		header("Remove a Job", "Removed from the AVL, BST and hash table; marked inactive in the array");
		int id = readInt("Job ID", 1, 999999);
		Job* j = career.findJob(id);
		if (j == nullptr)
		{
			error("No job with ID " + to_string(id) + ".");
			pause();
			return;
		}
		cout << endl;
		jobCard(*j);
		cout << endl;
		if (confirm("Remove this job"))
		{
			career.deleteJob(id);
			success("Job " + to_string(id) + " removed.");
		}
		else
			info("Nothing was changed.");
		pause();
	}
	void jobsMenu()
	{
		while (true)
		{
			header("Jobs", "Post, browse, update and remove job openings");
			menuItem("1", "Post a new job", "");
			menuItem("2", "View all jobs", "");
			menuItem("3", "View jobs by salary", "highest first");
			menuItem("4", "Find a job by ID", "");
			menuItem("5", "Update a job's salary", "");
			menuItem("6", "Remove a job", "");
			menuItem("0", "Back", "");
			cout << endl;
			int choice = readInt("Choose", 0, 6);
			if (choice == 0)
				return;
			if (choice == 1)
				postJob();
			else if (choice == 2)
				viewAllJobs();
			else if (choice == 3)
				viewJobsBySalary();
			else if (choice == 4)
				findJobById();
			else if (choice == 5)
				updateSalary();
			else if (choice == 6)
				removeJob();
		}
	}
	//---------------- candidates menu ----------------
	void registerCandidate()
	{
		header("Register a Candidate", "Stored in the dynamic array, indexed by AVL (id) and hash table (skills)");
		int id = readInt("Candidate ID (e.g. 1016)", 1, 999999);
		if (career.findCandidate(id) != nullptr)
		{
			error("Candidate " + to_string(id) + " already exists. IDs must be unique.");
			pause();
			return;
		}
		Candidate c;
		c.id = id;
		c.name = readText("Full name", false);
		c.preferedLocation = readText("Preferred location (city)", false);
		c.qualification = readQualification("Highest degree");
		c.experience = readInt("Experience in years", 0, 50);
		c.expectedSalary = readInt("Expected salary in thousands per month", 1, 100000);
		career.splitInto(readText("Skills, comma separated", false), c.skills);
		c.interest = readText("Main interest / domain (e.g. web, ai, data)", false);
		if (career.addCandidate(c))
		{
			success("Candidate registered.");
			cout << endl;
			candidateCard(*career.findCandidate(id));
		}
		else
			error("The candidate could not be added.");
		pause();
	}
	void viewAllCandidates()
	{
		header("All Candidates", "In the order they registered (dynamic array)");
		candidateTableHeader();
		for (int i = 0; i < career.candidateSlots(); i++)
		{
			Candidate* c = career.candidateAtSlot(i);
			if (c != nullptr)
				candidateRow(*c);
		}
		line();
		info(to_string(career.getActiveCandidates()) + " active candidate(s)");
		pause();
	}
	void findCandidateById()
	{
		header("Find Candidate by ID", "AVL tree lookup, O(log n)");
		int id = readInt("Candidate ID", 1, 999999);
		Candidate* c = career.findCandidate(id);
		cout << endl;
		if (c == nullptr)
			error("No candidate with ID " + to_string(id) + ".");
		else
			candidateCard(*c);
		pause();
	}
	void removeCandidate()
	{
		header("Remove a Candidate", "Removed from the AVL and hash table; marked inactive in the array");
		int id = readInt("Candidate ID", 1, 999999);
		Candidate* c = career.findCandidate(id);
		if (c == nullptr)
		{
			error("No candidate with ID " + to_string(id) + ".");
			pause();
			return;
		}
		cout << endl;
		candidateCard(*c);
		cout << endl;
		if (confirm("Remove this candidate"))
		{
			career.deleteCandidate(id);
			success("Candidate " + to_string(id) + " removed.");
		}
		else
			info("Nothing was changed.");
		pause();
	}
	void candidatesMenu()
	{
		while (true)
		{
			header("Candidates", "Register, browse and remove job seekers");
			menuItem("1", "Register a candidate", "");
			menuItem("2", "View all candidates", "");
			menuItem("3", "Find a candidate by ID", "");
			menuItem("4", "Remove a candidate", "");
			menuItem("0", "Back", "");
			cout << endl;
			int choice = readInt("Choose", 0, 4);
			if (choice == 0)
				return;
			if (choice == 1)
				registerCandidate();
			else if (choice == 2)
				viewAllCandidates();
			else if (choice == 3)
				findCandidateById();
			else if (choice == 4)
				removeCandidate();
		}
	}
	//---------------- smart match ----------------
	void recommendJobsScreen()
	{
		header("Recommend Jobs for a Candidate", "Skills -> hash table -> matching jobs -> scored -> max-heap -> top K");
		int id = readInt("Candidate ID (e.g. 1001)", 1, 999999);
		Candidate* c = career.findCandidate(id);
		if (c == nullptr)
		{
			error("No candidate with ID " + to_string(id) + ".");
			pause();
			return;
		}
		int k = readInt("How many recommendations (1-10)", 1, 10);
		DynamicArray<Heapitem> result;
		int considered = 0;
		career.recommendJobs(id, k, result, considered);
		header("Top Jobs for " + c->name, "Scored " + to_string(considered) + " skill-matching job(s) out of "
			+ to_string(career.getActiveJobs()) + " active jobs");
		candidateCard(*c);
		cout << endl;
		if (result.getSize() == 0)
			error("No eligible job shares a skill with this candidate yet.");
		for (int i = 0; i < result.getSize(); i++)
		{
			Job* j = career.findJob(result.get(i).id);
			if (j == nullptr)
				continue;
			ScoreBreakdown s = career.computeScore(*c, *j);
			cout << "  " << BOLD << CYAN << "#" << (i + 1) << RESET << "  " << BOLD << j->title << RESET << DIM << " at " << RESET
				<< j->company << DIM << "  |  " << capitalize(j->location) << "  |  " << RESET << GREEN << money(j->salary) << RESET
				<< DIM << "  |  job " << j->id << RESET << endl;
			cout << "     ";
			scoreBar(s.total);
			cout << endl;
			skillMatchLine(*c, *j);
			breakdownLine(s);
			cout << endl;
		}
		pause();
	}
	void recommendCandidatesScreen()
	{
		header("Best Candidates for a Job", "Job skills -> hash table -> candidates -> scored -> max-heap -> top K");
		int id = readInt("Job ID (e.g. 5001)", 1, 999999);
		Job* j = career.findJob(id);
		if (j == nullptr)
		{
			error("No job with ID " + to_string(id) + ".");
			pause();
			return;
		}
		int k = readInt("How many candidates (1-10)", 1, 10);
		DynamicArray<Heapitem> result;
		int considered = 0;
		career.recommendCandidates(id, k, result, considered);
		header("Best Candidates for " + j->title, "Scored " + to_string(considered) + " skill-matching candidate(s) out of "
			+ to_string(career.getActiveCandidates()) + " registered");
		jobCard(*j);
		cout << endl;
		if (result.getSize() == 0)
			error("No eligible candidate has any of the required skills yet.");
		for (int i = 0; i < result.getSize(); i++)
		{
			Candidate* c = career.findCandidate(result.get(i).id);
			if (c == nullptr)
				continue;
			ScoreBreakdown s = career.computeScore(*c, *j);
			cout << "  " << BOLD << CYAN << "#" << (i + 1) << RESET << "  " << BOLD << c->name << RESET
				<< DIM << "  |  " << qualificationName(c->qualification) << ", " << c->experience << " yr  |  "
				<< capitalize(c->preferedLocation) << "  |  candidate " << c->id << RESET << endl;
			cout << "     ";
			scoreBar(s.total);
			cout << endl;
			skillMatchLine(*c, *j);
			breakdownLine(s);
			cout << endl;
		}
		pause();
	}
	void matchMenu()
	{
		while (true)
		{
			header("Smart Match", "Rule-based suitability scores out of 100");
			menuItem("1", "Recommend jobs for a candidate", "");
			menuItem("2", "Find best candidates for a job", "");
			menuItem("3", "How is the score calculated?", "");
			menuItem("0", "Back", "");
			cout << endl;
			int choice = readInt("Choose", 0, 3);
			if (choice == 0)
				return;
			if (choice == 1)
				recommendJobsScreen();
			else if (choice == 2)
				recommendCandidatesScreen();
			else if (choice == 3)
				scoreHelp();
		}
	}
	void scoreHelp()
	{
		header("How the Score Works", "Every candidate-job pair gets points out of 100");
		cout << "  " << fit("Skills", 14) << BOLD << "40" << RESET << "   40 x (required skills the candidate has / required skills)" << endl;
		cout << "  " << fit("Degree", 14) << BOLD << "20" << RESET << "   meets the minimum = 20, one level below = 8" << endl;
		cout << "  " << fit("Experience", 14) << BOLD << "15" << RESET << "   meets the minimum = 15, otherwise in proportion" << endl;
		cout << "  " << fit("Interest", 14) << BOLD << "15" << RESET << "   the job's domain matches the candidate's interest" << endl;
		cout << "  " << fit("City + pay", 14) << BOLD << "10" << RESET << "   same location = 5, salary at or above expectation = 5" << endl;
		line();
		info("Candidates more than one degree level below the minimum are skipped.");
		info("Equal scores: the higher ID is ranked first.");
		pause();
	}
	//---------------- search ----------------
	void searchBySkill()
	{
		header("Search Jobs by Skill", "Hash table lookup, O(1) on average");
		string s = readText("Skill (e.g. python)", false);
		LinkedList<int>* ids = career.jobsWithSkill(s);
		cout << endl;
		if (ids == nullptr)
		{
			error("No job needs \"" + career.normalize(s) + "\".");
			pause();
			return;
		}
		jobTableHeader();
		NodeforLinkedlist<int>* p = ids->getHead();
		while (p != nullptr)
		{
			Job* j = career.findJob(p->data);
			if (j != nullptr)
				jobRow(*j);
			p = p->next;
		}
		line();
		info(to_string(ids->getSize()) + " job(s) need " + career.normalize(s));
		pause();
	}
	void searchBySalary()
	{
		header("Search Jobs by Salary Range", "BST range query, skips whole subtrees outside the range");
		int low = readInt("Minimum salary in thousands", 0, 100000);
		int high = readInt("Maximum salary in thousands", low, 100000);
		LinkedList<int> ids = career.jobsInSalaryRange(low, high);
		cout << endl;
		if (ids.getSize() == 0)
		{
			error("No job pays between " + money(low) + " and " + money(high) + ".");
			pause();
			return;
		}
		jobTableHeader();
		NodeforLinkedlist<int>* p = ids.getHead();
		while (p != nullptr)
		{
			Job* j = career.findJob(p->data);
			if (j != nullptr)
				jobRow(*j);
			p = p->next;
		}
		line();
		info(to_string(ids.getSize()) + " job(s) between " + money(low) + " and " + money(high) + ", lowest salary first");
		pause();
	}
	void searchMenu()
	{
		while (true)
		{
			header("Search", "Find jobs and people quickly");
			menuItem("1", "Jobs by skill", "hash table");
			menuItem("2", "Jobs by salary range", "BST");
			menuItem("3", "Job by ID", "AVL");
			menuItem("4", "Candidate by ID", "AVL");
			menuItem("0", "Back", "");
			cout << endl;
			int choice = readInt("Choose", 0, 4);
			if (choice == 0)
				return;
			if (choice == 1)
				searchBySkill();
			else if (choice == 2)
				searchBySalary();
			else if (choice == 3)
				findJobById();
			else if (choice == 4)
				findCandidateById();
		}
	}
	//---------------- under the hood ----------------
	void heightBar(const string& label, int height, int maxHeight, const string& color)
	{
		int length = maxHeight == 0 ? 0 : height * 50 / maxHeight;
		if (length == 0 && height > 0)
			length = 1;
		cout << "  " << fit(label, 12) << color << repeat('#', length) << RESET << " " << BOLD << height << RESET << endl;
	}
	void underTheHood()
	{
		header("Under the Hood", "Why the project uses both a BST and an AVL tree");
		cout << "  " << BOLD << "Live structures" << RESET << endl;
		line();
		cout << "  " << fit("Job ID AVL height", 30) << career.jobAVLHeight() << DIM << "   (" << career.getActiveJobs() << " jobs)" << RESET << endl;
		cout << "  " << fit("Salary BST height", 30) << career.salaryBSTHeight() << DIM << "   (salaries arrive in random order)" << RESET << endl;
		cout << endl;
		info("Experiment: insert the IDs 1, 2, 3 ... n in sorted order into a fresh AVL and a fresh BST.");
		int n = readInt("n (10 to 3000)", 10, 3000);
		int avlHeight = 0;
		int bstHeightResult = 0;
		career.heightDemo(n, avlHeight, bstHeightResult);
		cout << endl;
		heightBar("AVL", avlHeight, bstHeightResult, GREEN);
		heightBar("BST", bstHeightResult, bstHeightResult, RED);
		line();
		cout << "  A search in the BST may visit " << RED << BOLD << bstHeightResult << RESET << " nodes, but only "
			<< GREEN << BOLD << avlHeight << RESET << " in the AVL." << endl;
		info("Sorted IDs turn a plain BST into a line, which is why IDs go in the AVL.");
		pause();
	}
	//---------------- main menu ----------------
	void menuItem(const string& key, const string& text, const string& note)
	{
		cout << "    " << CYAN << BOLD << "[" << key << "]" << RESET << "  " << fit(text, 34) << DIM << note << RESET << endl;
	}
	void banner()
	{
		clear();
		cout << CYAN << BOLD;
		cout << R"(       ____                              _    ___ )" << endl;
		cout << R"(      / ___|__ _ _ __ ___  ___ _ __     / \  |_ _|)" << endl;
		cout << R"(     | |   / _` | '__/ _ \/ _ \ '__|   / _ \  | | )" << endl;
		cout << R"(     | |__| (_| | | |  __/  __/ |     / ___ \ | | )" << endl;
		cout << R"(      \____\__,_|_|  \___|\___|_|    /_/   \_\___|)" << endl;
		cout << RESET << endl;
		cout << "      " << WHITE << "Intelligent Career and Job Recommendation System" << RESET << endl;
		cout << "      " << DIM << "Data Structures Semester Project  |  FAST NUCES CFD" << RESET << endl << endl;
		cout << "  " << DIM << repeat('-', WIDTH) << RESET << endl;
		cout << "   " << GREEN << BOLD << career.getActiveJobs() << RESET << " jobs     "
			<< GREEN << BOLD << career.getActiveCandidates() << RESET << " candidates     "
			<< DIM << "AVL height " << RESET << career.jobAVLHeight() << "     "
			<< DIM << "BST height " << RESET << career.salaryBSTHeight() << endl;
		cout << "  " << DIM << repeat('-', WIDTH) << RESET << endl << endl;
	}
public:
	Frontend(CareerSystem& c) : career(c)
	{
		enableColors();
	}
	void run()
	{
		while (true)
		{
			banner();
			menuItem("1", "Jobs", "post, browse, update, remove");
			menuItem("2", "Candidates", "register, browse, remove");
			menuItem("3", "Smart Match", "top jobs / best candidates");
			menuItem("4", "Search", "by skill, salary range or ID");
			menuItem("5", "Under the Hood", "BST vs AVL experiment");
			menuItem("0", "Exit", "");
			cout << endl;
			int choice = readInt("Choose", 0, 5);
			if (choice == 0)
			{
				clear();
				cout << endl << CYAN << BOLD << "  Thank you for using CareerAI. Good luck!" << RESET << endl << endl;
				return;
			}
			if (choice == 1)
				jobsMenu();
			else if (choice == 2)
				candidatesMenu();
			else if (choice == 3)
				matchMenu();
			else if (choice == 4)
				searchMenu();
			else if (choice == 5)
				underTheHood();
		}
	}
};
