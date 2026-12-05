#pragma once
#include<iostream>
#include"DynamicArray.cpp"
#include"HashTable.cpp"
#include"BST.cpp"
#include"AVL.cpp"
#include"LinkedList.cpp"
#include"BinaryHeap.cpp"
#include"JobandCandidate.cpp"
using namespace std;
//Points earned by one candidate for one job (total out of 100).
class ScoreBreakdown {
public:
	int skillPoints;
	int qualificationPoints;
	int experiencePoints;
	int interestPoints;
	int locationSalaryPoints;
	int total;
	int matchedSkills;
	int requiredSkills;
	ScoreBreakdown()
	{
		skillPoints = 0;
		qualificationPoints = 0;
		experiencePoints = 0;
		interestPoints = 0;
		locationSalaryPoints = 0;
		total = 0;
		matchedSkills = 0;
		requiredSkills = 0;
	}
};
class CareerSystem {
private:
	DynamicArray<Job> JobObject;
	AVL ID;
	BST salary;
	HashTable skill;
	DynamicArray<Candidate> CandidateObject;
	AVL candidateID;
	HashTable candidateSkill;
	int activeJobs;
	int activeCandidates;
	int bstHeight(NodeforBST* p)
	{
		if (p == nullptr)
			return 0;
		int hl = bstHeight(p->lchild);
		int hr = bstHeight(p->rchild);
		return hl > hr ? hl + 1 : hr + 1;
	}
	void cleanList(LinkedList<string>& list)
	{
		LinkedList<string> cleaned;
		NodeforLinkedlist<string>* p = list.getHead();
		while (p != nullptr)
		{
			string s = normalize(p->data);
			if (s != "" && !cleaned.contains(s))
				cleaned.insert(s);
			p = p->next;
		}
		list = cleaned;
	}
	bool isEligible(Candidate& c, Job& j)
	{
		return c.qualification >= j.minQualification - 1;
	}
	void addSampleJob(int id, string title, string company, string city, string domain,
		int sal, int minQualification, int minExperience, string skills)
	{
		Job j(id, title, company, sal, minQualification, minExperience, domain, city);
		splitInto(skills, j.requiredSkils);
		Addjob(j);
	}
	void addSampleCandidate(int id, string name, string city, int qualification, int experience,
		int expectedSalary, string skills, string interest)
	{
		Candidate c(id, name, qualification, experience, interest, city, expectedSalary);
		splitInto(skills, c.skills);
		addCandidate(c);
	}
public:
	CareerSystem()
	{
		activeJobs = 0;
		activeCandidates = 0;
	}
	//lowercase + trim spaces so "Python " and "python" match
	string normalize(const string& s)
	{
		int start = 0;
		int end = (int)s.length() - 1;
		while (start <= end && s[start] == ' ')
			start++;
		while (end >= start && s[end] == ' ')
			end--;
		string r = "";
		for (int i = start; i <= end; i++)
		{
			char c = s[i];
			if (c >= 'A' && c <= 'Z')
				c = c - 'A' + 'a';
			r += c;
		}
		return r;
	}
	//"python, SQL , git" -> python, sql, git
	void splitInto(const string& text, LinkedList<string>& list)
	{
		string word = "";
		for (int i = 0; i <= (int)text.length(); i++)
		{
			if (i == (int)text.length() || text[i] == ',')
			{
				string s = normalize(word);
				if (s != "" && !list.contains(s))
					list.insert(s);
				word = "";
			}
			else
				word += text[i];
		}
	}
	//---------------- jobs ----------------
	bool Addjob(Job j)
	{
		if (j.id <= 0 || ID.SearchIDS(j.id) != -1)
			return false;
		cleanList(j.requiredSkils);
		j.location = normalize(j.location);
		j.domain = normalize(j.domain);
		j.isActive = true;
		JobObject.pushBack(j);
		int index = JobObject.getSize() - 1;
		ID.root = ID.insertinAVL(ID.root, j.id, index);
		salary.root = salary.insertinBST(salary.root, j.salary, j.id);
		NodeforLinkedlist<string>* p = j.requiredSkils.getHead();
		while (p != nullptr)
		{
			skill.insert(p->data, j.id);
			p = p->next;
		}
		activeJobs++;
		return true;
	}
	Job* findJob(int id)
	{
		int index = ID.SearchIDS(id);
		if (index == -1)
			return nullptr;
		return &JobObject.get(index);
	}
	bool deleteJob(int id)
	{
		Job* j = findJob(id);
		if (j == nullptr)
			return false;
		NodeforLinkedlist<string>* p = j->requiredSkils.getHead();
		while (p != nullptr)
		{
			skill.remove(p->data, id);
			p = p->next;
		}
		salary.root = salary.deleteinBST(salary.root, j->salary, id);
		ID.root = ID.deletenodefromAVL(ID.root, id);
		j->isActive = false;
		activeJobs--;
		return true;
	}
	bool updateJobSalary(int id, int newSalary)
	{
		Job* j = findJob(id);
		if (j == nullptr)
			return false;
		salary.root = salary.deleteinBST(salary.root, j->salary, id);
		j->salary = newSalary;
		salary.root = salary.insertinBST(salary.root, j->salary, id);
		return true;
	}
	//---------------- candidates ----------------
	bool addCandidate(Candidate c)
	{
		if (c.id <= 0 || candidateID.SearchIDS(c.id) != -1)
			return false;
		cleanList(c.skills);
		c.interest = normalize(c.interest);
		c.preferedLocation = normalize(c.preferedLocation);
		c.isActive = true;
		CandidateObject.pushBack(c);
		int index = CandidateObject.getSize() - 1;
		candidateID.root = candidateID.insertinAVL(candidateID.root, c.id, index);
		NodeforLinkedlist<string>* p = c.skills.getHead();
		while (p != nullptr)
		{
			candidateSkill.insert(p->data, c.id);
			p = p->next;
		}
		activeCandidates++;
		return true;
	}
	Candidate* findCandidate(int id)
	{
		int index = candidateID.SearchIDS(id);
		if (index == -1)
			return nullptr;
		return &CandidateObject.get(index);
	}
	bool deleteCandidate(int id)
	{
		Candidate* c = findCandidate(id);
		if (c == nullptr)
			return false;
		NodeforLinkedlist<string>* p = c->skills.getHead();
		while (p != nullptr)
		{
			candidateSkill.remove(p->data, id);
			p = p->next;
		}
		candidateID.root = candidateID.deletenodefromAVL(candidateID.root, id);
		c->isActive = false;
		activeCandidates--;
		return true;
	}
	//---------------- matching ----------------
	ScoreBreakdown computeScore(Candidate& c, Job& j)
	{
		ScoreBreakdown s;
		s.requiredSkills = j.requiredSkils.getSize();
		s.matchedSkills = j.requiredSkils.CountCommon(c.skills);
		if (s.requiredSkills == 0)
			s.skillPoints = 40;
		else
			s.skillPoints = 40 * s.matchedSkills / s.requiredSkills;
		if (c.qualification >= j.minQualification)
			s.qualificationPoints = 20;
		else if (c.qualification == j.minQualification - 1)
			s.qualificationPoints = 8;
		if (j.minExperience == 0 || c.experience >= j.minExperience)
			s.experiencePoints = 15;
		else
			s.experiencePoints = 15 * c.experience / j.minExperience;
		if (c.interest == j.domain)
			s.interestPoints = 15;
		if (c.preferedLocation == j.location)
			s.locationSalaryPoints = s.locationSalaryPoints + 5;
		if (j.salary >= c.expectedSalary)
			s.locationSalaryPoints = s.locationSalaryPoints + 5;
		s.total = s.skillPoints + s.qualificationPoints + s.experiencePoints
			+ s.interestPoints + s.locationSalaryPoints;
		return s;
	}
	//candidate skills -> hash table -> job ids -> score -> heap -> top k
	void recommendJobs(int candidateId, int k, DynamicArray<Heapitem>& result, int& considered)
	{
		considered = 0;
		Candidate* c = findCandidate(candidateId);
		if (c == nullptr)
			return;
		LinkedList<int> found;
		NodeforLinkedlist<string>* p = c->skills.getHead();
		while (p != nullptr)
		{
			LinkedList<int>* ids = skill.search(p->data);
			if (ids != nullptr)
			{
				NodeforLinkedlist<int>* q = ids->getHead();
				while (q != nullptr)
				{
					if (!found.contains(q->data))
						found.insert(q->data);
					q = q->next;
				}
			}
			p = p->next;
		}
		Maxheap heap(10);
		NodeforLinkedlist<int>* q = found.getHead();
		while (q != nullptr)
		{
			Job* j = findJob(q->data);
			if (j != nullptr && j->isActive && isEligible(*c, *j))
			{
				heap.insertinMaxheap(j->id, computeScore(*c, *j).total);
				considered++;
			}
			q = q->next;
		}
		for (int i = 0; i < k && !heap.isMaxheapempty(); i++)
			result.pushBack(heap.deleteinMaxheap());
	}
	//job skills -> hash table -> candidate ids -> score -> heap -> top k
	void recommendCandidates(int jobId, int k, DynamicArray<Heapitem>& result, int& considered)
	{
		considered = 0;
		Job* j = findJob(jobId);
		if (j == nullptr)
			return;
		LinkedList<int> found;
		NodeforLinkedlist<string>* p = j->requiredSkils.getHead();
		while (p != nullptr)
		{
			LinkedList<int>* ids = candidateSkill.search(p->data);
			if (ids != nullptr)
			{
				NodeforLinkedlist<int>* q = ids->getHead();
				while (q != nullptr)
				{
					if (!found.contains(q->data))
						found.insert(q->data);
					q = q->next;
				}
			}
			p = p->next;
		}
		Maxheap heap(10);
		NodeforLinkedlist<int>* q = found.getHead();
		while (q != nullptr)
		{
			Candidate* c = findCandidate(q->data);
			if (c != nullptr && c->isActive && isEligible(*c, *j))
			{
				heap.insertinMaxheap(c->id, computeScore(*c, *j).total);
				considered++;
			}
			q = q->next;
		}
		for (int i = 0; i < k && !heap.isMaxheapempty(); i++)
			result.pushBack(heap.deleteinMaxheap());
	}
	//---------------- searching ----------------
	LinkedList<int>* jobsWithSkill(const string& s)
	{
		return skill.search(s);
	}
	LinkedList<int> jobsInSalaryRange(int low, int high)
	{
		return salary.RangeQuery(low, high);
	}
	//---------------- browsing and stats ----------------
	int jobSlots()
	{
		return JobObject.getSize();
	}
	Job* jobAtSlot(int i)
	{
		if (!JobObject.get(i).isActive)
			return nullptr;
		return &JobObject.get(i);
	}
	int candidateSlots()
	{
		return CandidateObject.getSize();
	}
	Candidate* candidateAtSlot(int i)
	{
		if (!CandidateObject.get(i).isActive)
			return nullptr;
		return &CandidateObject.get(i);
	}
	int getActiveJobs()
	{
		return activeJobs;
	}
	int getActiveCandidates()
	{
		return activeCandidates;
	}
	int jobAVLHeight()
	{
		return ID.root == nullptr ? 0 : ID.root->height;
	}
	int salaryBSTHeight()
	{
		return bstHeight(salary.root);
	}
	//inserts ids 1..n in sorted order into a fresh AVL and BST and compares heights
	void heightDemo(int n, int& avlHeight, int& bstHeightResult)
	{
		AVL a;
		BST b;
		for (int i = 1; i <= n; i++)
		{
			a.root = a.insertinAVL(a.root, i, i);
			b.root = b.insertinBST(b.root, i, i);
		}
		avlHeight = a.root == nullptr ? 0 : a.root->height;
		bstHeightResult = bstHeight(b.root);
	}
	//---------------- sample data ----------------
	void loadSampleData()
	{
		addSampleJob(5001, "Backend Developer", "Ravi Tech", "Lahore", "web", 180, 3, 1, "c++, python, sql, git");
		addSampleJob(5002, "Data Analyst", "Indus Data", "Lahore", "data", 150, 3, 0, "python, sql, excel, statistics");
		addSampleJob(5003, "ML Engineer", "Hunza AI Labs", "Lahore", "ai", 250, 3, 2, "python, machine learning, tensorflow, sql");
		addSampleJob(5004, "Frontend Developer", "Clifton Digital", "Karachi", "web", 140, 3, 1, "javascript, html, css, react");
		addSampleJob(5005, "Mobile App Developer", "Shalimar Apps", "Lahore", "mobile", 160, 3, 1, "kotlin, java, git");
		addSampleJob(5006, "DevOps Engineer", "Thar Cloud", "Karachi", "cloud", 280, 3, 3, "linux, docker, aws, git");
		addSampleJob(5007, "QA Engineer", "Seaview Software", "Karachi", "testing", 110, 3, 0, "testing, selenium, sql");
		addSampleJob(5008, "Game Developer", "Mehran Games", "Lahore", "games", 170, 3, 1, "c++, unity, c#");
		addSampleJob(5009, "Cyber Security Analyst", "Margalla Security", "Islamabad", "security", 220, 3, 2, "networking, linux, python");
		addSampleJob(5010, "Junior Web Developer", "Lahore Web Works", "Lahore", "web", 90, 2, 0, "html, css, javascript");
		addSampleJob(5011, "Data Scientist", "Karakoram Analytics", "Karachi", "ai", 300, 4, 2, "python, machine learning, statistics, sql");
		addSampleJob(5012, "Embedded Engineer", "Potohar Embedded", "Islamabad", "embedded", 190, 3, 2, "c, c++, microcontrollers");
		addSampleJob(5013, "Cloud Engineer", "Thar Cloud", "Islamabad", "cloud", 210, 3, 2, "aws, linux, python");
		addSampleJob(5014, "Software Intern", "Saddar Software", "Karachi", "web", 50, 2, 0, "c++, git");
		addSampleJob(5015, "Database Administrator", "Margalla Data", "Islamabad", "data", 170, 3, 3, "sql, oracle, linux");
		addSampleJob(5016, "Full Stack Developer", "Clifton Digital", "Karachi", "web", 230, 3, 2, "javascript, react, node, sql");
		addSampleJob(5017, "AI Research Assistant", "Hunza AI Labs", "Lahore", "ai", 120, 4, 0, "python, machine learning, research");
		addSampleJob(5018, "IT Support Officer", "Faisal Networks", "Islamabad", "support", 80, 2, 0, "networking, windows, troubleshooting");
		addSampleJob(5019, "Business Analyst", "Indus Data", "Islamabad", "business", 160, 3, 1, "excel, sql, communication");
		addSampleJob(5020, "Unity Developer", "Mehran Games", "Karachi", "games", 130, 3, 1, "unity, c#, git");

		addSampleCandidate(1001, "Ali Raza", "Lahore", 3, 1, 150, "c++, python, sql, git", "web");
		addSampleCandidate(1002, "Ayesha Khan", "Karachi", 3, 2, 140, "javascript, html, css, react, node", "web");
		addSampleCandidate(1003, "Hamza Tariq", "Lahore", 4, 2, 220, "python, machine learning, tensorflow, statistics, sql", "ai");
		addSampleCandidate(1004, "Fatima Noor", "Islamabad", 3, 3, 180, "linux, aws, docker, python, git", "cloud");
		addSampleCandidate(1005, "Usman Ahmed", "Lahore", 3, 1, 120, "c++, unity, c#, git", "games");
		addSampleCandidate(1006, "Zainab Ali", "Karachi", 3, 0, 90, "testing, selenium, sql, python", "testing");
		addSampleCandidate(1007, "Bilal Hussain", "Islamabad", 3, 2, 200, "networking, linux, python, windows", "security");
		addSampleCandidate(1008, "Hira Saeed", "Lahore", 3, 0, 100, "python, sql, excel, statistics", "data");
		addSampleCandidate(1009, "Saad Malik", "Karachi", 2, 0, 60, "html, css, javascript, c++", "web");
		addSampleCandidate(1010, "Mariam Iqbal", "Islamabad", 3, 1, 150, "excel, sql, communication, python", "business");
		addSampleCandidate(1011, "Hassan Javed", "Lahore", 3, 1, 150, "kotlin, java, git, sql", "mobile");
		addSampleCandidate(1012, "Sana Riaz", "Islamabad", 3, 2, 180, "c, c++, microcontrollers, linux", "embedded");
		addSampleCandidate(1013, "Omar Farooq", "Karachi", 4, 4, 280, "python, machine learning, statistics, sql, aws", "ai");
		addSampleCandidate(1014, "Iqra Shahid", "Lahore", 2, 0, 50, "c++, git, html", "web");
		addSampleCandidate(1015, "Danish Akhtar", "Islamabad", 3, 4, 170, "sql, oracle, linux, python", "data");
	}
};
#include"Frontend.h"
int main()
{
	CareerSystem career;
	career.loadSampleData();
	Frontend app(career);
	app.run();
	return 0;
}