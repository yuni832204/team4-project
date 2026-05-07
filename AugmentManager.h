#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Player.h"
#include "DebtSystem.h"

// =========================================================
// [ 부모 클래스: 완벽한 추상 클래스 ]
// =========================================================
class AugmentBase {
protected:
	std::string name;
	std::string desc;
	int tier; // 0: SILVER, 1: GOLD, 2: PLATINUM

public:
	AugmentBase(std::string n, std::string d, int t) : name(n), desc(d), tier(t) {}
	virtual ~AugmentBase() {} // 다형성을 위한 가상 소멸자 필수

	std::string getName() const { return name; }
	std::string getDesc() const { return desc; }
	int getTier() const { return tier; }

	// [ 핵심 ] 자식들이 무조건 구현해야 하는 순수 가상 함수
	virtual void apply(Player& p, DebtSystem& d) = 0;
};

// =========================================================
// [ 자식 클래스: 실버 (금액 증감) ]
// =========================================================
class SilverAugment : public AugmentBase {
private:
	long long amount;
public:
	SilverAugment(std::string n, std::string d, long long amt);
	void apply(Player& p, DebtSystem& d) override;
};

// =========================================================
// [ 자식 클래스: 골드 (효율 증감) ]
// =========================================================
class GoldAugment : public AugmentBase {
private:
	double rate;
public:
	GoldAugment(std::string n, std::string d, double r);
	void apply(Player& p, DebtSystem& d) override;
};

// =========================================================
// [ 자식 클래스: 플래티넘 (금액 + 효율 증가) ]
// =========================================================
class PlatinumAugment : public AugmentBase {
private:
	long long amount;
	double rate;
public:
	PlatinumAugment(std::string n, std::string d, long long amt, double r);
	void apply(Player& p, DebtSystem& d) override;
};

// =========================================================
// [ 매니저 클래스 ]
// =========================================================
class AugmentManager {
private:
	int luckLevel;
	bool condCertSeen;
	bool condRepaySeen;
	bool condJobSeen;

	// 내부에서만 사용하는 팩토리 메서드 (증강 3개 생성)
	std::vector<std::unique_ptr<AugmentBase>> generateChoices();

public:
	AugmentManager();

	int getLuckLevel() const { return luckLevel; }
	void addLuckLevel() { luckLevel++; }

	// GameManager의 LevelUp 체커에서 사용하는 함수들
	bool isCertConditionMet() const { return condCertSeen; }
	void setCertConditionMet() { condCertSeen = true; }
	bool isRepayConditionMet() const { return condRepaySeen; }
	void setRepayConditionMet() { condRepaySeen = true; }
	bool isJobConditionMet() const { return condJobSeen; }
	void setJobConditionMet() { condJobSeen = true; }

	void runAugmentSelection(Player& p, DebtSystem& d);
};