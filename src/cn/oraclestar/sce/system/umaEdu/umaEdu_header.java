package cn.oraclestar.sce.system.umaEdu;

import java.security.SecureRandom;
import java.security.Timestamp;
import java.sql.Time;
import java.time.LocalDate;
import java.time.LocalDateTime;
import java.time.LocalTime;
import java.time.ZoneId;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.Random;
import java.util.concurrent.TimeUnit;

import cn.oraclestar.sce.system.UI.Color;
import cn.oraclestar.sce.system.indicators.ProgressBar;
import cn.oraclestar.sce.system.tools.Json;
import cn.oraclestar.sce.system.umaCore.umaCore_core;

class umaEdu_header_a extends umaCore_core {
    // private umaCore_core uma = null;
    public umaEdu_header_a(umaCore_core uma){
        super();
        // this.uma = uma;
        copyFrom(uma);
    }
    public int friendship = 0;
    public int trainingType = type.sp;
}

abstract public class umaEdu_header {
    public static class EPT {
        public int v5main = 0;
        public int v5fold = 0;
        public int v5sp = 0;
        @Override
        public String toString(){
            Map<String,String> temp = new HashMap<>();
            temp.put("main",String.valueOf(v5main));
            temp.put("sub",String.valueOf(v5fold));
            temp.put("SP",String.valueOf(v5sp));
            return Json.toJson(temp);
        }
    };
    public class trainingData {
        public int speed = 0;
        public int stamina = 0;
        public int power = 0;
        public int guts = 0;
        public int wit = 0;
        public int sp = 0;
    };
    public class trainingBonus{
        public int speed = 0;
        public int stamina = 0;
        public int power = 0;
        public int guts = 0;
        public int wit = 0;
        public int sp = 0;
        
        //体力消耗
        public int ph = 0;
    }
    public class umaMain {
        public int friendshipBonus = 0;
        public int moodEffect = 0;
        public int traningEffect = 0;
    }
    
    protected SecureRandom rng = new SecureRandom();
    
    //初始化 - 育成策略选择 - 支援卡分配 - 
    abstract protected boolean initialize(umaCore_core uma);
    //回合整理
    abstract protected void tidy();
    //回合循环
    abstract protected void roundLoop();
    //场地分配
    abstract protected void allocate();
    //支援卡数据预处理
    abstract protected void pretreatment();
    //评分
    abstract protected void score();
    //模拟点击
    abstract protected void simulateClick();
    //回合结束清理
    abstract protected void roundTidy();
    
    //计算第五代评分
    abstract protected void evalV5(int simNum);
    
    //进度条
    
    protected cn.oraclestar.sce.system.indicators.ProgressBar bar = new ProgressBar(
        25,
        "[",
        "=",
        ">",
        " ",
        "]",
        Color.DEFAULT,
        true,
        true,
        true
    );
    
    protected List<umaEdu_header_a> cards = new ArrayList<umaEdu_header_a>();
    
    protected List<trainingData> trainingDataVector = new ArrayList<>() {{
        add(new trainingData());
        add(new trainingData());
        add(new trainingData());
        add(new trainingData());
        add(new trainingData());
        add(new trainingData());
    }};
    
    protected List<trainingBonus> trainingBonusVector = new ArrayList<>();
    
    protected List<Integer> clickNum = new ArrayList<>(){{
        add(0);add(0);add(0);add(0);add(0);
    }};

    //训练场等级
	protected List<Integer> trainingLv = new ArrayList<>(){{
        add(1);add(1);add(1);add(1);add(1);
    }};
    
    protected Map<Integer,List<umaEdu_header_a>> cardAllocation = new HashMap<Integer,List<umaEdu_header_a>>(){{
        put(type.speed,new ArrayList<>());put(type.stamina,new ArrayList<>());put(type.power,new ArrayList<>());put(type.guts,new ArrayList<>());put(type.wit,new ArrayList<>());put(type.sp,new ArrayList<>());
    }};
    
    protected List<Integer> sorceEpt = new ArrayList<>(){{
        add(0);add(0);add(0);add(0);add(0);
    }};
    
    protected List<Integer> umaAttr = new ArrayList<>(){{
        add(100);add(100);add(100);add(100);add(100);add(300);
    }};
    
    protected EPT eptHighest = new EPT(){{
        v5fold=0;v5main=0;v5sp=0;
    }};
    
    protected EPT eptLowest = new EPT(){{
        v5fold=0;v5main=0;v5sp=0;
    }};
    
    protected EPT eptEx = new EPT(){{
        v5fold=0;v5main=0;v5sp=0;
    }};
    
    protected EPT eptLast = new EPT(){{
        v5fold=0;v5main=0;v5sp=0;
    }};
    
    abstract public boolean run(umaCore_core uma,int loop);
    
    public umaEdu_header(){
        LocalTime a = LocalTime.now();
        LocalDate b = LocalDate.now();
        LocalDateTime c = LocalDateTime.of(b,a);
        long Timestamp = c.atZone(ZoneId.systemDefault()).toInstant().toEpochMilli();
        rng.setSeed(Timestamp);
    };
    public EPT pushHighestEpt(){return eptHighest;};
    public EPT pushLowestEpt(){return eptLowest;};
    public EPT pushExEpt(){return eptEx;};
}