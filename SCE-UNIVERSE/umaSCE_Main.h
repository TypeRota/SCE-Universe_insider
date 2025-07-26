#pragma once
#include <string>
namespace umaSCE_main 
{
class umaSCE_Main
{
public:
	//特殊属性
	struct Basic
	{
		std::string name = "";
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
		//基础友情加成（v1）
		float friendshipRate = 0.0f;
		//逛街加成（v1）
		float nonSpecialtyRate = 0.0f;
		//总友情加成（v2）（包含属性加成）
		float allFriendshipRate = 0.0f;
		//总逛街加成（v2）
		float allNonSpecialtyRate = 0.0f;
		//基础SP加成（v2）不包含友情加成，仅计算了单个逛街训练）
		float nonSpecialtySpRate = 0.0f;
		//友情训练SP加成（v2）
		float specialtySpRate = 0.0f;

		//真实得意训练率（v3）
		float specialtyRate = 0.0f;
		//逛街训练率（v3）
		float unspecialtyRate = 0.0f;
		//逃训率（v3）
		float nonTrainingRate = 0.0f;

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

	//获取基础属性
	bool getAttributes(const Basic& basic, const Rate& rate, const Unique& unique, const Bonus& bonus);
	//返回类的值
	void pushAttributes(Basic& basic,Rate& rate,Unique& unique,Bonus& bonus) const noexcept;

	//释放属性
	void destory() noexcept;
	//检查类是否有意外的值
	[[nodiscard]] bool checked() const;
	//计算
	void evalV1() noexcept;
	void pullEvalV1(float& friendshipRate,float& nonSpecialtyRate) noexcept;
	void evalV2();
	void pullEvalV2(float& allFriendshipRate);
	void evalV3();
	void pullEvalV3(float& specialtyRate, float& unspecialtyRate, float& nonTrainingRate);
	void evalV4();
	void pullEvalV4(int& v4main, int& v4fold, int& v4sp);


private:
		Basic _basic;
		Rate _rate;
		Unique _unique;
		Bonus _bonus;
		Ept _ept;
};
}
