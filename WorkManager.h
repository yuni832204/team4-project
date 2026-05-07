#pragma once
#include <string>
#include <vector>
#include "Player.h"
#include "DebtSystem.h" // 인터페이스 통일을 위해 추가

// [ 완벽한 추상 클래스로 업그레이드된 WorkBase ]
class WorkBase {
public:
	// 1. 추상 클래스/상속 구조에서는 반드시 가상 소멸자(virtual destructor)가 필요합니다.
	virtual ~WorkBase() {}

	// 공통 UI 기능 (기존과 동일)
	void drawHeader(const std::string& title, long long playerMoney);
	void drawFooter();

	// 2. 순수 가상 함수 (= 0) 선언! 이것이 WorkBase를 추상 클래스로 만듭니다.
	// 다형성을 위해 모든 자식들이 똑같은 매개변수를 받도록 인터페이스를 통일합니다.
	virtual void runMenu(Player& p, DebtSystem& d) = 0;
};

struct Job {
	std::string name;
	long long cost;
	double rateBoost;
	bool isOwned;
};

class JobManager : public WorkBase {
private:
	std::vector<Job> jobs;
public:
	JobManager();
	bool isAllJobsMastered() const;
	int getMasteredCount() const {
		int count = 0;
		for (const auto& j : jobs) if (j.isOwned) count++;
		return count;
	}
	// 부모의 순수 가상 함수를 반드시 재정의(override) 해야만 에러가 나지 않습니다.
	void runMenu(Player& p, DebtSystem& d) override;
};

struct UpgradeData {
	long long cost;
	long long targetSalary;
	std::string certName;
};

class UpgradeManager : public WorkBase {
private:
	int upgradeLevel;
	std::vector<UpgradeData> upgradeTable;
public:
	UpgradeManager();
	int getUpgradeLevel() const { return upgradeLevel; }
	void runMenu(Player& p, DebtSystem& d) override;
};

class RepayManager : public WorkBase {
public:
	void runMenu(Player& p, DebtSystem& d) override;
};