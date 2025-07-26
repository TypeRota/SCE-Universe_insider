#include "umaSCE_Main.h"
#include <iostream>
using namespace umaSCE_main;

bool umaSCE_main::umaSCE_Main::getAttributes(const Basic& basic, const Rate& rate, const Unique& unique, const Bonus& bonus)
{
	try
	{
		_basic = basic;
		_rate = rate;
		_unique = unique;
		_bonus = bonus;
	}
	catch (const char* err)
	{
		std::cerr << "Error: " << err << std::endl;
		return false;
	}
	return true;
}

void umaSCE_main::umaSCE_Main::pushAttributes(Basic& basic,Rate& rate,Unique& unique,Bonus& bonus) const noexcept
{
	basic = _basic;
	rate = _rate;
	unique = _unique;
	bonus = _bonus;
}

void umaSCE_main::umaSCE_Main::destory() noexcept
{
	_basic = { "" };
	_rate = { 0 };
	_unique = { 0 };
	_bonus = { 0 };
}

bool umaSCE_main::umaSCE_Main::checked() const
{
	if (_basic.type > 4)
	{
		throw("未知的type值");
	}
	return true;
}

void umaSCE_main::umaSCE_Main::evalV1() noexcept
{
	_ept.friendshipRate = ((_rate.friendshipBonus + _unique.friendshipBonus) * 0.01f + 1.0f) *
		(_rate.moodEffect + _unique.moodEffect) * 0.002f *
		(_rate.traningEffect + _unique.traningEffect) * 0.01f;
	_ept.nonSpecialtyRate = (_rate.moodEffect + _unique.moodEffect) * 0.002f *
		(_rate.traningEffect + _unique.traningEffect) * 0.01f;
}

void umaSCE_main::umaSCE_Main::pullEvalV1(float& friendshipRate, float& nonSpecialtyRate)  noexcept
{
	evalV1();
	friendshipRate = _ept.friendshipRate;
	nonSpecialtyRate = _ept.nonSpecialtyRate;
}

void umaSCE_main::umaSCE_Main::evalV2()
{
	short bonus = 0;
	switch (_basic.type)
	{
	case 0:
		bonus = _bonus.speed;
		break;
	case 1:
		bonus = _bonus.stamina;
		break;
	case 2:
		bonus = _bonus.power;
		break;
	case 3:
		bonus = _bonus.guts;
		break;
	case 4:
		bonus = _bonus.wit;
		break;
	default:
		throw("未知的type值");
		return;
	}
	evalV1();
	_ept.allFriendshipRate = _ept.friendshipRate + _ept.friendshipRate * bonus * 0.01f;
	_ept.allNonSpecialtyRate = _ept.unspecialtyRate + _ept.unspecialtyRate * bonus * 0.01f;
	_ept.nonSpecialtySpRate = _ept.unspecialtyRate + 0.1f * _ept.nonSpecialtyRate * _bonus.sp;
	_ept.specialtySpRate = _ept.specialtyRate + 0.1f * _ept.friendshipRate * _bonus.sp;
}

void umaSCE_main::umaSCE_Main::pullEvalV2(float& allFriendshipRate)
{
	evalV2();
	allFriendshipRate = _ept.allFriendshipRate;
}

void umaSCE_main::umaSCE_Main::evalV3()
{
	short bonus = 0;
	switch (_basic.type)
	{
	case 0:
		bonus = _bonus.speed;
		break;
	case 1:
		bonus = _bonus.stamina;
		break;
	case 2:
		bonus = _bonus.power;
		break;
	case 3:
		bonus = _bonus.guts;
		break;
	case 4:
		bonus = _bonus.wit;
		break;
	default:
		throw("未知的type值");
		return;
	}
	evalV2();
	_ept.specialtyRate = (_rate.specialtyPriority + _unique.specialtyPriority + 100.0f) /
		(_rate.specialtyPriority + _unique.specialtyPriority + 550.0f);
	_ept.unspecialtyRate = 100.0f / (_rate.specialtyPriority + _unique.specialtyPriority + 550.0f);
	_ept.nonTrainingRate = 50.0f / (_rate.specialtyPriority + _unique.specialtyPriority + 550.0f);
	_ept.v3 = static_cast<int>((_ept.specialtyRate * _ept.allFriendshipRate + (_ept.unspecialtyRate * _ept.allNonSpecialtyRate) * 4) - 0.909f) * 10000;
}

void umaSCE_main::umaSCE_Main::pullEvalV3(float& specialtyRate, float& unspecialtyRate, float& nonTrainingRate)
{
	evalV3();
	specialtyRate = _ept.specialtyRate;
	unspecialtyRate = _ept.unspecialtyRate;
	nonTrainingRate = _ept.nonTrainingRate;
}

void umaSCE_main::umaSCE_Main::evalV4()
{
	evalV2();
	//失效率
	float failureRate = ((80.0f - _rate.initalFriendship) / 5.0f) / 72.0f;
	float failureSpecialtyRate = failureRate * _ept.specialtyRate;
	float failureUnspecialtyRate = failureRate * _ept.unspecialtyRate;
	//有效率
	float successSpecialtyRate = _ept.specialtyRate - failureSpecialtyRate;
	float successUnspecialtyRate = _ept.unspecialtyRate - failureUnspecialtyRate;

	_ept.v4main = (static_cast<int>((_ept.allFriendshipRate * successSpecialtyRate) + 
		(_ept.allNonSpecialtyRate * failureSpecialtyRate) - _ept.specialtyRate) * 10000);
	_ept.v4sp = (static_cast<int>((failureSpecialtyRate + failureUnspecialtyRate) *
		_ept.nonSpecialtySpRate + (successSpecialtyRate + successUnspecialtyRate) * 
		_ept.specialtySpRate - (_ept.specialtyRate + _ept.unspecialtyRate)) * 10000);
	switch (_basic.type)
	{
	case 0:
		_ept.v4fold = (static_cast<int>(_ept.unspecialtyRate * (4 * _ept.nonSpecialtyRate * (_bonus.stamina + _bonus.power + _bonus.guts + _bonus.wit)) - 4.0f * _ept.unspecialtyRate) * 10000);
		break;
	case 1:
		_ept.v4fold = (static_cast<int>(_ept.unspecialtyRate * (4 * _ept.nonSpecialtyRate * (_bonus.speed + _bonus.power + _bonus.guts + _bonus.wit)) - 4.0f * _ept.unspecialtyRate) * 10000);
		break;
	case 2:
		_ept.v4fold = (static_cast<int>(_ept.unspecialtyRate * (4 * _ept.nonSpecialtyRate * (_bonus.speed + _bonus.stamina + _bonus.guts + _bonus.wit)) - 4.0f * _ept.unspecialtyRate) * 10000);
		break;
	case 3:
		_ept.v4fold = (static_cast<int>(_ept.unspecialtyRate * (4 * _ept.nonSpecialtyRate * (_bonus.speed + _bonus.power + _bonus.stamina + _bonus.wit)) - 4.0f * _ept.unspecialtyRate) * 10000);
		break;
	case 4:
		_ept.v4fold = (static_cast<int>(_ept.unspecialtyRate * (4 * _ept.nonSpecialtyRate * (_bonus.speed + _bonus.power + _bonus.guts + _bonus.stamina)) - 4.0f * _ept.unspecialtyRate) * 10000);
		break;
	default:
		throw("未知的type值");
		break;
	}
}

void umaSCE_main::umaSCE_Main::pullEvalV4(int& v4main, int& v4fold, int& v4sp)
{
	evalV4();
	v4main = _ept.v4main;
	v4fold = _ept.v4fold;
	v4sp = _ept.v4sp;
}

