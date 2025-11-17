package cn.oraclestar.sce.App;

import cn.oraclestar.sce.system.router.core;

public class App {
    public static cn.oraclestar.sce.system.router.core router = new core();
    public static void main(String[] args) throws Exception {
        

        // 获取设置实例
        cn.oraclestar.sce.system.resManager.core.getCore();
        // 注册
        register();

        router.start();

    }
    private static void register(){
        try{
            // 添加设置
            
            cn.oraclestar.sce.system.resManager.core.addSet("homeTitle","SCE-UNIVERSE");
            cn.oraclestar.sce.system.resManager.core.addSet("isShowFriendshipRate",false);
            cn.oraclestar.sce.system.resManager.core.addSet("isShowAllFriendshipRate",false);
            cn.oraclestar.sce.system.resManager.core.addSet("isShowNonSpecialtyRate",false);
            cn.oraclestar.sce.system.resManager.core.addSet("isShowAllNonSpecialtyRate",false);
            cn.oraclestar.sce.system.resManager.core.addSet("isShowNonSpecialtySpRate",false);
            cn.oraclestar.sce.system.resManager.core.addSet("isShowTrueSpecialtyRate",false);
            cn.oraclestar.sce.system.resManager.core.addSet("isShowSpecialtySpRate",false);
            
            // 注册页面
            cn.oraclestar.sce.system.router.core.addPage(cn.oraclestar.sce.system.router.pages.ABOUT,new cn.oraclestar.sce.system.pages.about());
            cn.oraclestar.sce.system.router.core.addPage(cn.oraclestar.sce.system.router.pages.MAIN,new cn.oraclestar.sce.system.pages.main());
            cn.oraclestar.sce.system.router.core.addPage(cn.oraclestar.sce.system.router.pages.CHANGELOG,new cn.oraclestar.sce.system.pages.changelog());
            cn.oraclestar.sce.system.router.core.addPage(cn.oraclestar.sce.system.router.pages.WELCOME,new cn.oraclestar.sce.system.pages.welcome());
            cn.oraclestar.sce.system.router.core.addPage(cn.oraclestar.sce.system.router.pages.CONTACT,new cn.oraclestar.sce.system.pages.contact());
            cn.oraclestar.sce.system.router.core.addPage(cn.oraclestar.sce.system.router.pages.CONTRIBUTION,new cn.oraclestar.sce.system.pages.contribution());
            cn.oraclestar.sce.system.router.core.addPage(cn.oraclestar.sce.system.router.pages.DEPENDENCY,new cn.oraclestar.sce.system.pages.dependence());
            cn.oraclestar.sce.system.router.core.addPage(cn.oraclestar.sce.system.router.pages.DESCRIPTION,new cn.oraclestar.sce.system.pages.description());
            cn.oraclestar.sce.system.router.core.addPage(cn.oraclestar.sce.system.router.pages.LICENSE,new cn.oraclestar.sce.system.pages.license());
            cn.oraclestar.sce.system.router.core.addPage(cn.oraclestar.sce.system.router.pages.SOURCE,new cn.oraclestar.sce.system.pages.source());
            cn.oraclestar.sce.system.router.core.addPage(cn.oraclestar.sce.system.router.pages.START,new cn.oraclestar.sce.system.pages.start());
            //设置首页
            router.setInitialPage(cn.oraclestar.sce.system.router.pages.WELCOME);
        } catch(Exception e){
            e.printStackTrace();
        }
    }
}
