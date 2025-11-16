package cn.oraclestar.sce.App;

public class App {
    public static void main(String[] args) throws Exception {
        cn.oraclestar.sce.system.resManager.core.getCore();
        // cn.oraclestar.sce.system.tools.gui a = new cn.oraclestar.sce.system.tools.gui();
        // java.io.File b  = a.selector();
        cn.oraclestar.sce.system.router.core router = new cn.oraclestar.sce.system.router.core();
        router.addPage(cn.oraclestar.sce.system.router.pages.WELCOME,new cn.oraclestar.sce.system.pages.welcome());
        router.addPage(cn.oraclestar.sce.system.router.pages.ABOUT,new cn.oraclestar.sce.system.pages.about());
        router.addPage(cn.oraclestar.sce.system.router.pages.MAIN,new cn.oraclestar.sce.system.pages.main());
        router.addPage(cn.oraclestar.sce.system.router.pages.CHANGELOG,new cn.oraclestar.sce.system.pages.changelog());
        router.setInitialPage(cn.oraclestar.sce.system.router.pages.WELCOME);
        // router.start();
        cn.oraclestar.sce.system.resManager.core.addSet("isbegin",true);
        cn.oraclestar.sce.system.resManager.core.addSet("homeTitle","SCE-UNIVERSE");
        cn.oraclestar.sce.system.resManager.core.addSet("max",1);
        System.out.println((String)cn.oraclestar.sce.system.resManager.core.getVaule("homeTitle"));
        System.out.println((Boolean)cn.oraclestar.sce.system.resManager.core.getVaule("isbegin"));
        System.out.println((Integer)cn.oraclestar.sce.system.resManager.core.getVaule("max"));
    }
}
