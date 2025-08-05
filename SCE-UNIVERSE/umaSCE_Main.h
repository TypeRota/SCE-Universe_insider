#pragma once
#include <string>
#include<iostream>

namespace umaSCE_main 
{
class umaSCE_Main

{
public:
	//特殊属性
	struct Basic
	{
		std::string name = "未命名";
		short type = 0;
	};
	//基础属性
	struct Rate
	{
		//友情加成
		unsigned short friendshipBonus = 0;
		//干劲加成
		unsigned short moodEffect = 0;
		//训练加成
		unsigned short traningEffect = 0;
		//初期羁绊
		unsigned short initalFriendship = 0;
		//得意率
		unsigned short specialtyPriority = 0;
	};
	//固有属性
	struct Unique
	{
		//友情加成
		unsigned short friendshipBonus = 0;
		//干劲加成
		unsigned short moodEffect = 0;
		//训练加成
		unsigned short traningEffect = 0;
		//初期羁绊
		unsigned short initalFriendship = 0;
		//得意率
		unsigned short specialtyPriority = 0;
	};
	//属性加成
	struct Bonus
	{
		struct
		{
			unsigned short speed = 0;
			unsigned short stamina = 0;
			unsigned short power = 0;
			unsigned short guts = 0;
			unsigned short wit = 0;
			unsigned short sp = 0;
		};
	};
	//分数
	struct Ept
	{
		//基础友情训练倍率(v1_ept)
		float friendshipRate = 0.0f;
		//基础训练倍率(unstrike_v1_ept)
		float nonSpecialtyRate = 0.0f;
		//总友情训练倍率 含属性加成(v2_ept/strike_v2_ept)
		float allFriendshipRate = 0.0f;
		//总训练倍率 含属性加成(unstrike_v2_ept)
		float allNonSpecialtyRate = 0.0f;

		//基础SP加成（v2）不包含友情加成，仅计算了单个逛街训练
		float nonSpecialtySpRate = 0.0f;
		//友情训练SP加成（v2）
		float specialtySpRate = 0.0f;

		//真实得意训练率(strike_rate)
		float specialtyRate = 0.0f;
		//逛街训练率(unstrike_rate)
		float unspecialtyRate = 0.0f;
		//逃训率(v3)
		float nonTrainingRate = 0.0f;

		//失效率(failure_rate)
		float failureRate = 0.0f;

		int v3 = 0;
		int v4main = 0;
		int v4fold = 0;
		int v4sp = 0;
	};

	//构造函数
	umaSCE_Main() = default;
	//析构函数
	~umaSCE_Main() = default;
	//复制构造函数
	umaSCE_Main(const umaSCE_Main& other) = default;
	umaSCE_Main& operator=(const umaSCE_Main& other) = default;
	//移动构造函数
	umaSCE_Main(umaSCE_Main&& other) noexcept = default;

	//basic rate uniqe bonus
	bool getAttributes(const Basic& basic, const Rate& rate, const Unique& unique, const Bonus& bonus);
	//basic rate uniqe bonus
	void pushAttributes(Basic& basic,Rate& rate,Unique& unique,Bonus& bonus) const noexcept;
	void pushEpt(Ept& ept) const noexcept;

	//释放属性
	void destory() noexcept;
	//检查类是否有意外的值
	[[nodiscard]] bool checked() const;
	//计算
	void evalV1() noexcept;
	void pullEvalV1(float& friendshipRate,float& nonSpecialtyRate) noexcept;
	bool evalV2();
	void pullEvalV2(float& allFriendshipRate);
	bool evalV3();
	void pullEvalV3(float& specialtyRate, float& unspecialtyRate, float& nonTrainingRate);
	bool evalV4();
	void pullEvalV4(int& v4main, int& v4fold, int& v4sp);

	//推送单个属性

	void pushName(std::string& name) noexcept { name = _basic.name; }
	std::string pushName() const noexcept { return _basic.name; }

	void pushType(short type) const noexcept { type = _basic.type; }
	short pushType() const noexcept { return _basic.type; }

	//friendshipBonus moodEffect traningEffect initalFriendship specialtyPriority
	void pushRate(const std::string& attr, short& carrier) const noexcept;
	//friendshipBonus moodEffect traningEffect initalFriendship specialtyPriority
	short pushRate(const std::string& attr) const noexcept;

	//friendshipBonus moodEffect traningEffect initalFriendship specialtyPriority
	void pushUnique(const std::string& attr, short& carrier) const noexcept;
	//friendshipBonus moodEffect traningEffect initalFriendship specialtyPriority
	short pushUnique(const std::string& attr) const noexcept;

	void pushBonus(const std::string& attr, short& carrier) const noexcept;
	short pushBonus(const std::string& attr) const noexcept;

	//friendshipRate nonSpecialtyRate allFriendshipRate allNonSpecialtyRate nonSpecialtySpRate specialtySpRate specialtyRate unspecialtyRate nonTrainingRate v3 v4main v4fold v4sp
	void pushEpt(const std::string& attr, float& carrier) const noexcept;
	//friendshipRate nonSpecialtyRate allFriendshipRate allNonSpecialtyRate nonSpecialtySpRate specialtySpRate specialtyRate unspecialtyRate nonTrainingRate v3 v4main v4fold v4sp
	void pushEpt(const std::string& attr, int& carrier) const noexcept;
	//friendshipRate nonSpecialtyRate allFriendshipRate allNonSpecialtyRate nonSpecialtySpRate specialtySpRate specialtyRate unspecialtyRate nonTrainingRate v3 v4main v4fold v4sp
	float pushEpt(const std::string& attr) const noexcept;
	int pushIntEpt(const std::string& attr) const noexcept;

	//获取单个属性

	void getName(const std::string& name) noexcept 
	{ 
		_basic.name = name; 
	};
	void getType(short type) noexcept { _basic.type = type; }
	//friendshipBonus moodEffect traningEffect initalFriendship specialtyPriority
	void getRate(const std::string& attr, const short& value);
	//friendshipBonus moodEffect traningEffect initalFriendship specialtyPriority
	void getUnique(const std::string& attr, const short& value);
	void getBonus(const std::string& attr, const short& value);

private:
	Basic _basic;
	Rate _rate;
	Unique _unique;
	Bonus _bonus;
	Ept _ept;
};

}
