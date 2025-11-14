package cn.oraclestar.sce.system.UI;

import java.util.ListIterator;

// import cn.oraclestar.sce.system.UI.fmt.rgb;
import cn.oraclestar.sce.system.UI.fmt.*;

public class ui extends ui_header {
    protected void post(String textContent,rgb color)
    {
        fmt.print(fmt.fg(color), "{}", textContent);
    };
    
    public boolean build(){
        int index =0;
        if(!isBuild){
            ListIterator<Tiles> it = article.listIterator();
            if(buildLine !=0){
                buildLine++;
            }
            for (int i = 0; i < buildLine && it.hasNext(); i++) it.next();
            //规则：
            //1.在标题后插入与标题同等长度的--，作为标题的分割线
            //2.列表由a开始，逐级递增
            //3.1 错误提示(color::RED)： ×textContent×
            //3.2 警告提示(color::YELLOW)： !textContent!
            //3.3 消息提示(color::GREEN)： -textContent-
            //3.4 其他提示(其余颜色)： +textContent+
            while(it.hasNext()){
                Tiles t =it.next();
                try{
                    switch(t.type){
                        case type.TITLE:
                            it.add(new Tiles(type.NEWLINE,""));
                            Tiles prev = it.previous(); // 回到 NEWLINE 前的 TITLE
                            int len = prev.textContent.length();
                            it.next(); // 回到 NEWLINE 后
                            it.add(new Tiles(type.TEXT, "-".repeat(len)));
                            it.add(new Tiles(type.NEWLINE,""));
                            buildLine +=3;
                            break;
                        case type.LIST:
                            Tiles now = it.previous();
                            t.textContent = (char)(listPrefix++) + ". " + t.textContent;
                            it.next();
                            it.add(new Tiles(type.NEWLINE,""));
                            buildLine +=2;
                            break;
                        case type.HINT:
                            Tiles now_2 = it.next();
                            switch (now_2.color.R){
                                case 255:
                                    Tiles change1 = it.previous();
                                    t.textContent = "× " + t.textContent + " ×";
                                    it.next();
                                    it.add(new Tiles(type.NEWLINE,""));
                                    break;
                                case 250:
                                    Tiles change2 = it.previous();
                                    t.textContent = "! " + t.textContent + " !";
                                    it.next();
                                    it.add(new Tiles(type.NEWLINE,""));
                                    break;
                                case 83:
                                    Tiles change3 = it.previous();
                                    t.textContent = "- " + t.textContent + " -";
                                    it.next();
                                    it.add(new Tiles(type.NEWLINE,""));
                                    break;
                                default:
                                    Tiles change4 = it.previous();
                                    t.textContent = "+ " + t.textContent + " +";
                                    it.next();
                                    it.add(new Tiles(type.NEWLINE,""));
                                    break;
                                    
                            }
                            buildLine+=2;
                            break;
                        case type.TEXT:
                            it.add(new Tiles(type.NEWLINE,""));
                            buildLine +=2;
                            break;
                        case type.OPTION:
                            it.add(new Tiles(type.NEWLINE,""));
                            buildLine +=2;
                            break;
                        case type.INPUT:
                            buildLine++;
                            break;
                        case type.SPAN:
                            buildLine++;
                            break;
                        case type.NEWLINE:
                            buildLine++;
                            break;
                        case type.OPTION_WITHOUT_NEWLINE:
                            buildLine++;
                            break;
                        default:
                            it.remove();
                            break;
                    }
                } catch(Exception e) {
                    System.out.println("UI.build ：未知错误");
                }
            }
        }
        isBuild =true;
        return true;
    }
    // TODO 其他方法
}
