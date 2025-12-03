package cn.oraclestar.sce.system.umaEdu;

import java.util.ArrayList;
import java.util.List;

import cn.oraclestar.sce.system.umaCore.umaCore_core;

public class umaEdu_core extends umaEdu_header {
    protected boolean initialize(umaCore_core uma){
        cards.clear();
        umaEdu_header_a pCard = new umaEdu_header_a(uma);
        pCard.friendship = pCard.pushRate("initalFriendship");
        cards.add(pCard);
        
        umaCore_core umaTemp = new umaCore_core();
        
        umaTemp.getAttributes(
            "",type.speed,
            30,20,10,30,65,
            0,0,0,0,0,
            2,0,1,0,0,0
        );
        umaEdu_header_a sCard = new umaEdu_header_a(umaTemp);
        sCard.friendship = sCard.pushRate("initalFriendship");
        cards.add(sCard);
        
        umaTemp.getAttributes(
            "",type.stamina,
            30,20,10,30,65,
            0,0,0,0,0,
            0,2,0,1,0,0
        );
        umaEdu_header_a sCard1 = new umaEdu_header_a(umaTemp);
        sCard1.friendship = sCard1.pushRate("initalFriendship");
        cards.add(sCard1);
        
        umaTemp.getAttributes(
            "",type.power,
            30,20,10,30,65,
            0,0,0,0,0,
            0,1,2,0,0,0
        );
        umaEdu_header_a sCard2 = new umaEdu_header_a(umaTemp);
        sCard2.friendship = sCard2.pushRate("initalFriendship");
        cards.add(sCard2);
        
        
        umaTemp.getAttributes(
            "",type.guts,
            30,20,10,30,65,
            0,0,0,0,0,
            1,0,1,2,0,0
        );
        umaEdu_header_a sCard4 = new umaEdu_header_a(umaTemp);
        sCard4.friendship = sCard4.pushRate("initalFriendship");
        cards.add(sCard4);
        
        
        umaTemp.getAttributes(
            "",type.wit,
            30,20,10,30,65,
            0,0,0,0,0,
            1,0,0,0,2,1
        );
        umaEdu_header_a sCard3 = new umaEdu_header_a(umaTemp);
        sCard3.friendship = sCard3.pushRate("initalFriendship");
        cards.add(sCard3);
        
        //计算v3，后续使用
        for(var card : cards){
            card.evalV3();
        };
        
        trainingBonusVector.add(new trainingBonus(){{
            speed = 11; stamina = 0;power =2;guts = 0;wit = 0;sp = 7;ph = -20;
        }});
        trainingBonusVector.add(new trainingBonus(){{
            speed = 0; stamina = 8;power =0;guts = 6;wit = 0;sp = 7;ph = -21;
        }});
        trainingBonusVector.add(new trainingBonus(){{
            speed = 0; stamina = 4;power =10;guts = 0;wit = 0;sp = 7;ph = -21;
        }});
        trainingBonusVector.add(new trainingBonus(){{
            speed = 2; stamina = 0;power =2;guts = 10;wit = 0;sp = 7;ph = -21;
        }});
        trainingBonusVector.add(new trainingBonus(){{
            speed = 3; stamina = 0;power =0;guts = 0;wit = 7;sp = 5;ph = 5;
        }});
        
        //初始化马娘属性
        for (int i =0;i < 5;i++){
            umaAttr.add(100);
        }
        umaAttr.add(300);
        
        for (var tr : trainingDataVector){
            tr.guts=0;
            tr.power=0;
            tr.sp=0;
            tr.speed=0;
            tr.stamina=0;
            tr.wit=0;
        }
        
        //训练场点击次数归零
        for(var num : clickNum){
            num = 0;
        }
        //初始化训练场等级
        for (var lv : trainingLv)
            {
            lv = 1;
        }
        return true;
    };
    protected void tidy(){
        for(var tr : trainingDataVector){
            tr.speed = 0;
            tr.stamina = 0;
            tr.power = 0;
            tr.guts = 0;
            tr.wit = 0;
            tr.sp = 0;
        }
        for(var card : cardAllocation.entrySet()){
            card.getValue().clear();
        };
        for(var so : sorceEpt){
            so = 0;
        }
    };
    protected void roundLoop(){
        allocate();
        //计算每个场地的收益
        pretreatment();
        //计算场地加权评分
        score();
        //模拟点击
        simulateClick();
    }
    protected void allocate(){
        for(var card: cards){
            float r = (float)rng.nextDouble();
            if(r <= card.pushEpt("specialtyRate")){
                //暴击训练
                card.trainingType = card.pushType();
            }
            else if (r > card.pushEpt("specialtyRate") && r <= (card.pushEpt("unspecialtyRate")* 4)){
                int t = card.pushType();
                while (card.trainingType == t)
                    {
                    card.trainingType = rng.nextInt(5);
                }
            }
            else {
                card.trainingType = type.sp;
            }
        }
        //将分配的信息写入cardAllocation
        for (var card : cards)
            {
            cardAllocation.computeIfAbsent(card.trainingType, k -> new ArrayList<>()).add(card);
        }
    };
    protected void pretreatment(){
        for(var area : cardAllocation.entrySet()){
            if((area.getKey()!=type.sp)){
                //整合属性加成
                trainingBonus bonus = trainingBonusVector.get(area.getKey());
                for(var card : cards){
                    bonus.speed += card.pushRate("speed");
                    bonus.stamina += card.pushRate("stamina");
                    bonus.power += card.pushRate("power");
                    bonus.guts += card.pushRate("guts");
                    bonus.wit += card.pushRate("wit");
                    bonus.sp += card.pushRate("sp");
                }
                //整合友情干劲训练加成
                umaEdu_header.umaMain umaMainTemp = new umaMain();
                for(var card : area.getValue()){
                    if (card.friendship > 79)
                        {
                        int temp = Math.abs(card.pushRate("friendshipBonus"));
                        float r = temp * 0.01f + 1.0f;
                        float umaR = umaMainTemp.friendshipBonus * 0.01f + 1.0f;
                        
                        umaMainTemp.friendshipBonus += (r * umaR - 1.0f) * 100.0f;
                    }
                    umaMainTemp.moodEffect += card.pushRate("moodEffect");
                    umaMainTemp.traningEffect += card.pushRate("traningEffect");
                }
                
                umaCore_core umaTemp = new umaCore_core();
                umaTemp.getAttributes(
                    "",area.getKey(),
                    umaMainTemp.friendshipBonus,umaMainTemp.moodEffect,umaMainTemp.traningEffect,0,0,
                    0,0,0,0,0,
                    0,0,0,0,0,0
                );
                
                //计算主收益倍率 和 副收益倍率
                umaTemp.evalV1();
                
                //计算收益
                switch (area.getKey())
                {
                    case 0:
                    trainingDataVector.get(area.getKey()).speed = (int)(bonus.speed * umaTemp.pushEpt("friendshipRate"));
                    trainingDataVector.get(area.getKey()).power = (int)(bonus.power * umaTemp.pushEpt("friendshipRate"));
                    break;
                    case 1:
                    trainingDataVector.get(area.getKey()).stamina = (int)(bonus.stamina * umaTemp.pushEpt("friendshipRate"));
                    trainingDataVector.get(area.getKey()).guts = (int)(bonus.guts * umaTemp.pushEpt("friendshipRate"));
                    break;
                    case 2:
                    trainingDataVector.get(area.getKey()).power = (int)(bonus.power * umaTemp.pushEpt("friendshipRate"));
                    trainingDataVector.get(area.getKey()).speed = (int)(bonus.stamina * umaTemp.pushEpt("friendshipRate"));
                    break;
                    case 3:
                    trainingDataVector.get(area.getKey()).power = (int)(bonus.power * umaTemp.pushEpt("friendshipRate"));
                    trainingDataVector.get(area.getKey()).speed = (int)(bonus.speed * umaTemp.pushEpt("friendshipRate"));
                    trainingDataVector.get(area.getKey()).guts = (int)(bonus.guts * umaTemp.pushEpt("friendshipRate"));
                    break;
                    case 4:
                    trainingDataVector.get(area.getKey()).speed = (int)(bonus.speed * umaTemp.pushEpt("friendshipRate"));
                    trainingDataVector.get(area.getKey()).wit = (int)(bonus.wit * umaTemp.pushEpt("friendshipRate"));
                    break;
                    default:
                    break;
                }
                trainingDataVector.get(area.getKey()).sp = (int)(bonus.sp * umaTemp.pushEpt("friendshipRate"));
                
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
    
    protected void score(){
        for(int i = 0;i< sorceEpt.size();i++){
            sorceEpt.set(i,(trainingDataVector.get(i).speed
            + trainingDataVector.get(i).stamina
            + trainingDataVector.get(i).power
            + trainingDataVector.get(i).guts
            + trainingDataVector.get(i).wit
            + trainingDataVector.get(i).sp));
        }
    }
    protected void simulateClick(){
        int index = 0;
        int maxEpt = 0;
        for(var ept : sorceEpt){
            if(ept>maxEpt){
                maxEpt = ept;
                index = sorceEpt.indexOf(ept);
            }
        } 
        //点击对应的训练场地
        umaAttr.set(type.speed,umaAttr.get(type.speed)+trainingDataVector.get(index).speed);
        umaAttr.set(type.stamina,umaAttr.get(type.stamina)+trainingDataVector.get(index).stamina);
        umaAttr.set(type.power,umaAttr.get(type.power)+trainingDataVector.get(index).power);
        umaAttr.set(type.guts,umaAttr.get(type.guts)+trainingDataVector.get(index).guts);
        umaAttr.set(type.wit,umaAttr.get(type.wit)+trainingDataVector.get(index).wit);
        umaAttr.set(type.sp,umaAttr.get(type.sp)+trainingDataVector.get(index).sp);
        
        //此训练场所有支援卡羁绊+5
        for (var card : cardAllocation.get(index))
            {
            card.friendship += 5;
        }
        
        clickNum.set(index,(clickNum.get(index)+ 1));
    } 
    protected void roundTidy(){
        for(var tr : trainingDataVector){
            tr.speed=0;
            tr.stamina=0;
            tr.power=0;
            tr.guts=0;
            tr.wit=0;
            tr.sp=0;
        }
        if(clickNum.get(type.speed)%5 ==0){
            
            if(trainingLv.get(type.speed)==1){
                trainingBonusVector.get(type.speed).speed =12;
                trainingBonusVector.get(type.speed).ph = -22;
                trainingLv.set(type.speed,2);
            }
            else if(trainingLv.get(type.speed)==2){
                trainingBonusVector.get(type.speed).speed =13;
                trainingBonusVector.get(type.speed).ph = -23;
                trainingBonusVector.get(type.speed).power=3;
                trainingLv.set(type.speed,3);
            }
            else if(trainingLv.get(type.speed)==3){
                trainingBonusVector.get(type.speed).speed =14;
                trainingBonusVector.get(type.speed).ph = -25;
                trainingLv.set(type.speed,3);
            }
            else if(trainingLv.get(type.speed)==4){
                trainingBonusVector.get(type.speed).speed =15;
                trainingBonusVector.get(type.speed).ph = -26;
                trainingBonusVector.get(type.speed).power =4;
                trainingLv.set(type.speed,5);
            }
        }
        if (clickNum.get(type.stamina)%5 ==0)
            {
            if (trainingLv.get(type.stamina) == 1)
                {
                trainingBonusVector.get(type.stamina).stamina = 9;
                trainingBonusVector.get(type.stamina).ph = -23;
                trainingLv.set(type.stamina,2);
            }
            else if (trainingLv.get(type.stamina) == 2)
                {
                trainingBonusVector.get(type.stamina).stamina = 10;
                trainingBonusVector.get(type.stamina).guts = 7;
                trainingBonusVector.get(type.stamina).ph = -24;
                trainingLv.set(type.stamina,3);
            }
            else if (trainingLv.get(type.stamina) == 3)
                {
                trainingBonusVector.get(type.stamina).stamina = 11;
                trainingBonusVector.get(type.stamina).ph = -26;
                trainingLv.set(type.stamina,4);
            }
            else if (trainingLv.get(type.stamina) == 4)
                {
                trainingBonusVector.get(type.stamina).stamina = 12;
                trainingBonusVector.get(type.stamina).guts = 8;
                trainingBonusVector.get(type.stamina).ph = -27;
                trainingLv.set(type.stamina,5);
            }
        }
        if (clickNum.get(type.power) % 5 == 0)
            {
            if (trainingLv.get(type.power) == 1)
                {
                trainingBonusVector.get(type.power).power = 11;
                trainingBonusVector.get(type.power).ph = -23;
                trainingLv.set(type.power,2);
            }
            else if (trainingLv.get(type.power) == 2)
                {
                trainingBonusVector.get(type.power).power = 12;
                trainingBonusVector.get(type.power).stamina = 5;
                trainingBonusVector.get(type.power).ph = -24;
                trainingLv.set(type.power,3);
            }
            else if (trainingLv.get(type.power) == 3)
                {
                trainingBonusVector.get(type.power).power = 13;
                trainingBonusVector.get(type.power).ph = -26;
                trainingLv.set(type.power,4);
            }
            else if (trainingLv.get(type.power) == 4)
                {
                trainingBonusVector.get(type.power).power = 14;
                trainingBonusVector.get(type.power).stamina = 6;
                trainingBonusVector.get(type.power).ph = -27;
                trainingLv.set(type.power,5);
            }
        }
        if (clickNum.get(type.guts) % 5 == 0)
            {
            if (trainingLv.get(type.guts) == 1)
                {
                trainingBonusVector.get(type.guts).guts = 11;
                trainingBonusVector.get(type.guts).ph = -23;
                trainingLv.set(type.guts,2);
            }
            else if (trainingLv.get(type.guts) == 2)
                {
                trainingBonusVector.get(type.guts).guts = 12;
                trainingBonusVector.get(type.guts).ph = -24;
                trainingLv.set(type.guts,3);
            }
            else if (trainingLv.get(type.guts) == 3)
                {
                trainingBonusVector.get(type.guts).guts = 13;
                trainingBonusVector.get(type.guts).ph = -26;
                trainingLv.set(type.guts,4);
            }
            else if (trainingLv.get(type.guts) == 4)
                {
                trainingBonusVector.get(type.guts).guts = 14;
                trainingBonusVector.get(type.guts).speed = 3;
                trainingBonusVector.get(type.guts).power = 3;
                trainingBonusVector.get(type.guts).ph = -27;
                trainingLv.set(type.guts,5);
            }
        }
        if (clickNum.get(type.wit) % 5 == 0)
            {
            if (trainingLv.get(type.wit) == 1)
                {
                trainingBonusVector.get(type.wit).wit = 8;
                trainingLv.set(type.wit,2);
            }
            else if (trainingLv.get(type.wit) == 2)
                {
                trainingBonusVector.get(type.wit).wit = 9;
                trainingBonusVector.get(type.wit).speed = 4;
                trainingLv.set(type.wit,3);
            }
            else if (trainingLv.get(type.wit) == 3)
                {
                trainingBonusVector.get(type.wit).wit = 10;
                trainingLv.set(type.wit,4);
            }
            else if (trainingLv.get(type.wit) == 4)
                {
                trainingBonusVector.get(type.wit).wit = 11;
                trainingBonusVector.get(type.wit).speed = 5;
                trainingLv.set(type.wit,5);
            }
        }
        //随机事件（现在为空）
    }
    
    protected void evalV5(int simNum){
        EPT eptTemp = new EPT();
        switch(cards.get(0).pushType()){
            case 0:
            eptTemp.v5main = umaAttr.get(type.speed) + umaAttr.get(type.power);
            eptTemp.v5fold = umaAttr.get(type.stamina) + umaAttr.get(type.guts) + umaAttr.get(type.wit);
            eptTemp.v5sp = umaAttr.get(type.sp);
            break;
            case 1:
            eptTemp.v5main =
            umaAttr.get(type.stamina) +
            umaAttr.get(type.guts)
            ;
            eptTemp.v5fold =
            umaAttr.get(type.speed) +
            umaAttr.get(type.power) +
            umaAttr.get(type.wit)
            ;
            eptTemp.v5sp = umaAttr.get(type.sp);
            break;
            case 2:
            eptTemp.v5main =
            umaAttr.get(type.power) +
            umaAttr.get(type.stamina)
            ;
            eptTemp.v5fold =
            umaAttr.get(type.speed) +
            umaAttr.get(type.guts) +
            umaAttr.get(type.wit)
            ;
            eptTemp.v5sp = umaAttr.get(type.sp);
            break;
            case 3:
            eptTemp.v5main =
            umaAttr.get(type.speed) +
            umaAttr.get(type.power) +
            umaAttr.get(type.guts)
            ;
            eptTemp.v5fold =
            umaAttr.get(type.stamina) +
            umaAttr.get(type.wit)
            ;
            eptTemp.v5sp = umaAttr.get(type.sp);
            break;
            case 4:
            eptTemp.v5main =
            umaAttr.get(type.wit) +
            umaAttr.get(type.speed)
            ;
            eptTemp.v5fold =
            umaAttr.get(type.power) +
            umaAttr.get(type.guts) +
            umaAttr.get(type.wit)
            ;
            eptTemp.v5sp = umaAttr.get(type.sp);
            break;
            default:
            break;
        };
        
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
        if (eptLowest.v5main == (int)0xffff || eptTemp.v5main + eptTemp.v5fold < eptLowest.v5main + eptLowest.v5fold)
            {
            eptLowest = eptTemp;
        }
        eptLast = eptTemp;
    }

    public boolean run(umaCore_core uma,int loop){
        eptHighest.v5fold = 0;
        eptHighest.v5main = 0;
        eptHighest.v5sp = 0;
        eptLowest.v5fold = (int)0xffff;
        eptLowest.v5main = (int)0xffff;
        eptLowest.v5sp = (int)0xffff;
        eptEx.v5fold = 0;
        eptEx.v5main = 0;
        eptEx.v5sp = 0;
        eptLast.v5fold = 0;
        eptLast.v5main = 0;
        eptLast.v5sp = 0;

        for(int m = 0; m < loop;m++){
            int update_interval = (loop < 100) ? 1 : (loop / 100);
            if(m % update_interval == 0 || m == loop -1){
                float progress = (float)m / loop*100;
                bar.set_progress(progress);
            }

            initialize(uma);
            for(int i = 0; i < 72;i++){
                tidy();
                roundLoop();
                roundTidy();
            }
            evalV5(m + 1);
        }
        bar.set_progress(100);

        return true;
    };
}
