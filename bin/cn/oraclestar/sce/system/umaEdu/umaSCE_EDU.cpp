#include<iostream>
#include<random>
#include "umaSCE_EDU.h"
#include <climits>
#include <chrono>

bool umaSCE_main::umaSCE_edu::umaSCE_EDU::initialize(umaSCE_Main uma)
{
    cards.clear();
    //将玩家的支援卡加入队列中
    umaSCE_Card pCard(uma);
    pCard.friendship = pCard.pushRate("initalFriendship");
    cards.push_back(pCard);

    //插入其他支援卡
    {
        umaSCE_Main umaTemp;

        umaTemp.getAttributes({ "",type::speed }, { 30,20,10,30,65 }, { 0,0,0,0,0 }, { {2,0,1,0,0,0} });
        umaSCE_Card sCard(umaTemp);
        sCard.friendship = sCard.pushRate("initalFriendship");
        cards.push_back(sCard);

        umaTemp.getAttributes({ "",type::stamina }, { 30,20,10,30,65 }, { 0,0,0,0,0 }, { {0,2,0,1,0,0} });
        umaSCE_Card sCard1(umaTemp);
        sCard1.friendship = sCard.pushRate("initalFriendship");
        cards.push_back(sCard1);

        umaTemp.getAttributes({ "",type::power }, { 30,20,10,30,65 }, { 0,0,0,0,0 }, { {0,1,2,0,0,0} });
        umaSCE_Card sCard2(umaTemp);
        sCard2.friendship = sCard2.pushRate("initalFriendship");
        cards.push_back(sCard2);

        umaTemp.getAttributes({ "",type::guts }, { 30,20,10,30,65 }, { 0,0,0,0,0 }, { {1,0,1,2,0,0} });
        umaSCE_Card sCard4(umaTemp);
        sCard4.friendship = sCard4.pushRate("initalFriendship");
        cards.push_back(sCard4);

        umaTemp.getAttributes({ "",type::wit }, { 30,20,10,30,65 }, { 0,0,0,0,0 }, { {1,0,0,0,2,1} });
        umaSCE_Card sCard3(umaTemp);
        sCard3.friendship = sCard3.pushRate("initalFriendship");
        cards.push_back(sCard3);
    }

    //计算v3，后续使用
    for (auto& card : cards)
    {
        card.evalV3();
    }

    //分配场地基础属性加成 - Lv1
    trainingBonusVector = {
        {11,0,2,0,0,7,-20},
        {0,8,0,6,0,7,-21},
        {0,4,10,0,0,7,-21},
        {2,0,2,10,0,7,-21},
        {3,0,0,0,7,5,5}
    };
    /*
    * Lv2:
    * {12	0	2	0	0	7	-22}
    * {0	9	0	6	0	7	-23}
    * {0	4	11	0	0	7	-23}
    * {2	0	2	11	0	7	-23}
    * {3	0	0	0	8	5	5}
    * 
    * Lv3:
    * {13	0	3	0	0	7	-23}
    * {0	10	0	7	0	7	-24}
    * {0	5	12	0	0	7	-24}
    * {2	0	2	12	0	7	-24}
    * {4	0	0	0	9	5	5}
    * 
    * Lv4:
    * {14	0	3	0	0	7	-25}
    * {0	11	0	7	0	7	-26}
    * {0	5	13	0	0	7	-26}
    * {2	0	2	13	0	7	-26}
    * {4	0	0	0	10	5	5}
    * 
    * Lv5:
    * {15	0	4	0	0	7	-26}
    * {0	12	0	8	0	7	-27}
    * {0	6	14	0	0	7	-27}
    * {3	0	3	14	0	7	-27}
    * {5	0	0	0	11	5	5}
    */

    //初始化马娘属性
    umaAttr = { 100,100,100,100,100,300 };

    //
    for (auto& tr : trainingDataVector)
    {
        tr = { 0,0,0,0,0,0 };
    }

    //训练场点击次数归零
    for (auto& num : clickNum)
    {
        num = 0;
    }

    //初始化训练场等级
    for (auto& lv : trainingLv)
    {
        lv = 1;
    }

    return true;
}

void umaSCE_main::umaSCE_edu::umaSCE_EDU::tidy()
{
    //清空场地收益
    for (auto& tr : trainingDataVector)
    {
        tr = { 0,0,0,0,0,0 };
    }
    //清除支援卡位置信息
    for (auto& card : cardAllocation)
    {
        card.second.clear();
    }
    //清空评分
    for (auto& so : sorceEpt)
    {
        so = 0;
    }
}

void umaSCE_main::umaSCE_edu::umaSCE_EDU::roundLoop()
{
    allocate();
    //计算每个场地的收益
    pretreatment();
    //计算场地加权评分
    score();
    //模拟点击
    simulateClick();
}

void umaSCE_main::umaSCE_edu::umaSCE_EDU::allocate()
{
    for (auto& card : cards)
    {
        std::uniform_real_distribution<float> dist(0.0f, 1.0f);
        float r = dist(rng);
        if (r <= card.pushEpt("specialtyRate"))
        {
            //暴击训练
            card.trainingType = card.pushType();
        }
        else if (r > card.pushEpt("specialtyRate") && r <= (card.pushEpt("unspecialtyRate") * 4))
        {
            //除自己的type外的其他训练（随机）
            short t = card.pushType();
            while (card.trainingType == t)
            {
                card.trainingType = rng() % 5;
            }
        }
        else
        {
            card.trainingType = type::sp;
        }
    }
    //将分配的信息写入cardAllocation
    for (auto& card : cards)
    {
        cardAllocation[card.trainingType].push_back(card);
    }

}

void umaSCE_main::umaSCE_edu::umaSCE_EDU::pretreatment()
{
    for (auto& area : cardAllocation)
    {
        if (area.first != type::sp)
        {
            //整合属性加成
            trainingBonus bonus = trainingBonusVector[area.first];
            for (auto& card : cards)
            {
                bonus.speed += card.pushRate("speed");
                bonus.stamina += card.pushRate("stamina");
                bonus.power += card.pushRate("power");
                bonus.guts += card.pushRate("guts");
                bonus.wit += card.pushRate("wit");
                bonus.sp += card.pushRate("sp");
            }
            //整合友情干劲训练加成
            umaMain umaMainTemp;
            for (auto& card : area.second)
            {
                if (card.friendship > 79)
                {
                    unsigned short temp = card.pushRate("friendshipBonus");
                    float r = temp * 0.01f + 1.0f;
                    float umaR = umaMainTemp.friendshipBonus * 0.01f + 1.0f;
                    
                    umaMainTemp.friendshipBonus += (r * umaR - 1.0f) * 100.0f;
                }
                umaMainTemp.moodEffect += card.pushRate("moodEffect");
                umaMainTemp.traningEffect += card.pushRate("traningEffect");
            }

            umaSCE_Main umaTemp;
            umaTemp.getAttributes(
                { "",short(area.first) },
                { umaMainTemp.friendshipBonus,umaMainTemp.moodEffect,umaMainTemp.traningEffect,0,0 },
                { 0,0,0,0,0 },
                { 0,0,0,0,0,0 }
            );

            //计算主收益倍率 和 副收益倍率
            umaTemp.evalV1();

            //计算收益
            switch (area.first)
            {
            case 0:
                trainingDataVector[area.first].speed = bonus.speed * umaTemp.pushEpt("friendshipRate");
                trainingDataVector[area.first].power = bonus.power * umaTemp.pushEpt("friendshipRate");
                break;
            case 1:
                trainingDataVector[area.first].stamina = bonus.stamina * umaTemp.pushEpt("friendshipRate");
                trainingDataVector[area.first].guts = bonus.guts * umaTemp.pushEpt("friendshipRate");
				break;
            case 2:
                trainingDataVector[area.first].power = bonus.power * umaTemp.pushEpt("friendshipRate");
				trainingDataVector[area.first].speed = bonus.stamina * umaTemp.pushEpt("friendshipRate");
                break;
            case 3:
                trainingDataVector[area.first].power = bonus.power * umaTemp.pushEpt("friendshipRate");
                trainingDataVector[area.first].speed = bonus.speed * umaTemp.pushEpt("friendshipRate");
                trainingDataVector[area.first].guts = bonus.guts * umaTemp.pushEpt("friendshipRate");
                break;
            case 4:
                trainingDataVector[area.first].speed = bonus.speed * umaTemp.pushEpt("friendshipRate");
                trainingDataVector[area.first].wit = bonus.wit * umaTemp.pushEpt("friendshipRate");
                break;
            default:
                break;
            }
            trainingDataVector[area.first].sp = bonus.sp * umaTemp.pushEpt("friendshipRate");

            //trainingDataVector[area.first].speed = bonus.speed * umaTemp.pushEpt("friendshipRate");
            //trainingDataVector[area.first].stamina = bonus.stamina * umaTemp.pushEpt("friendshipRate");
            //trainingDataVector[area.first].power = bonus.power * umaTemp.pushEpt("friendshipRate");
            //trainingDataVector[area.first].guts = bonus.guts * umaTemp.pushEpt("friendshipRate");
            //trainingDataVector[area.first].wit = bonus.wit * umaTemp.pushEpt("friendshipRate");

            //switch (area.first)
            //{
            //case 0:
            //    trainingDataVector[area.first].speed = bonus.speed * umaTemp.pushEpt("friendshipRate");
            //    trainingDataVector[area.first].stamina = bonus.stamina * umaTemp.pushEpt("nonSpecialtyRate");
            //    trainingDataVector[area.first].power = bonus.power * umaTemp.pushEpt("nonSpecialtyRate");
            //    trainingDataVector[area.first].guts = bonus.guts * umaTemp.pushEpt("nonSpecialtyRate");
            //    trainingDataVector[area.first].wit = bonus.wit * umaTemp.pushEpt("nonSpecialtyRate");
            //    trainingDataVector[area.first].sp = bonus.sp * umaTemp.pushEpt("friendshipRate");
            //    break;
            //case 1:
            //    trainingDataVector[area.first].speed = bonus.speed * umaTemp.pushEpt("nonSpecialtyRate");
            //    trainingDataVector[area.first].stamina = bonus.stamina * umaTemp.pushEpt("friendshipRate");
            //    trainingDataVector[area.first].power = bonus.power * umaTemp.pushEpt("nonSpecialtyRate");
            //    trainingDataVector[area.first].guts = bonus.guts * umaTemp.pushEpt("nonSpecialtyRate");
            //    trainingDataVector[area.first].wit = bonus.wit * umaTemp.pushEpt("nonSpecialtyRate");
            //    trainingDataVector[area.first].sp = bonus.sp * umaTemp.pushEpt("friendshipRate");
            //    break;
            //case 2:
            //    trainingDataVector[area.first].speed = bonus.speed * umaTemp.pushEpt("nonSpecialtyRate");
            //    trainingDataVector[area.first].stamina = bonus.stamina * umaTemp.pushEpt("nonSpecialtyRate");
            //    trainingDataVector[area.first].power = bonus.power * umaTemp.pushEpt("friendshipRate");
            //    trainingDataVector[area.first].guts = bonus.guts * umaTemp.pushEpt("nonSpecialtyRate");
            //    trainingDataVector[area.first].wit = bonus.wit * umaTemp.pushEpt("nonSpecialtyRate");
            //    trainingDataVector[area.first].sp = bonus.sp * umaTemp.pushEpt("friendshipRate");
            //    break;
            //case 3:
            //    trainingDataVector[area.first].speed = bonus.speed * umaTemp.pushEpt("nonSpecialtyRate");
            //    trainingDataVector[area.first].stamina = bonus.stamina * umaTemp.pushEpt("nonSpecialtyRate");
            //    trainingDataVector[area.first].power = bonus.power * umaTemp.pushEpt("nonSpecialtyRate");
            //    trainingDataVector[area.first].guts = bonus.guts * umaTemp.pushEpt("friendshipRate");
            //    trainingDataVector[area.first].wit = bonus.wit * umaTemp.pushEpt("nonSpecialtyRate");
            //    trainingDataVector[area.first].sp = bonus.sp * umaTemp.pushEpt("friendshipRate");
            //    break;
            //default:
            //    break;
            //}

        }
    }
}

void umaSCE_main::umaSCE_edu::umaSCE_EDU::score()
{
    for (short i = 0; i < sorceEpt.size(); i++)
    {
        sorceEpt[i] =
            trainingDataVector[i].speed +
            trainingDataVector[i].stamina +
            trainingDataVector[i].power +
            trainingDataVector[i].guts +
            trainingDataVector[i].wit +
            trainingDataVector[i].sp
            ;
    }
}

void umaSCE_main::umaSCE_edu::umaSCE_EDU::simulateClick()
{
    short index = 0;
    int maxEpt = 0;
    for (auto& ept : sorceEpt)
    {
        if (ept > maxEpt)
        {
            maxEpt = ept;
			index = &ept - &sorceEpt[0];
        }
    }
    //点击对应的训练场地
    umaAttr[type::speed] += trainingDataVector[index].speed;
    umaAttr[type::stamina] += trainingDataVector[index].stamina;
    umaAttr[type::power] += trainingDataVector[index].power;
    umaAttr[type::guts] += trainingDataVector[index].guts;
    umaAttr[type::wit] += trainingDataVector[index].wit;
    umaAttr[type::sp] += trainingDataVector[index].sp;

    //此训练场所有支援卡羁绊+5
    for (auto& card : cardAllocation[index])
    {
        card.friendship += 5;
	}

    clickNum[index]++;
}

void umaSCE_main::umaSCE_edu::umaSCE_EDU::roundTidy()
{
    for (auto& tr : trainingDataVector)
    {
        tr = { 0,0,0,0,0,0 };
    }
    //训练场升级(直接覆盖)
    if (clickNum[type::speed] % 5 == 0)
    {
        if (trainingLv[type::speed] == 1)
        {
            trainingBonusVector[type::speed].speed = 12;
            trainingBonusVector[type::speed].ph = -22;
            trainingLv[type::speed] = 2;
        }
        else if (trainingLv[type::speed] == 2)
        {
            trainingBonusVector[type::speed].speed = 13;
            trainingBonusVector[type::speed].ph = -23;
            trainingBonusVector[type::speed].power = 3;
            //here
            trainingLv[type::speed] = 3;
        }
        else if (trainingLv[type::speed] == 3)
        {
            trainingBonusVector[type::speed].speed = 14;
            trainingBonusVector[type::speed].ph = -25;
            //here
            trainingLv[type::speed] = 3;
        }
        else if (trainingLv[type::speed] == 4)
        {
            trainingBonusVector[type::speed].speed = 15;
            trainingBonusVector[type::speed].ph = -26;
            trainingBonusVector[type::speed].power = 4;
            trainingLv[type::speed] = 5;
        }
    }
    if (clickNum[type::stamina] % 5 == 0)
    {
        if (trainingLv[type::stamina] == 1)
        {
            trainingBonusVector[type::stamina].stamina = 9;
            trainingBonusVector[type::stamina].ph = -23;
            trainingLv[type::stamina] = 2;
        }
        else if (trainingLv[type::stamina] == 2)
        {
            trainingBonusVector[type::stamina].stamina = 10;
            trainingBonusVector[type::stamina].guts = 7;
            trainingBonusVector[type::stamina].ph = -24;
            trainingLv[type::stamina] = 3;
        }
        else if (trainingLv[type::stamina] == 3)
        {
            trainingBonusVector[type::stamina].stamina = 11;
            trainingBonusVector[type::stamina].ph = -26;
            trainingLv[type::stamina] = 4;
        }
        else if (trainingLv[type::stamina] == 4)
        {
            trainingBonusVector[type::stamina].stamina = 12;
            trainingBonusVector[type::stamina].guts = 8;
            trainingBonusVector[type::stamina].ph = -27;
            trainingLv[type::stamina] = 5;
        }
	}
    
    if (clickNum[type::power] % 5 == 0)
    {
        if (trainingLv[type::power] == 1)
        {
            trainingBonusVector[type::power].power = 11;
            trainingBonusVector[type::power].ph = -23;
            trainingLv[type::power] = 2;
        }
        else if (trainingLv[type::power] == 2)
        {
            trainingBonusVector[type::power].power = 12;
            trainingBonusVector[type::power].stamina = 5;
            trainingBonusVector[type::power].ph = -24;
            trainingLv[type::power] = 3;
        }
        else if (trainingLv[type::power] == 3)
        {
            trainingBonusVector[type::power].power = 13;
            trainingBonusVector[type::power].ph = -26;
            trainingLv[type::power] = 4;
        }
        else if (trainingLv[type::power] == 4)
        {
            trainingBonusVector[type::power].power = 14;
            trainingBonusVector[type::power].stamina = 6;
            trainingBonusVector[type::power].ph = -27;
            trainingLv[type::power] = 5;
        }
    }
    if (clickNum[type::guts] % 5 == 0)
    {
        if (trainingLv[type::guts] == 1)
        {
            trainingBonusVector[type::guts].guts = 11;
            trainingBonusVector[type::guts].ph = -23;
            trainingLv[type::guts] = 2;
        }
        else if (trainingLv[type::guts] == 2)
        {
            trainingBonusVector[type::guts].guts = 12;
            trainingBonusVector[type::guts].ph = -24;
            trainingLv[type::guts] = 3;
        }
        else if (trainingLv[type::guts] == 3)
        {
            trainingBonusVector[type::guts].guts = 13;
            trainingBonusVector[type::guts].ph = -26;
            trainingLv[type::guts] = 4;
        }
        else if (trainingLv[type::guts] == 4)
        {
            trainingBonusVector[type::guts].guts = 14;
            trainingBonusVector[type::guts].speed = 3;
            trainingBonusVector[type::guts].power = 3;
            trainingBonusVector[type::guts].ph = -27;
            trainingLv[type::guts] = 5;
        }
	}
    if (clickNum[type::wit] % 5 == 0)
    {
        if (trainingLv[type::wit] == 1)
        {
            trainingBonusVector[type::wit].wit = 8;
            trainingLv[type::wit] = 2;
        }
        else if (trainingLv[type::wit] == 2)
        {
            trainingBonusVector[type::wit].wit = 9;
            trainingBonusVector[type::wit].speed = 4;
            trainingLv[type::wit] = 3;
        }
        else if (trainingLv[type::wit] == 3)
        {
            trainingBonusVector[type::wit].wit = 10;
            trainingLv[type::wit] = 4;
        }
        else if (trainingLv[type::wit] == 4)
        {
            trainingBonusVector[type::wit].wit = 11;
            trainingBonusVector[type::wit].speed = 5;
            trainingLv[type::wit] = 5;
        }
    }

    //随机事件（现在为空）

}

void umaSCE_main::umaSCE_edu::umaSCE_EDU::evalV5(int simNum)
{
    EPT eptTemp;
    switch (cards[0].pushType())
    {
    case 0:
        eptTemp.v5main =
            umaAttr[type::speed] +
            umaAttr[type::power]
            ;
        eptTemp.v5fold =
            umaAttr[type::stamina] +
            umaAttr[type::guts] +
            umaAttr[type::wit]
            ;
        eptTemp.v5sp = umaAttr[type::sp];
        break;
    case 1:
        eptTemp.v5main =
            umaAttr[type::stamina] +
            umaAttr[type::guts]
            ;
        eptTemp.v5fold =
            umaAttr[type::speed] +
            umaAttr[type::power] +
            umaAttr[type::wit]
            ;
        eptTemp.v5sp = umaAttr[type::sp];
        break;
    case 2:
        eptTemp.v5main =
            umaAttr[type::power] +
            umaAttr[type::stamina]
            ;
        eptTemp.v5fold =
            umaAttr[type::speed] +
            umaAttr[type::guts] +
            umaAttr[type::wit]
            ;
        eptTemp.v5sp = umaAttr[type::sp];
        break;
    case 3:
        eptTemp.v5main =
            umaAttr[type::speed] +
            umaAttr[type::power] +
            umaAttr[type::guts]
            ;
        eptTemp.v5fold =
            umaAttr[type::stamina] +
            umaAttr[type::wit]
            ;
        eptTemp.v5sp = umaAttr[type::sp];
        break;
    case 4:
        eptTemp.v5main =
            umaAttr[type::wit] +
            umaAttr[type::speed]
            ;
        eptTemp.v5fold =
            umaAttr[type::power] +
            umaAttr[type::guts] +
            umaAttr[type::wit]
            ;
        eptTemp.v5sp = umaAttr[type::sp];
        break;
    default:
        break;
    }

    //更新平均评分
    eptEx.v5main += (eptTemp.v5main - eptEx.v5main) / simNum;
    eptEx.v5fold += (eptTemp.v5fold - eptEx.v5fold) / simNum;
    eptEx.v5sp += (eptTemp.v5sp - eptEx.v5sp) / simNum;

    // 更新最高评分
    if (eptTemp.v5main + eptTemp.v5fold > eptHighest.v5main + eptHighest.v5fold)
    {
        eptHighest = eptTemp;
    }
    // 更新最低评分 (检查 eptLowest 是否仍为初始最大值)
    if (eptLowest.v5main == USHRT_MAX || eptTemp.v5main + eptTemp.v5fold < eptLowest.v5main + eptLowest.v5fold)
    {
        eptLowest = eptTemp;
    }
    eptLast = eptTemp;
}

umaSCE_main::umaSCE_edu::umaSCE_EDU::umaSCE_EDU()
{
    // 使用高精度时钟和 random_device 结合，确保每次程序运行的种子都唯一。
    unsigned int seed = static_cast<unsigned int>(std::chrono::high_resolution_clock::now().time_since_epoch().count());
    std::seed_seq ss{ std::random_device()(), seed };
    rng.seed(ss);
}
bool umaSCE_main::umaSCE_edu::umaSCE_EDU::run(umaSCE_Main uma, int loop)
{
    eptHighest = { 0, 0, 0 };
    eptLowest = { USHRT_MAX, USHRT_MAX, USHRT_MAX };
    eptEx = { 0, 0, 0 };
    eptLast = { 0, 0, 0 };

    for (int m = 0; m < loop; m++)
    {
        int update_interval = (loop < 100) ? 1 : (loop / 100);
        if (m % update_interval == 0 || m == loop - 1)
        {
            float progress = static_cast<float>(m) / loop * 100;
            bar.set_progress(progress);
        }

        initialize(uma);
        for (int i = 0; i < 72; i++)
        {
            tidy();
            roundLoop();
            roundTidy();
        }
        evalV5(m + 1);
    }
    bar.set_progress(100);

    return true;
}
